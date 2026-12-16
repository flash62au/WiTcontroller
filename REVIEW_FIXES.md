# Review fixes

Fixes to `WiTcontroller.ino` found in a code review in December 2026. Each fix is a separate commit on the `review-fixes` branch, so it can be tested on hardware, or undone, on its own.

| # | Fix | Status |
|---|---|---|
| 1 | [Remembering typed-in Wi-Fi passwords](#1-remembering-typed-in-wi-fi-passwords) | Tested OK |
| 2 | [Function numbers above 31](#2-function-numbers-above-31) | Tested OK |
| 3 | [Reducing the number of throttles](#3-reducing-the-number-of-throttles) | Tested OK |
| 4 | [Steal requests](#4-steal-requests-for-discussion-with-the-developer) | Working as is. No code change; latent issue noted for the developer |
| 5 | [Screen elements that never appear](#5-screen-elements-that-never-appear) | Tested OK |
| 6 | [Lists of found networks and servers](#6-lists-of-found-networks-and-servers) | Tested OK |
| 7 | [Choosing a loco by its position in a consist](#7-choosing-a-loco-by-its-position-in-a-consist) | Tested OK |
| 8 | [Wake-up pin](#8-wake-up-pin) | Tested OK |
| 9 | [Retrying a single defined network forever](#9-retrying-a-single-defined-network-forever-for-discussion-with-the-developer) | For discussion with the developer, no code changed |

---

## 1. Remembering typed-in Wi-Fi passwords

**Affects:** `retrieveSsidAndPasswordPreference()` and `saveSsidAndPasswordPreference()`, with a new `writeSsidAndPasswordPreference()`.

### Background

If you connect to a network that isn't listed in `config_network.h`, and isn't a DCC-EX command station using its default password, you type the password on the throttle. The throttle is meant to save it in the ESP32's non-volatile storage. The next time you choose the same network, the password screen is filled in already, and you press **#** to connect.

Networks listed in `config_network.h` don't use this feature, and neither does the DCC-EX default password (`DCCEX_xxxxxx` → `PASS_xxxxxx`), which the code works out for itself.

### What was wrong

1. **The storage key was thrown away before it was used.**
   ```cpp
   const char *key = ("ssid_"+selectedSsid).c_str();
   ```
   This builds the text `ssid_<network name>` as a temporary value and keeps a pointer to it, but the text is freed at the end of the line. The lines that follow use a pointer to freed memory. It often still held the right text, so saving and finding passwords worked only by luck.

2. **Long network names could never be saved.** ESP32 storage keys can be at most 15 characters. `ssid_` uses 5, so any network name longer than 10 characters failed silently. For example, `ClubNetwork` would need the key `ssid_ClubNetwork`, which is 16 characters.

3. **The first password on a new throttle wasn't saved.** Saving only happened if storage had already been set up. That only happens after connecting to a WiThrottle server, which is after Wi-Fi, so on a new or cleared throttle the first typed password was skipped.

4. **Finding a password stopped saved locos being restored.** The lookup set `preferencesRead = true`. That flag means "saved locos already restored", so when the throttle later connected to the server, it skipped restoring the saved locos.

   The lookup runs whenever a network is chosen from the scanned list and isn't in `config_network.h`, whatever the length of its name, and whether or not a password is found. That includes DCC-EX command stations using their default password: the password is worked out correctly, but the lookup still runs, so saved locos were not restored when connecting to a command station's own network.

5. **The debug message after saving showed the wrong network name.** It printed `retrievedSsid`, which is only set when a password has been found, instead of the network being saved.

### What changed

- **Fixed-length key:** passwords are stored under a 9-character key made from the network name: `p` plus an 8-character hash (FNV-1a) of the name. It fits any name length, and is built as a proper `String`, so it stays valid while it's used. This fixes problems 1 and 2.
- **Name check:** the network name itself is stored under a matching key starting with `n`. A password is only used if that stored name matches exactly, so two names that produce the same hash can't be mixed up.
- **Always save:** saving sets up storage itself if needed. This fixes problem 3.
- **Locos restored:** the password lookup no longer sets `preferencesRead`. This fixes problem 4.
- **Old passwords:** if nothing is found under the new key, the old `ssid_<name>` key is tried, for names short enough to have used it. A password found that way is re-saved under the new key, and the old one is removed.
- **Debug output:** the messages still show the network name and password, as before. The message after saving now shows the network actually being saved, fixing problem 5.

### How to test

**Saving locos:** with the standard menus, saved locos are stored with **\* → 9 → 9** (menu, extras, save).

**Remembered passwords:** use a network that is **not** in `config_network.h`. A phone hotspot is easiest; test one with a name longer than 10 characters if possible.

1. **First connection:** press **#** on the network list to scan, choose the hotspot, type its password, and press **#**. It should connect.
2. **Remembered password:** turn the throttle off and on, then choose the hotspot again. The password should already be filled in, so pressing **#** connects.
3. **Saved locos:** acquire a loco, save it, and restart. After connecting through the hotspot, the loco should come back.
4. **Normal networks:** networks in `config_network.h`, and DCC-EX command stations using their default password, should connect as before.

**Saved locos with a DCC-EX command station** (simpler, no hotspot needed):

1. Connect to a network in `config_network.h`, acquire a loco, and save it.
2. Restart, press **#** to scan, and choose the DCC-EX command station's network (`DCCEX_xxxxxx`, not in `config_network.h`).
3. Once connected, the loco should come back. Before the fix it didn't.

The serial monitor shows `retrieveSsidAndPasswordPreference()` and `writeSsidAndPasswordPreference()` messages at each step.

---

## 2. Function numbers above 31

**Affects:** `doFunction()`, `doFunctionWhichLocosInConsist()` and `MyDelegate::receivedFunctionStateMultiThrottle()`.

### Background

The throttle supports functions F0–F31 (`MAX_FUNCTIONS` is 32, in both WiTcontroller and the WiThrottleProtocol library). For each throttle it keeps tables of function states, labels and consist settings, with exactly 32 slots, numbered 0–31. The tables for the throttles are stored one after another in memory.

Any function number can be typed through the menu (the function menu item followed by a number, then **#**), and servers can report the state of any function number.

### What was wrong

1. **Typed numbers above 31 were looked up past the end of the tables.** `doFunction()` and `doFunctionWhichLocosInConsist()` read the state and consist tables at the typed number before anything checked it. The library then refused to send numbers above 32, so nothing reached the command station, but the values read were whatever happened to follow the tables.

2. **F32 got through, and the reply was written into the wrong memory.** The library's own check is off by one: it rejects numbers *above* 32, so F32 was sent. When the server replied with F32's new state, it was stored in slot 32, which doesn't exist. Slot 32 of one throttle is F0 of the next, so another throttle's F0 indicator could change by itself. On the last throttle the write went into unrelated memory.

3. **Server reports above F31 were also written past the end.** `receivedFunctionStateMultiThrottle()` stored any function number the server sent, up to 255, without checking it. DCC-EX and newer JMRI versions support functions up to F68, for example if F40 is used from another throttle on the same loco.

### What changed

- **Commands:** `doFunction()` and `doFunctionWhichLocosInConsist()` now stop if the function number is outside 0–31, with a debug message such as `doFunction(): function 40 is not supported (0-31)`. Every way of triggering a function goes through one or both, including the menu, the function list, keypad keys and additional buttons.
- **Server reports:** `receivedFunctionStateMultiThrottle()` now ignores function numbers of 32 and above, with a debug message. F0–F31 are handled as before.

F0–F31 work exactly as before. F32 and above now do nothing. F32 used to be sent, but only because of the library's off-by-one check, and its reply corrupted memory. Supporting functions above F31 properly would need larger tables, more function list pages and indicators, and a higher library limit, so it would be a separate feature.

### How to test

Acquire a loco, ideally with two throttles in use.

1. **Normal functions:** use the function menu with a number such as 5, and the keypad keys and buttons assigned to functions. They should work as before.
2. **Top of the range:** the function menu with 31 should still work.
3. **Just over the range:** the function menu with 32 should do nothing, and the serial monitor should show the "not supported" message. Before the fix, F32 was sent, and if the server replied, the next throttle's F0 indicator could change. Many servers don't report F32's state, often because the loco only has functions up to F28; on those, the old version shows no visible problem either, because the bad write only happens when a reply arrives.
4. **Further over:** the function menu with 40 should also do nothing, with the same message.

---

## 3. Reducing the number of throttles

**Affects:** `changeNumberOfThrottles()`.

### Background

The throttle can run up to 6 throttles; `MAX_THROTTLES` sets how many it starts with. The menu items `MENU_ITEM_INCREASE_MAX_THROTTLES` and `MENU_ITEM_DECREASE_MAX_THROTTLES`, and the actions `MAX_THROTTLE_INCREASE` and `MAX_THROTTLE_DECREASE`, add or remove one. Removing a throttle is meant to release the locos on the last throttle, and switch to throttle 1 if that was the current one.

In the code, throttles are numbered from 0, so throttles 1–3 on screen are 0–2 in the code.

### What was wrong

```cpp
maxThrottles--;
...
releaseAllLocos(maxThrottles+1);
```

After `maxThrottles` goes down, the throttle being removed is number `maxThrottles`, but the code released `maxThrottles+1`, one past it.

1. **Locos on the removed throttle stayed acquired.** For example, going from 2 throttles to 1 released the non-existent throttle 3 instead of throttle 2. Throttle 2's locos were no longer shown, but the command station still had them assigned, and they were still there if the throttle was added back.

2. **Going from 6 throttles to 5 emptied throttle 1, and corrupted memory.** The code tried to release throttle number 6, which doesn't exist. The WiThrottleProtocol library treats any throttle number it doesn't recognise as number 0, so:
   - It counted throttle 1's locos and removed them from throttle 1's list, while sending the command station release commands for a throttle "6". Throttle 1 then showed no locos, but they stayed acquired.
   - It cleared the function labels of throttle 6, but `functionLabels` only has room for throttles 0–5, so it wrote 32 empty labels into the memory after it.

3. **In Guest Mode, the throttle could stay on a removed throttle.** If the current throttle was removed, the code switched away with `nextThrottle()`. That does nothing in Guest Mode unless `GUEST_MODE_ALLOW_NEXT_THROTTLE` is set. This only matters if a key or additional button allowed in Guest Mode is set to `MAX_THROTTLE_DECREASE`.

### What changed

- **Right throttle released:** the throttle being removed, `releaseAllLocos(maxThrottles)`, is now released. This fixes problems 1 and 2.
- **Switch to throttle 1 directly:** if the current throttle is removed, `throttle(0)` switches to throttle 1. This is what `nextThrottle()` did outside Guest Mode, but Guest Mode can't block it. This fixes problem 3.
- **Debug message:** the serial monitor shows, for example, `changeNumberOfThrottles(): now 2, releasing throttle 3`.

Adding throttles is unchanged.

Removing a throttle always removes the **last** one, whichever throttle is current, and the display only switches to throttle 1 if the current throttle was that last one. For example, on throttle 3 of 6, removing a throttle removes throttle 6 and the display stays on throttle 3. This is how it has always worked, and is deliberate: the current throttle may be controlling a moving loco.

### How to test

Use the menu items or keys set up to add and remove throttles, and the key for the next throttle.

**From 2 throttles to 1:**

1. Acquire a loco on throttle 1. Go to throttle 2 and acquire a different loco.
2. Stay on throttle 2 and remove a throttle.
3. The display should switch to throttle 1, and the serial monitor should show throttle 2's loco being released.
4. Add the throttle back and go to throttle 2. It should be empty. Before the fix, the loco was still there.

**From 6 throttles to 5:**

1. Acquire a loco on throttle 1.
2. Add throttles until there are 6.
3. Remove one.
4. Throttle 1 should keep its loco. Before the fix, throttle 1 showed no loco, although the command station still had it acquired.

---

## 4. Steal requests (for discussion with the developer)

**Status:** working as it is; no code has been changed. Noted for information, in case the code is changed later.

**Affects:** `stealLoco()`, `MyDelegate::addressStealNeeded()` and `MyDelegate::addressStealNeededMultiThrottle()`.

### Background

Some WiThrottle servers, mainly JMRI with some command-station connections, give a loco to only one throttle. If it is already in use, the server replies "steal needed", and WiTcontroller automatically answers with a steal command so that the loco moves to it. DCC-EX's built-in WiThrottle server doesn't ask for steals.

The WiThrottleProtocol library passes "steal needed" to one of two delegate methods:

- `addressStealNeededMultiThrottle()`, for throttles `'0'`–`'5'`, which is all WiTcontroller uses.
- `addressStealNeeded()`, for the library's default throttle, `'T'`, which WiTcontroller never uses.

Both call `stealLoco()`, which calls the library's `stealLocomotive(char multiThrottle, String address)`. The library needs the throttle as a character, such as `'0'`.

### What happens today

It works. The multi-throttle handler passes the throttle character to `stealLoco(int multiThrottleIndex, String loco)`, which passes it on to the library's `char` parameter. The character is converted to an `int` and back to the same character, so the right command is sent. The `'T'` handler can't be reached, because WiTcontroller never uses the default throttle.

### What could go wrong if the code changes

`stealLoco()` is declared with the throttle as a number, but the library expects a character, and the two callers pass different kinds of value:

| Caller | Passes | The library receives |
|---|---|---|
| `addressStealNeededMultiThrottle()` | the character `'0'`–`'5'` | the same character (works, via the conversion to `int` and back) |
| `addressStealNeeded()` | `currentThrottleIndex`, a number 0–5 | the character with code 0–5, not `'0'`–`'5'` |

So the steal command from the `'T'` handler would name a throttle that doesn't exist, and the steal would fail without an error. This would only matter if WiTcontroller were changed to use the default `'T'` throttle.

### Optional tidy-up

- `stealLoco()`: take the throttle as a `char`, matching the library.
- `addressStealNeededMultiThrottle()`: pass its `multiThrottle` character straight through.
- `addressStealNeeded()`: pass `getMultiThrottleChar(currentThrottleIndex)`.
- Add a debug message in `stealLoco()`, for example `stealLoco(): throttle 0, loco L1234`.

There would be no change in behaviour for throttles `'0'`–`'5'`.

### Testing notes

A loco was acquired from a phone through JMRI and from WiTcontroller connected directly to DCC-EX, and from two phones through JMRI. In every case all the throttles kept the loco and no steal request was sent, so the code path can't be exercised in that setup.

To test it, WiTcontroller would need to be connected to JMRI's WiThrottle server, with a JMRI connection that allows only one throttle per loco, i.e. LocoNet. Then:

1. Acquire a loco on another throttle, such as a phone app.
2. Acquire the same loco on the WiTcontroller.
3. The loco should move to the WiTcontroller, as it does today.

---

## 5. Screen elements that never appear

**Affects:** `connectSsid()`, `connectWitServer()`, `writeOledArray(bool, bool, bool, bool)` and `clearOledArray()`.

### 5a. "Connecting..." messages

**What was wrong:** two lines used `+` where `=` was meant, so the message was built and then thrown away:

- `connectSsid()`: `oledText[2] + "connecting...";`
- `connectWitServer()`: `oledText[3] + MSG_CONNECTING;`

**What changed:**

- **WiThrottle server:** the line now sets `oledText[3] = MSG_CONNECTING`. While the throttle waits for the server to answer, "Connecting..." is shown under the server name, then replaced with "Connected" or "Connection failed". Before, that line stayed blank, which was most noticeable when the server was slow or unreachable.
- **Wi-Fi:** the unused text was deleted instead of fixed. That screen is replaced straight away by "Trying to Connect (0)", so the message could never be read. The Wi-Fi screens look exactly as before.

### 5b. Top divider line (and battery icon)

**What was wrong:** `writeOledArray(bool isThreeColumns, bool isPassword, bool sendBuffer, bool drawTopLine)` passed `false` to the next version of the function instead of `drawTopLine`. Every screen that asked for the line under the top row through it didn't get it, or the battery icon that is drawn with it. That includes the startup, Wi-Fi, server and sleep screens, and the throttle screen with no loco selected. This was introduced in the original project on 30 September 2026, in the commit "New option SHOW_LONGER_FUNCTION_LABELS"; before that, the line was drawn.

**What changed:** `drawTopLine` is passed through. The throttle screen with locos selected is unaffected when `USE_LARGER_FONT_FOR_LOCOS` is on, because that draws its own line. The battery icon only appears if `USE_BATTERY_TEST` is on.

### 5c. Clearing the screen text

**What was wrong:** the screen text has 18 lines (`oledText`, `oledTextInvert`), but `clearOledArray()` only cleared the first 15. The last three are only used by the three-column key list shown by **#**, which fills them in itself, so no leftover text could currently be seen.

**What changed:** `clearOledArray()` clears every line, using the size of the array instead of a fixed number. There is no visible change.

### How to test

1. **Startup:** turn on the throttle. The startup and Wi-Fi screens should have a line under the top row, and "Trying to Connect" should appear as before.
2. **Server connection:** "Connecting..." is shown under the server name until the server answers. On a working network the server usually answers in a fraction of a second, so it is replaced by "Connected" too quickly to read. If no server is found, the throttle never reaches this step. To see it, connect to an address where nothing answers:
   1. On the server list, press **#** to enter an address.
   2. Enter an address on your network that no device uses (for example `192.168.x.250`, using your network's numbers), with any port.
   3. "Connecting..." should be shown for about 3 seconds, then "Connection failed". Before the fix, that line was blank.
3. **No loco:** with no loco selected, the throttle screen should have the line under the top row.
4. **Other screens:** the key list (**#**), menus, function list and throttle screen with locos should look as before, with no leftover text.

---

## 6. Lists of found networks and servers

**Affects:** `browseSsids()`, `selectSsidFromFound()`, `writeOledFoundSSids()`, `browseWitService()`, and a new helper `isConfiguredSsid()`.

### Background

After the Wi-Fi scan, the throttle keeps a list of the networks it found, with room for 60 (`maxFoundSsids`). It shows them 5 per page: keys **0–4** choose one, and **#** shows the next page. After connecting to Wi-Fi, it searches for WiThrottle servers and keeps a list with room for 5 (`maxFoundWitServers`), shown on one screen.

### What was wrong

**6a. More than 60 networks overflowed the list.** `browseSsids()` added every network found, skipping duplicates, without checking whether the list was full. With more than 60 different network names, for example at an exhibition, the extra ones were written past the end of the list into other memory. The networks were also kept in whatever order the Wi-Fi chip reported them, so a network could be left out regardless of its signal strength.

**6b. More than 5 servers could crash the throttle.** `browseWitService()` filled in at most 5 servers, but set the count to the total found. The debug output that follows went through all of them, reading names from memory past the end of the list for the 6th server and beyond.

The DCC-EX "guessed" server (192.168.4.1:2560) can't overflow the list: on a network whose name contains `DCCEX` or `DCC-EX`, the server search is skipped, so the list is empty when it is added. The original review suggested otherwise; that was wrong.

**6c. A key next to an empty line selected a blank network.** `selectSsidFromFound()` checked the key against the room in the list (60), not the number of networks found. For example, with 3 networks found, pressing **4** selected a network with no name and asked for its password, and pressing **#** then left the throttle on a screen with no network name, trying to connect to nothing. `writeOledFoundSSids()` had a similar check, so pages after the first could show, and offer, network names left over from an earlier scan.

### What changed

- **Strongest first, with `SORT_WIFI_NETWORKS` (6a):** with `#define SORT_WIFI_NETWORKS true` in `config_network.h`, the scan results are put in order of signal strength, strongest first, before the list is built, so page 1 shows the strongest networks. Without it, they are listed in the order the scan returned them, as before. Before this fix, the option didn't sort the list at all (see the note below).
- **Strongest kept when full (6a):** if there are more than 60 networks, the weakest are left out, whether or not the list is sorted.
- **Your networks always kept (6a):** a network listed in `config_network.h` is kept even when the list is full. It replaces the weakest network that isn't in `config_network.h`, so automatic connection still works in a crowded venue.
- **Debug message (6a):** for example `browseSsids(): 85 scan results, 60 networks kept`. Scan results include duplicates, such as several access points with the same name.
- **Servers capped at 5 (6b):** the server count is no more than the room in the list.
- **Empty lines ignored (6c):** a key next to an empty line does nothing, and the list stays on screen, with the debug message `selectSsidFromFound(): no network at that position. Ignored`. Pages only show networks from the current scan.

### Note: `SORT_WIFI_NETWORKS` and `USE_FAST_WIFI_SCAN_METHOD`

The README, the example config, the config generator and the change log (v1.98) all describe `SORT_WIFI_NETWORKS` as sorting the found networks by signal strength, with no sorting by default. Before this fix, it didn't: it only called `WiFi.setSortMethod()`, which affects connecting, by choosing the strongest access point when several share one network name. It was also only applied when `USE_FAST_WIFI_SCAN_METHOD` was not set.

Now `SORT_WIFI_NETWORKS` also sorts the list of found networks, as documented, with either scan method. The default is still no sorting. Its effect on connecting, and `USE_FAST_WIFI_SCAN_METHOD`, are unchanged. The README's "WiFi Scanning options" section was updated to describe this.

### How to test

Use a place with several networks in range, where the throttle doesn't connect automatically (for example, away from the network in `config_network.h` set to connect automatically), and press **#** to show the scanned networks if needed.

1. **Strongest first:** with `SORT_WIFI_NETWORKS` set, the numbers in brackets after each network (signal strength; closer to zero is stronger, so -45 is stronger than -80) should go from strongest to weakest down each page and on to the next. Without it, they are in scan order, as before.
2. **Empty lines:** on a page with fewer than 5 networks, press a number with no network next to it. The list should stay on screen. Before the fix, a password screen for a blank network was shown.
3. **Choosing a network:** choose a real network. It should connect as before.
4. **Normal start:** where a network in `config_network.h` is in range, it should connect as before.

6a's 60-network limit and 6b's 5-server limit can't easily be recreated; check that everything else works as before.

---

## 7. Choosing a loco by its position in a consist

**Affects:** `releaseOneLocoByIndex()`, the `KEYPAD_USE_EDIT_CONSIST` keys in `doKeyPress()`, and `MENU_ITEM_EDIT_CONSIST` in `doMenuCommand()`.

### Background

With `CONSIST_RELEASE_BY_INDEX true`, dropping one loco from a consist uses the drop-loco menu item, which lists the locos numbered from **0**, followed by the number shown and **#**. **#** on its own drops them all.

Editing a consist uses the edit-consist menu item. It lists the locos except the lead (0), and pressing a loco's number flips its facing. The number can also be typed straight after the menu item.

### What was wrong

**7a. One past the last position was accepted, which could crash the throttle.** All three checks used `<=` the number of locos, so with 2 locos (positions 0 and 1), position 2 was accepted too. The throttle then asked the WiThrottleProtocol library for the loco at that position. `getLocomotiveAtPosition()` doesn't check the position, so it read past the end of its list, most likely restarting the throttle, or sending a release or direction command with a garbage loco name. The original review described this as "probably harmless"; that was wrong.

**7b. Pressing 0 on the edit-consist screen flipped the lead loco.** The screen doesn't show the lead, but the keys accepted **0**. Typing the number straight after the menu item already refused 0 ("can't change lead"). Flipping the lead made every other loco face the opposite way relative to it, so all of them gained or lost the `'` mark on the main screen.

   Not changing the lead was always the intent, although the README didn't say so directly:
   - README: "Able to change the facing of the **additional** locos in the consists/MUs".
   - The original code for typing the number after the menu item already refused 0, with the comment `// can't change lead`.
   - `writeOledAllLocos()`: "for the loco heading menu, we don't want to show the loco 0 (lead) as an option".

   The README's description of the edit-consist menu item now also says that the lead loco can't be changed, and why.

### What changed

- **Real positions only (7a):** all three checks accept positions from 0 up to one less than the number of locos. Anything else is ignored, with a debug message such as `releaseOneLocoByIndex(): no loco at position 2. Ignored`.
- **0 ignored on the edit-consist screen (7b):** the keys on that screen refuse **0**, like typing the number after the menu item.

The library's missing check in `getLocomotiveAtPosition()` was not changed; WiTcontroller no longer asks it for a position that doesn't exist.

### Note: what the two screens show (deliberate, not changed)

| Screen | What is shown | Changes when the consist is reversed? |
|---|---|---|
| Main throttle screen | `'` after a loco (`DIRECTION_REVERSE_INDICATOR`): the loco **faces** the opposite way to the lead | No |
| Edit-consist and drop-loco lists | Highlighted: the loco is **running in reverse** at the moment | Yes |

So when the whole consist is reversed, every loco is highlighted on the edit-consist screen, while the `'` marks on the main screen stay the same. This was reviewed and is intended to stay as it is.

### Also noticed (not changed)

Dropping one loco from a consist clears the function labels for the whole throttle, so the function list shows blank names for the locos that remain. This is existing behaviour, also in `releaseOneLoco()`, and is not part of this fix.

### How to test

Acquire two locos on one throttle (if the throttle drops the first loco when acquiring another, turn off "drop before acquire" first).

1. **Drop a real loco:** in the drop-loco menu, enter **1** and **#**. The second loco should be released, as before.
2. **Drop one past the end:** acquire the second loco again, then in the drop-loco menu enter **2** and **#**. Nothing should happen, and the serial monitor should show "no loco at position 2". Before the fix, this could restart the throttle.
3. **Edit the consist:** open the edit-consist screen and press **1**. The second loco's facing should flip, as before.
4. **Lead and past the end:** on the edit-consist screen, press **0**, and separately **2**. Neither should change anything, and the serial monitor should show "no loco that can be changed".

---

## 8. Wake-up pin

**Affects:** `setup()`.

### Background

The README says: "Pressing the Encoder button while the ESP32 is in Deep Sleep will revive it." `setup()` does this by telling the ESP32 to wake from deep sleep when one pin goes LOW (`esp_sleep_enable_ext0_wakeup()`).

### What was wrong

The pin was fixed at GPIO 13:

```cpp
esp_sleep_enable_ext0_wakeup(GPIO_NUM_13,0); //1 = High, 0 = Low
```

GPIO 13 is the encoder button only with the default wiring (`ROTARY_ENCODER_BUTTON_PIN 13` in `static.h`). With the button on another pin, pressing it didn't wake the throttle. If GPIO 13 was used for one of the encoder's turning lines (`ROTARY_ENCODER_A_PIN` or `ROTARY_ENCODER_B_PIN`), turning the knob woke it instead, and if the knob rested at a position where that line was LOW, it could wake as soon as it went to sleep.

### What changed

The wake-up pin is now the configured encoder button pin:

```cpp
esp_sleep_enable_ext0_wakeup((gpio_num_t) ROTARY_ENCODER_BUTTON_PIN,0); //1 = High, 0 = Low  - wake on the encoder button
```

Only pins that can wake the ESP32 from deep sleep (RTC GPIOs: 0, 2, 4, 12–15, 25–27, 32–39) work for this; 12, 13 and 14 all can.

Not changed: There is no separate wake-up pin option, and the throttle doesn't wait for the button to be released before sleeping. Because of the delay between the button press and the throttle going to sleep (`deepSleepStart()` shows its message for 2 seconds first, or 10 seconds for an automatic sleep), the button is no longer held when sleep starts, and this has been tested and is working. If a problem with an immediate reboot is ever seen because the button is sensed as still held, a wait for the button to be released before sleeping can be added.

**Note on GPIO 12:** GPIO 12 is also a strapping pin that helps select the flash voltage at start-up. Pressing a button on it pulls it LOW, which is the safe direction, so waking this way is fine. This has been tested and is working on a throttle with the button on GPIO 12.

### How to test

Put the throttle to sleep, for example by pressing the encoder button while the network list or server list is shown.

1. **Press the knob:** it should wake.
2. **Turn the knob only (after sleeping again):** it should stay asleep.
3. **Leave it for a minute:** it shouldn't wake by itself.
4. **Button on GPIO 12:** repeat on a throttle with `ROTARY_ENCODER_BUTTON_PIN 12`.

---

## 9. Retrying a single defined network forever (for discussion with the developer)

**Status:** for discussion with the developer. No code has been changed.

**Affects:** `showListOfSsids()`, `connectSsid()` and `connectWitServer()`. Only throttles with **exactly one** network in `config_network.h` (`maxSsids == 1`) are affected.

### Background

`config_network.h` can list several networks (`ssids[]`, `passwords[]`). After a failed connection, the throttle returns to the list of those networks (`showListOfSsids()`) instead of the scanned list (`SSID_CONNECTION_SOURCE_LIST`), and waits for one to be chosen.

If only one network is listed, there is nothing to choose, so `showListOfSsids()` selects it automatically:

```cpp
    if (maxSsids == 1) {
      selectedSsid = ssids[0];
      selectedSsidPassword = passwords[0];
      ssidConnectionState = CONNECTION_STATE_SELECTED;
      ...
    } else {
      ssidConnectionState = CONNECTION_STATE_SELECTION_REQUIRED;
      keypadUseType = KEYPAD_USE_SELECT_SSID;
    }
```

### What happens

For a throttle with one defined network, taken somewhere that network isn't available (for example, from home to a friend's house):

1. `connectSsid()` tries to connect up to 3 times, waiting `SSID_CONNECTION_TIMEOUT` (default 10 seconds) each time.
2. All attempts fail. It shows `MSG_CONNECTION_FAILED` for 2 seconds, calls `WiFi.disconnect()`, and sets `ssidConnectionState = CONNECTION_STATE_DISCONNECTED` and `ssidSelectionSource = SSID_CONNECTION_SOURCE_LIST`.
3. The main loop calls `showListOfSsids()`, which finds `maxSsids == 1` and selects the same network again.
4. Back to step 1. It repeats until the battery runs out. The user has no chance to rescan, choose another network or type a password, because the throttle never waits for a key press.

There is also no automatic sleep. `checkForShutdownOnNoResponse()` puts the throttle to sleep if `millis() - startWaitForSelection > MAX_HEARTBEAT_PERIOD` (4 minutes by default), but `showListOfSsids()` sets `startWaitForSelection = millis()` each time it runs, which is once per loop above.

The same loop happens when the Wi-Fi connects but the WiThrottle server can't be reached, for example if the command station is switched off. `connectWitServer()` also sets `ssidConnectionState = CONNECTION_STATE_DISCONNECTED` and `ssidSelectionSource = SSID_CONNECTION_SOURCE_LIST` when `client.connect()` fails, so a throttle with one defined network reconnects to Wi-Fi and fails again every few seconds.

With two or more networks defined, the list is shown and the throttle waits for a key press, so this doesn't happen.

### Proposed change

Auto-select the single network only on the **first** attempt. After a failure, behave as for several networks: show the list and wait.

- Add a flag, `bool lastConnectionFailed = false;`.
- Set it to `true` in `connectSsid()` when the Wi-Fi connection fails, and in `connectWitServer()` when `client.connect()` fails.
- Set it to `false` in `connectSsid()` when the Wi-Fi connection succeeds.
- In `showListOfSsids()`, only auto-select if the flag is not set:

```cpp
    if ( (maxSsids == 1) && (!lastConnectionFailed) ) {
      // as now: select the only network automatically
    } else {
      ssidConnectionState = CONNECTION_STATE_SELECTION_REQUIRED;
      keypadUseType = KEYPAD_USE_SELECT_SSID;
    }
```

After a failure the user sees the list (`0: <network>`) and can:

- Press **0** to try again.
- Press **#** to scan, and choose another network, or type a password.
- Do nothing: the 4-minute timer is no longer restarted, so the throttle goes to sleep and saves the battery.

Not changed: a throttle with one defined network still connects to it automatically at start-up, and throttles with several networks behave as now. `AUTO_CONNECT_TO_FIRST_DEFINED_SERVER` and `AUTO_CONNECT_TO_ANY_DEFINED_SERVER` only apply after a scan, so they are not affected.

### Alternatives considered

- **Return to the scanned list after a failure:** this would rescan every time (about 15 seconds). With an automatic connection option set, it could also select the same failing network again, for example when the network is in range but the password is wrong, so the loop would remain.
- **Limit the number of retries:** this needs a counter and a rule for when to stop. The flag stops after one failed round, and a retry is one key press.

### How to test, when it is done

Use a throttle with only one network in `config_network.h`, with the name temporarily changed to one that doesn't exist (for example, add `x` to the end).

1. **Before the change:** after "Connection failed" it tries again immediately, and keeps going.
2. **After the change:** after one round of attempts it shows `0: <network>` and waits. **0** tries again, and **#** shows the scanned networks.
3. **Left alone:** it goes to sleep after about 4 minutes.
4. **Working network:** with the correct name, it still connects automatically at start-up.
5. **Server unreachable (optional):** with the Wi-Fi working but the command station switched off, it stops after one failed server connection and shows the list instead of reconnecting repeatedly.

---

# Tidy-ups

Changes that make the code safer or clearer without changing what the throttle does.

| # | Tidy-up | Status |
|---|---|---|
| T1 | [Debug line macro behaves as one statement](#t1-debug-line-macro-behaves-as-one-statement) | Tested OK |
| T2 | [Correct encoder mode constant on the password screen](#t2-correct-encoder-mode-constant-on-the-password-screen) | Tested OK |
| T3 | [Menu key length checks](#t3-menu-key-length-checks-for-discussion-with-the-developer) | For discussion with the developer, no code changed |

## T1. Debug line macro behaves as one statement

**Affects:** the `debug_println` macro at the top of `WiTcontroller.ino`.

**Before:** with debug output on (`WITCONTROLLER_DEBUG 0`), `debug_println(...)` expanded to four statements:

```cpp
#define debug_println(params...) Serial.print(params); Serial.print(" ("); Serial.print(millis()); Serial.println(")")
```

In a line such as `if (x) debug_println("...");` without braces, only the first statement would depend on the `if`, and the rest would always run. No code was written that way, so there was no visible problem.

**What changed:** the statements are wrapped in `do { ... } while (0)`, the standard way to make a macro behave as a single statement:

```cpp
#define debug_println(params...) do { Serial.print(params); Serial.print(" ("); Serial.print(millis()); Serial.println(")"); } while (0)
```

The debug output is unchanged.

## T2. Correct encoder mode constant on the password screen

**Affects:** `writeOledEnterPassword()`.

**Before:** `encoderUseType = KEYPAD_USE_ENTER_SSID_PASSWORD;` set the encoder mode using a keypad constant (value 10). It worked only because the code treats any value other than `ENCODER_USE_OPERATION` (0) as password entry.

**What changed:** `encoderUseType = ENCODER_USE_SSID_PASSWORD;`. The behaviour is unchanged.

## How to test T1 and T2

1. Build all the throttles; they should compile without errors.
2. Use the throttle normally: connect, acquire a loco, run it and use some functions. The serial monitor output should look as before, with the time in brackets at the end of each line.
3. For T2, if possible, enter a Wi-Fi password using the encoder on the password screen. It should work as before.

## T3. Menu key length checks (for discussion with the developer)

**Status:** for discussion with the developer. No code has been changed.

**Affects:** `doKeyPress()`, in the handling of number keys for `KEYPAD_USE_OPERATION`.

`menuCommand` holds the keys typed so far after **\***. `index1` is the menu number of the first key typed, and `index2` of the second (subtracting 48 turns the character `'3'` into the number 3).

**Current code:**

```cpp
            int index0 = key-48;
            int index1 = 0;
            if (menuCommand.length() >= 0) index1 = menuCommand.charAt(0)-48;
            int index2 = 0;
            if (menuCommand.length() >= 1) index2 = menuCommand.charAt(1)-48;
```

**Proposed code** (only the two numbers in the `if` checks change):

```cpp
            int index0 = key-48;
            int index1 = 0;
            if (menuCommand.length() >= 1) index1 = menuCommand.charAt(0)-48;
            int index2 = 0;
            if (menuCommand.length() >= 2) index2 = menuCommand.charAt(1)-48;
```

**Why:** `length() >= 0` is always true, so with nothing typed yet `index1` becomes `0 - 48 = -48` (reading a character that isn't there gives 0). Likewise `length() >= 1` reads a second character that isn't there when only one key has been typed. The intent appears to be "if there is a first (or second) character".

**Effect:** none in practice. The code that uses `index1` and `index2` always checks the length first, and whenever it uses them the old and new code give the same values. The only difference is that a variable that is never used in that case stays 0 instead of becoming -48. This would make the checks say what they mean.

**Question for the developer:** were `>= 0` and `>= 1` intended to be `>= 1` and `>= 2`?

---

# Enhancements

New features suggested while testing the fixes. They are kept separate from the numbered bug fixes above.

| # | Enhancement | Status |
|---|---|---|
| E1 | [Connect automatically to any network in `config_network.h`](#e1-connect-automatically-to-any-network-in-config_networkh) | Tested OK |
| E2 | [Your networks first in the found network list](#e2-your-networks-first-in-the-found-network-list) | Tested OK |

---

## E1. Connect automatically to any network in `config_network.h`

**Status:** tested OK.

**Affects:** `browseSsids()`, a new option `AUTO_CONNECT_TO_ANY_DEFINED_SERVER` (default in `static.h`), `config_network_example.h`, `config_network_generator.html` and the README.

### Before

With `#define AUTO_CONNECT_TO_FIRST_DEFINED_SERVER true`, after the Wi-Fi scan `browseSsids()` only looked for the **first** network in `config_network.h` (`ssids[0]`). If that network wasn't found, the throttle showed the list of networks it found and waited for one to be chosen, even if another network from `config_network.h` was in range. This matches the option's description ("Autoconnect to first SSID in the list above"), so it was working as designed, but it doesn't suit throttles used in more than one place, such as at home and at a club.

### What changed

A new option in `config_network.h`:

```cpp
#define AUTO_CONNECT_TO_ANY_DEFINED_SERVER true
```

After the scan, the throttle goes through the networks in `config_network.h` **in order**, and connects to the first one that was found. The order in `config_network.h` is the priority order. If none of them is found, the list of found networks is shown, as before.

`AUTO_CONNECT_TO_FIRST_DEFINED_SERVER` is kept and works as before, so existing configs are unaffected. Because "any" does everything "first" does, and more, "any" takes precedence:

| `ANY` | `FIRST` | Behaviour |
|---|---|---|
| on | off | Connect to the first network in `config_network.h` that was found |
| off | on | Connect only to the first network in `config_network.h`, as before |
| on | on | As `ANY`; the build shows a warning that `FIRST` is ignored, and the serial monitor says so |
| off | off | No automatic connection, as before |

Like `AUTO_CONNECT_TO_FIRST_DEFINED_SERVER`, it only applies after a Wi-Fi scan; with `BYPASS_WIFI_SCAN_ON_STARTUP` there is no scan to find which networks are in range.

### How to test

Add `#define AUTO_CONNECT_TO_ANY_DEFINED_SERVER true` to `config_network.h`, with at least two networks listed there.

1. **First network in range:** it connects to it automatically, as before.
2. **Only the second network in range:** it connects to the second network automatically. Before, the list of found networks was shown.
3. **None in range:** the list of found networks is shown.
4. **Both options set:** the build shows the warning, and the behaviour is as `ANY`.
5. **Only `FIRST` set (without `ANY`):** behaviour is the same as before.

**NOTE:** The original `#define AUTO_CONNECT_TO_FIRST_DEFINED_SERVER true` was left in place to "grandfather" in previous configurations. The code could be simplified a little by removing the `#define AUTO_CONNECT_TO_FIRST_DEFINED_SERVER true` code and only using the new `#define AUTO_CONNECT_TO_ANY_DEFINED_SERVER true`. This is left up to the discretion of the developer. While both are kept, there can be a warning when both are defined (a `#warning` in `static.h`, saying that `AUTO_CONNECT_TO_FIRST_DEFINED_SERVER` is ignored). It is only a warning, not an error, so the code still builds and loads. 

---

## E2. Your networks first in the found network list

**Status:** tested OK.

**Affects:** `browseSsids()`, and a new helper `configuredSsidIndex()` (used by `isConfiguredSsid()`). README "WiFi Scanning options" updated.

### Before

With `SORT_WIFI_NETWORKS` (see item 6), the list of found networks was sorted by signal strength only. A network from `config_network.h` that was further away could be pages down the list, among dozens of others at a busy venue.

### What changed

With `#define SORT_WIFI_NETWORKS true`, the found networks are listed in two groups:

1. **Networks listed in `config_network.h`** that the scan found, in the order they are listed in `config_network.h`. This matches the priority idea of E1.
2. **All other networks**, strongest signal first.

Without `SORT_WIFI_NETWORKS`, the list is in scan order, as before. The 60-network limit, and keeping networks from `config_network.h` when the list is full, are unchanged.

### How to test

The list is only shown when the throttle doesn't connect automatically, so test where the first network in `config_network.h` isn't in range, or with `AUTO_CONNECT_TO_FIRST_DEFINED_SERVER` temporarily off.

1. **Your network on top:** a network from `config_network.h` that is in range is at the top, as **0**, even if other networks have stronger signals (the number in brackets).
2. **The rest:** the other networks follow, strongest first.
3. **Several of yours:** if more than one network from `config_network.h` is in range, they are listed in the order they appear in `config_network.h`.

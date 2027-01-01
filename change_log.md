# Change Log

<img src="images/witcontroller_icon.png" width="50" style="float:right;" />

- [Version Information](#versions)
- [TODO List](#todo)

----

## Versions

### V1.128 (2027-01-01)

- Bug fix for the missing display of the version number.  This also improves how/when writeBattery() is called.
- Bug fix for the vertical oLED format not working out the number of lines in the menu correctly in the SSID and WiT loops

### V1.127 (2026-12-31)

- Separated the ssid loop, withrottle loop and the delegate code into separate .cpp files under src/wifi.
- Deal with more WiThrottle servers than can fit on one page.
- Fix some oddities in the Browse SSIDs page and Browse Wit Services page.
- Fix some oddities in the Shutdown page.

### V1.126 (2026-12-28)

- Needed to rethink how the include for the ...ui.cpp files would work due to a limitation on how the Arduino IDE deals with includes that reference defined values.  
The new `TARGET_UI_FILE` define will now only work if you are using VSC.  
For the Arduino IDE it is hard coded to use 'src/ui/oled_ui.cpp'.
- Moved the ...ui.cpp and screen-profile/... .h files under the 'src' folder.
- Bug fix for the Function list not being able to go to the next page.

This is not completely ready, so it is available, but I will not do a release yet.

### V1.125 (2026-12-17 - 28)

- Rework of the way the menu options line is stored and written. Separated from the oledText array.
- Added the concept of screen profiles.  Only two available for the moment: `SCREEN_128_64` and `SCREEN_64_128`.  Defaults to `SCREEN_128_64`.  
  Use `#define SCREEN_SIZE SCREEN_64_128`  
  This was not completely ready, so did not do a release.
- Separated the oLED UI code into a new file to make it easier to support different screen types in the future.  Modified so that the ui specific .cpp file is required to implement all the write...() methods.
- AI rewrite of the mDNS search to make it non-blocking.

### V1.124 (2026-12-14)

- Added GUEST_MODE_ALLOWED_BUTTON_PINS to limit which additional buttons work in guest mode. All are allowed if it is not defined.

### V1.123 (2026-11-24)

- don't show the direct action list at the end of the function list.

### V1.122 (2026-11-23)

- change GUEST_MODE_ALLOW_NEXT_THROTTLE to default to false

### V1.121 (2026-11-06)

- Added scrolling to the Turnout/Points, Routes and Function Labels menus.
- New option SHOW_LONGER_ROUTE_AND_TURNOUT_LABELS  defaults to false
- Fixed a quirk with ENCODER_INVERT_ROTATION_WHEN_REVERSED

### V1.120 (2026-10-05)

- New option HIDE_FUNCTION_NUMBERS_WITH_LABELS

### V1.119 (2026-09-30)

- New option SHOW_LONGER_FUNCTION_LABELS

### V1.118 (2026-09-22)

- New option USE_LARGER_FONT_FOR_LOCOS
- Bug fix. Don't clear the function states when selecting a subsequent loco of a consist
- Ignore entered DCC addresses greater than 10239 or equal to 0

### V1.117 (2026-09-22)

- New, experimental, configuration button generation page
- New, experimental, configuration network generation page
- New option SPEED_ZERO_ON_DIRECTION_CHANGE from Nico/ocin
- New option DEFAULT_SPEED_STEP_MULTIPLIER from Nico/ocin

### V1.116 (2026-09-16)

- Disable all custom menu commands if guest mode is active.

### V1.115 (2026-09-15)

- Added option to allow the use of the keypad direct commands in guest mode. It is disabled by default.
- Added separate option for allowing NEXT_THROTTLE in guest mode. It is disabled by default.

### V1.114 (2026-09-15)

- Added the optional custom menu commands

### V1.113 (2026-09-08)

- Added Guest Mode - modified from the code from Will Jayne - Coventry Railworks
- Added Function Search - modified from the code from Will Jayne - Coventry Railworks
- Moved contents on config_keyboard_etc.h to static.h

### V1.112 (2026-08-05)

- Increase the number of supported custom commands to 11

### V1.111 (2026-04-11)

- bug fix for 1.110

### V1.110 (2026-04-11)

- Now 'guesses' that there will be a server on 192.168.4.1:2650 if the SSID name contains "DCCEX" or "DCC-EX"

### V1.109 (2026-03-06)

- Added ``#define ENCODER_SENSITIVITY``  Default is now 85 for the encoder acceleration instead of the previously fixed 100, but can be overridden
- Added feature to automatically store all entered passwords in non-volatile memory.

### V1.108 (2026-02-23)

- When trying to connect to a DCC-EX EX-CommandStation it will now try the 'guessed' password on the first attempt.  Then, if it fails to connect, it will ask for the password on the second attempt.

### V1.107 (2026-02-11)

- Dutch translations by Hans Metselaar

### V1.106

- bug fix for the user defined menus

### V1.105

- Initial Chinese language support.  Needed a new define to be able to override the direction font

### V1.104

- Option to invert the meaning of the encoder rotation when the loco is reversed ``#define ENCODER_INVERT_ROTATION_WHEN_REVERSED true``

### V1.103

- Option to bypass the initial WiFi scan ``#define BYPASS_WIFI_SCAN_ON_STARTUP true``

### V1.102

- Included a 15 second timeout for the new SSID scan

### V1.101

- If the SSID scan fails, it lets you choose from the list in the config_network.h 

### V1.100

- Changed the SSID scan to a non-blocking approach 

### V1.99

- removed some of the code added in the previous version as it was not proving to be helpful.

### V1.98

- The SSID scan will no longer sort by default
- Addition of two defines for the SSID scan ``SORT_WIFI_NETWORKS`` and ``USE_FAST_WIFI_SCAN_METHOD``
  - Use ``#define SORT_WIFI_NETWORKS true`` to sort the SSIDs
  - Use ``#define USE_FAST_WIFI_SCAN_METHOD true`` to use a faster scanning method
- Now disconnects the WiFi as a precaution on startup
- Fixed a bug with use of the WiFi country codes
- Realised that ``#define ENFORCED_COUNTRY_CODE true`` is not actually used by the code.  I will look into that later

### V1.97

- Additional logging

### V1.96

- Changed the default for ``USE_BATTERY_SLEEP_AT_PERCENT`` to ``#define USE_BATTERY_SLEEP_AT_PERCENT 0``.  This turns the automatic sleep on low battery off by default.

### V1.95

- Added MDNS_WAIT_TIME define

### V1.94

- EStop bug fix from https://github.com/markwtech

### V1.93

- Added define for DEFAULT_HEARTBEAT_PERIOD. Defaults to 10 seconds.  Only needed if the server does not send the period as it should.

### V1.92

- Additional button option SLEEP.  Will put the ESP32 to sleep. (i.e. turn off)

### V1.91

- Optional use of the WiFi Country Code. See ``config_network_example.h`` for more information

### V1.90

- Option to release locos in consist/mu by the index rather than the Address. New optional ``#define CONSIST_RELEASE_BY_INDEX true``

### V1.89

- Bug fix for SPEED_STOP SPEED_UP SPEED_DOWN SPEED_UP_FAST SPEED_DOWN_FAST E_STOP SPEED_MULTIPLIER

### V1.88

- Additional actions to change to specific throttle  THROTTLE_1 THROTTLE_2 THROTTLE_3 THROTTLE_4 THROTTLE_5 THROTTLE_6

### V1.87

- support UTF8 fonts better
- Italian Translations by Roberto B
- able to override the default font (not recommended)
- add define for ``CUSTOM_APPNAME``

### V1.86

- added missing debug messages for the battery

### V1.85

- bug fix for when using the Arduino IDE

### V1.84

- New set of defines to allow for an indefinite number of additional buttons. This requires the use of new set of defines that override the old style ones. <br/> At the moment you can only have up to 11 buttons.
- Bug fix for momentary functions selected from the roster

### V1.83

- log any unknown commands from the server.  Requires WiThrottleProtocol version 1.1.26 or later

### V1.82

- Made ``RESTORE_ACQUIRED_LOCOS`` default to true.
  - Added an Extra Menu option to save the current locos
  - Removed the save when deliberately disconnected or slept the device (extra menu ``#96`` or ``#97``)

### V1.81

- Show the battery status on the Start, SSID browse, Wit browse and Shutdown screens.

### V1.80

- Added ``RESTORE_ACQUIRED_LOCOS`` option. If this option is enabled, and you have deliberately disconnected or slept the device (extra menu ``#96`` or ``#97``), then the next time you connect the device it will try to load the previously acquired locos.

### V1.78

- Added ``DROP_BEFORE_ACQUIRE`` option and also toggle for this in the Extras menu

### V1.77

- Bug fix for when a DCC-EX EX-CommandStation has the password changed from the default.
- The additional CR+LF are now sent ahead of all commands to all command stations by default. This was originally only sent for WiFiTrax, but other commercial CSs seem to have the same issue that this resolved. This can be disabled if needed with ``#define SEND_LEADING_CR_LF_FOR_COMMANDS false`` in ``config_network.h``.
- Added a message when the server has just connected and is caught up receiving the roster etc. and is unable to process commands yet.

### V1.76

- Option to automatically acquire the only roster entry on connection to the WiThrottle server, but only if there is ***only one*** roster entry.  ``#define ACQUIRE_ROSTER_ENTRY_IF_ONLY_ONE true``

### V1.75

- Option for up to four start-up commands ``#define STARTUP_COMMAND_1 ""`` .. ``#define STARTUP_COMMAND_4 ""``

### V1.74

- German translations by Bastian Zechendorf.
- Made it simpler to change the language.
- Improvements for non-English language display.
- Bug fix. Removed duplicated first entry in the Roster (at the end).

### V1.73 (2026-10-16)

- Add debug level option ``#define DEBUG_LEVEL``
- A bug in the heartbeat send in the protocol library was fixed at the same time as this release.
- if heartbeat is enabled, deliberately send the command to server to start it. (I had previously assumed that this was not required.)

### V1.72

- add the ability to sort the roster with the new define ``ROSTER_SORT_SEQUENCE``

  - 0 = no sorting.  As it comes from the server
  - 1 = sort by name (first 10 chars only)  - Default
  - 2 = sort by DCC Address

### V1.71

- add the ability to define the consist follow function options for all 32 functions ``CONSIST_FUNCTION_FOLLOW_F0`` to ``CONSIST_FUNCTION_FOLLOW_F31``

### V1.70

- add define to enable or disable the heartbeat by default    ``#define HEARTBEAT_ENABLED true``

### V1.69

- New define added for if no response is received from the server in the specified period (milliseconds), shut down. MAX_HEARTBEAT_PERIOD   default is 4 minutes = 240000 

### V1.68

- improve bouncing on the pot values
- bug fix for functions list & menus closing when the pot value bounces

### V1.67

- bug fix for adding locos greater than 300 and less than 499

### V1.66

- Add support for setting the additional button as latching or non-latching, overriding the WiThrottle defaults. Requires WiThrottleProtocol version 1.1.24.

### V1.65

- Fix for individual loco direction (facing) changes in a consist. Requires WiThrottleProtocol version 1.1.23 or later

### V1.63 - v1.64

- bug fix for the user defined menus

### V1.62

- rewrite of the menu code to support user defined menus
- bug fix for the Edit Consist not working

### V1.61

- Bug fix - Speed step multiplier not being displayed
- Added screenshots to the Readme

### V1.60

- ignore broadcast alert "Steal from other WiThrottle or JMRI throttle Required"

### V1.59

- Experimental attempt to automatically steal locos on Dijitrax systems

### V1.58

- bug fix when not using the battery test

### V1.56 / 1.57

- Moved the battery position to the top line
- added an Action to show or hide the battery
- Added some of the UI improvements from HandCab
- Fixed the E_STOP VS E_STOP_CURRENT_LOCO. Requires WiThrottleProtocol version 1.1.20 to actually work differently.
- Updated documentation. (Particularly on the use of the battery)

### V1.55

- automated fix the latest versions of the ESP32 Board Library (3.0.0 and later) having renamed an attribute. The code now automatically adjusts for this.  
- German translation file included

### V1.54

- minor format change

### V1.53

- Add support for hardware build that utilises a bare EC11 rotary encoder (with no physical resistor pullups) in place of the KY040 encoder module (which incorporates physical pullups)
- This version will switch on GPIO internal pullups if EC11_PULLUPS_REQUIRED is set true in config_buttons.h
- added auto deep sleep on low battery 

### V1.52

- Made two changes in main code 1. Comment out random values when displaying battery percentage
- and 2.Invert logic for the test to display the battery percentage 

### V1.51

- changed option to have the battery to show icon as well as a percent

### V1.50

- option to have the battery to show as a percent

### V1.49

- change the battery check to once ever 10 seconds

### V1.48

- change the battery charge level to an icon/glyph

### V1.47

- support for optionally using a voltage divider to show the battery charge level

### V1.46

- support for optionally using a potentiometer (pot) instead of the encoder for the throttle

### V1.45

- support for 4x4 keypads

### V1.44

- support for optional custom commands

### V1.43

- bug fix
- text, button and display PIN configurations moved to defines that can be overridden in personal config_buttons_etc.h files
- no functional changes

### V1.42

- minor bug fix

### V1.41

- support for broadcast messages. Requires WiThrottleProtocol version 1.1.12 or later.

### V1.40

- fix for the debounce of the rotary encoder button. Will now ignore rotations when the button is pressed for (default) 200ms.  The #define for the debounce has been moved from config_keypad_etc.h to config_buttons as: #define ROTARY_ENCODER_DEBOUNCE_TIME 200

### V1.38 & V1.39

- fix problem with wifiTrax

### V1.36 & V1.37

- failed attempt to fix problem with wifiTrax

### V1.35

- add option to send commands twice

### V1.34

- minimum time separation/delay between commands sent

### V1.33

- changes to allow the use of VSC

### V1.32

- add support for 32 functions
- bypass WiT server search if EX-CS is in AP mode

### v1.31

- option to auto-connect to first SSID

### prior

- various

### Initial commit (2022-04-25)

- Initial commit

----

## TODO

- Sort out the scrolling in the two 'browsing' pages + the shutdown page
- Remove the need to press '#' on the drop loco screen, if drop by index is enabled (the default)
- Speed button repeat (i.e. hold the keypad button down)
- Deal with unexpected disconnects better
  - automatic attempt to reconnect

Nice to have

- Show the battery state on the connect screens
- Additional translation files
- Use the encoder to select menu items
- Keep a list of IP addresses and ports if mDNS doesn't provide any

----

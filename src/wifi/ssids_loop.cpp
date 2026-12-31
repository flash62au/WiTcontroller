#include <Arduino.h>
#include <ESPmDNS.h>  
#include <WiFi.h>
#include <WiThrottleProtocol.h>
#include <Keypad.h>
// #include <U8g2lib.h>

#include "ssids_loop.h"
#include "../../WiTcontroller.h"
// #include "../../config_buttons.h"
#include "../../config_network.h"
#include "../../static.h"


// *********************************************************************************
// wifi / SSID 
// *********************************************************************************

void ssidsLoop() {
  if (ssidConnectionState == CONNECTION_STATE_DISCONNECTED) {
    if (ssidSelectionSource == SSID_CONNECTION_SOURCE_LIST) {
      showListOfSsids(); 
    } else {
      browseSsids();
    }
  }
  
  if (ssidConnectionState == CONNECTION_STATE_PASSWORD_ENTRY) {
    enterSsidPassword();
  }

  if (ssidConnectionState == CONNECTION_STATE_SELECTED) {
    connectSsid();
  }
}

void browseSsids() { // show the found SSIDs
  debug_println("browseSsids()");

  double startTime = millis();
  double nowTime = startTime;

  debug_println("Browsing for ssids");
  clearOledArray(); 
  setAppNameInOledText();
  writeBattery();
  dotCount = 0;
  resetMenuScrollingRefreshCounters();
  writeBrowsingForSsids();

  debug_print("Setting Scan Method");
  #ifdef USE_FAST_WIFI_SCAN_METHOD
    debug_println("- Fast Scan Method");
    WiFi.setScanMethod(WIFI_FAST_SCAN);
  #else
    debug_println("- All Scan Method");
    WiFi.setScanMethod(WIFI_ALL_CHANNEL_SCAN);

    #ifdef SORT_WIFI_NETWORKS
      debug_println("Setting Sort Method - By Signal");
      WiFi.setSortMethod(WIFI_CONNECT_AP_BY_SIGNAL);
    #endif
  #endif
  
  debug_println("Starting Scan");
  WiFi.scanNetworks(true);

  debug_println("Waiting for Scan Results");
  int numSsids = -1;
  dotCount=0;
  double dotTime = millis();
  while ( (numSsids < 0)  && ((nowTime-startTime) <= 15000) ) { // wait up to 15 seconds
    numSsids = WiFi.scanComplete();
    // debug_print(" ");debug_print(numSsids);debug_print(" ");
    nowTime = millis();

    if (nowTime-dotTime >= SCROLLING_MENU_REFRESH_PERIOD) {
      dotTime = millis();
      dotCount++;
      debug_print(".");
      writeBattery();
      writeBrowsingForSsids();
      checkMenuScrollingRefreshCounters();
    }
  }
  debug_println("");
  debug_println("Scan Complete");

  startWaitForSelection = millis();

  foundSsidsCount = 0;
  if (numSsids < 0) {  // -2
    // debug_println(" ");debug_print(numSsids);debug_print(" ");
    debug_println("Scan failed or no SSIDs found");
    ssidSelectionSource = SSID_CONNECTION_SOURCE_LIST;
    writeNoFoundSsids();
    delay(2000);
  } else {
    // with SORT_WIFI_NETWORKS, go through the scan results with networks from config_network.h first,
    // in the order they are listed there, then the rest strongest signal first.
    // Otherwise use them in the order the scan returned them
    int *scanOrder = new int[numSsids];
    #ifdef SORT_WIFI_NETWORKS
      int *configRank = new int[numSsids];  // position in config_network.h, or maxSsids if not in it
      for (int i=0; i<numSsids; i++) {
        configRank[i] = configuredSsidIndex(WiFi.SSID(i));
        if (configRank[i] < 0) configRank[i] = maxSsids;
      }
    #endif
    for (int i=0; i<numSsids; i++) {
      int j = i;
      #ifdef SORT_WIFI_NETWORKS
        while ( (j>0) 
          && ( (configRank[i] < configRank[scanOrder[j-1]]) 
            || ( (configRank[i] == configRank[scanOrder[j-1]]) && (WiFi.RSSI(i) > WiFi.RSSI(scanOrder[j-1])) ) ) ) {
          scanOrder[j] = scanOrder[j-1];
          j--;
        }
      #endif
      scanOrder[j] = i;
    }
    #ifdef SORT_WIFI_NETWORKS
      delete[] configRank;
    #endif

    for (int n = 0; n < numSsids; n++) {
      int thisSsid = scanOrder[n];
      String thisSsidName = WiFi.SSID(thisSsid);

      /// remove duplicates (repeaters and mesh networks)
      bool found = false;
      for (int i=0; i<foundSsidsCount; i++) {
        if (thisSsidName == foundSsids[i]) {
          found = true;
          break;
        }
      }
      if (found) continue;

      int position = -1;
      if (foundSsidsCount < maxFoundSsids) {
        position = foundSsidsCount;
        foundSsidsCount++;
      } else {
        // the list is full.  Networks from config_network.h are always kept, and otherwise the strongest are kept,
        // so replace the weakest network that isn't in config_network.h if this one is in it, or is stronger
        int weakest = -1;
        for (int i=0; i<foundSsidsCount; i++) {
          if ( (!isConfiguredSsid(foundSsids[i]))
            && ((weakest < 0) || (foundSsidRssis[i] < foundSsidRssis[weakest])) ) {
            weakest = i;
          }
        }
        if ( (weakest >= 0) 
          && ( (isConfiguredSsid(thisSsidName)) || (WiFi.RSSI(thisSsid) > foundSsidRssis[weakest]) ) ) {
          position = weakest;
        }
      }
      if (position >= 0) {
        foundSsids[position] = thisSsidName;
        foundSsidRssis[position] = WiFi.RSSI(thisSsid);
        foundSsidsOpen[position] = (WiFi.encryptionType(thisSsid) == 7) ? true : false;
      }
    }
    delete[] scanOrder;
    debug_print("browseSsids(): "); debug_print(numSsids); debug_print(" scan results, ");
    debug_print(foundSsidsCount); debug_println(" networks kept");
    for (int i=0; i<foundSsidsCount; i++) {
      debug_println(foundSsids[i]);      
    }

    showListOfFoundSSids();

    keypadUseType = KEYPAD_USE_SELECT_SSID_FROM_FOUND;
    ssidConnectionState = CONNECTION_STATE_SELECTION_REQUIRED;

    // AUTO_CONNECT_TO_ANY_DEFINED_SERVER: connect to the first network in config_network.h that was found
    // AUTO_CONNECT_TO_FIRST_DEFINED_SERVER: connect only to the first network in config_network.h
    // ANY does everything FIRST does, so it takes precedence if both are set
    if ( (AUTO_CONNECT_TO_ANY_DEFINED_SERVER) && (AUTO_CONNECT_TO_FIRST_DEFINED_SERVER) ) {
      debug_println("browseSsids(): AUTO_CONNECT_TO_ANY_DEFINED_SERVER is set, so AUTO_CONNECT_TO_FIRST_DEFINED_SERVER is ignored");
    }
    int ssidsToTry = (AUTO_CONNECT_TO_ANY_DEFINED_SERVER) ? maxSsids : ((AUTO_CONNECT_TO_FIRST_DEFINED_SERVER) ? 1 : 0);
    bool autoConnecting = false;
    for (int c=0; (c<ssidsToTry) && (!autoConnecting); c++) {
      for (int i=0; i<foundSsidsCount; i++) { 
        if (foundSsids[i] == ssids[c]) {
          debug_print("browseSsids(): auto connecting to: "); debug_println(foundSsids[i]);
          ssidConnectionState = CONNECTION_STATE_SELECTED;
          selectedSsid = foundSsids[i];
          getSsidPasswordAndWitIpForFound();
          autoConnecting = true;
          break;
        }
      }
    }
  }
}

void selectSsidFromFound(int selection) {
  debug_print("selectSsid() "); debug_println(selection);

  if ((selection<0) || (selection >= foundSsidsCount)) {  // nothing shown at that position
    debug_println("selectSsidFromFound(): no network at that position. Ignored");
    return;
  }
  ssidConnectionState = CONNECTION_STATE_SELECTED;
  selectedSsid = foundSsids[selection];
  getSsidPasswordAndWitIpForFound();
  if (selectedSsidPassword=="") {
    ssidConnectionState = CONNECTION_STATE_PASSWORD_ENTRY;
  }
}

// position of this network in config_network.h, or -1 if it isn't listed there
int configuredSsidIndex(String ssid) {
  for (int i = 0; i < maxSsids; i++) {
    if (ssid == ssids[i]) return i;
  }
  return -1;
}

// is this network listed in config_network.h?
bool isConfiguredSsid(String ssid) {
  return (configuredSsidIndex(ssid) >= 0);
}

void getSsidPasswordAndWitIpForFound() {
  bool found = false;

  selectedSsidPassword = "";
  turnoutPrefix = "";
  routePrefix = "";

  for (int i = 0; i < maxSsids; ++i) {
    if (selectedSsid == ssids[i]) {
      selectedSsidPassword = passwords[i];
      turnoutPrefix = turnoutPrefixes[i];
      routePrefix = routePrefixes[i];
      found = true;
      debug_println("getSsidPasswordAndWitIpForFound() Using configured password");
      break;
    }
  }

  if (!found) {
    if ( (selectedSsid.substring(0,6) == "DCCEX_") && (selectedSsid.length()==12) ) {
      if (!haveTriedGuessedDccexPassword) {
      haveTriedGuessedDccexPassword = true;
      selectedSsidPassword = "PASS_" + selectedSsid.substring(6);
      debug_println("getSsidPasswordAndWitIpForFound() Using guessed DCC-EX password");
      } else {
        selectedSsidPassword = "";
      debug_println("getSsidPasswordAndWitIpForFound() already tried guessed DCC-EX password. not trying again");
      }
      witServerIpAndPortEntered = "19216800400102560";
      turnoutPrefix = DCC_EX_TURNOUT_PREFIX;
      routePrefix = DCC_EX_ROUTE_PREFIX;
    } 
  }

  if (!found) { // see if we have it in non-volitile storage from a previous connection
    debug_println("getSsidPasswordAndWitIpForFound() No configured password. See if we have it in non-volitile storage");
    if (retrieveSsidAndPasswordPreference()) {
      // preload the password so that if they select this ssid, we can try to connect immediately without having to ask them to enter the password
      ssidPasswordEntered = retrievedPassword;
    }
  }
}

void enterSsidPassword() {
  keypadUseType = KEYPAD_USE_ENTER_SSID_PASSWORD;
  encoderUseType = ENCODER_USE_SSID_PASSWORD;
  if (ssidPasswordChanged) { // don't refresh the screen if nothing nothing has changed
    debug_println("enterSsidPassword()");
    writeEnterPassword();
    ssidPasswordChanged = false;
  }
}

// show the list of discovered SSIDs
void showListOfFoundSSids() {
  lastOledScreen = last_oled_screen_ssids_found_list;
  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_SSID_FROM_FOUND;

  clearOledArray();
  setMenuTextForOled(menu_select_ssids_from_found);

  if (foundSsidsCount < (page+1) * SCREEN_MAX_LINES_IN_MENU)
    oledText[SCREEN_MAX_LINES_IN_MENU-1] = MSG_SSIDS_FOUND;

  for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && ((page*SCREEN_MAX_LINES_IN_MENU)+i)<foundSsidsCount; i++) {  // only networks found in this scan
    if (foundSsids[(page * SCREEN_MAX_LINES_IN_MENU) + i].length()>0) {
      oledText[i] = String(i) + ": " 
      + foundSsids[(page * SCREEN_MAX_LINES_IN_MENU)+i] 
      + "   (" + foundSsidRssis[(page * SCREEN_MAX_LINES_IN_MENU) + i] + ")" ;
    }
  }
  writeFoundSsids();
}

// show the list from the specified values in config_network.h
void showListOfSsids() {
  debug_println("showListOfSsids()");
  startWaitForSelection = millis();

  clearOledArray(); 
  setAppNameInOledText(); 

  if (maxSsids == 0) {
    writeBattery();
    writeNoFoundSsids();
    debug_println(MSG_NO_SSIDS_FOUND);
  
  } else {
    debug_print(maxSsids);  debug_println(MSG_SSIDS_LISTED);
    clearOledArray(); 
    oledText[SCREEN_MAX_LINES_IN_MENU] = MSG_SSIDS_LISTED;

    for (int i = 0; i < maxSsids; ++i) {
      debug_print(i+1); debug_print(": "); debug_println(ssids[i]);
      if (i<=10) {  // only have room for 10
        oledText[i] = String(i) + ": ";
        if (ssids[i].length()<9) {
          oledText[i] = oledText[i] + ssids[i];
        } else {
          oledText[i] = oledText[i] + ssids[i].substring(0,9) + "..";
        }
      }
    }

    if (maxSsids > 0) {
      setMenuTextForOled(menu_select_ssids);
    }
    writeListedSsids();

    if (maxSsids == 1) {
      selectedSsid = ssids[0];
      selectedSsidPassword = passwords[0];
      ssidConnectionState = CONNECTION_STATE_SELECTED;

      turnoutPrefix = turnoutPrefixes[0];
      routePrefix = routePrefixes[0];
      
    } else {
      ssidConnectionState = CONNECTION_STATE_SELECTION_REQUIRED;
      keypadUseType = KEYPAD_USE_SELECT_SSID;
    }
  }
}

void selectSsid(int selection) {
  debug_print("selectSsid() "); debug_println(selection);

  if ((selection>=0) && (selection < maxSsids)) {
    ssidConnectionState = CONNECTION_STATE_SELECTED;
    selectedSsid = ssids[selection];
    selectedSsidPassword = passwords[selection];
    
    turnoutPrefix = turnoutPrefixes[selection];
    routePrefix = routePrefixes[selection];
  }
}

void connectSsid() {
  debug_println("Connecting to ssid...");
  clearOledArray(); 
  setAppNameInOledText();
  writeBattery();

  double startTime = millis();
  double nowTime = startTime;

  const char *cSsid = selectedSsid.c_str();
  const char *cPassword = selectedSsidPassword.c_str();

  if (selectedSsid.length()>0) {
    debug_print("Trying Network "); debug_println(cSsid);
    clearOledArray(); 
    setAppNameInOledText(); 
    for (int i = 0; i < 3; ++i) {  // Try three times
      writeBattery();
      writeConnectingToSsid();

      nowTime = startTime;
      debug_print("hostname ");debug_println(WiFi.getHostname());
      WiFi.begin(cSsid, cPassword); 

      dotCount = 0;
      int tempTimer = millis();
      debug_print("Trying Network ... Checking status "); debug_print(cSsid); debug_print(" :"); debug_print(cPassword); debug_println(":");
      while ( (WiFi.status() != WL_CONNECTED) 
            && ((nowTime-startTime) <= SSID_CONNECTION_TIMEOUT) ) { // wait for X seconds to see if the connection worked
        if (millis() > tempTimer + 250) {
          writeBattery();
          writeConnectingToSsid();
          checkMenuScrollingRefreshCounters();
          dotCount++;
          tempTimer = millis();
        }
        nowTime = millis();
      }

      if (WiFi.status() == WL_CONNECTED) {
        // if (!commandsNeedLeadingCrLf) { debug_println("Leading CRLF will not be sent for commands"); }
        if (!SEND_LEADING_CR_LF_FOR_COMMANDS) { debug_println("Leading CRLF will not be sent for commands"); }
        break; 
      } else { // if not loop back and try again
        debug_println("");
      }
    }

    debug_println("");
    if (WiFi.status() == WL_CONNECTED) {
      debug_print("Connected. IP address: "); debug_println(WiFi.localIP());
      writeBattery();
      writeConnectedToSsid();
      // ssidConnected = true;
      ssidConnectionState = CONNECTION_STATE_CONNECTED;
      keypadUseType = KEYPAD_USE_SELECT_WITHROTTLE_SERVER;

      // setup the bonjour listener
      if (!MDNS.begin("WiTcontroller")) {
        debug_println("Error setting up MDNS responder!");
        writeBattery();
        writeBonjourSetupFailed();
        delay(2000);
        ssidConnectionState = CONNECTION_STATE_DISCONNECTED;
      } else {
        debug_println("MDNS responder started");
      }

    } else {
      debug_println(MSG_CONNECTION_FAILED);
      writeBattery();
      writeConnectionToSsidFailed();
      delay(2000);
      
      WiFi.disconnect();      
      ssidConnectionState = CONNECTION_STATE_DISCONNECTED;
      ssidSelectionSource = SSID_CONNECTION_SOURCE_LIST;
    }
  }
}

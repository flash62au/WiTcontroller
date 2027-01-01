#include <Arduino.h>
#include <ESPmDNS.h>  
#include <WiFi.h>
#include <WiThrottleProtocol.h>
#include <Keypad.h>
// #include <U8g2lib.h>

#include "my_delegate.h"
#include "wit_service_loop.h"
#include "../../WiTcontroller.h"
#include "../../config_buttons.h"
#include "../../config_network.h"
#include "../../static.h"

extern WiFiClient client;
extern WiThrottleProtocol wiThrottleProtocol;
extern int lastOledScreen;

// *********************************************************************************
// WiThrottle 
// *********************************************************************************

void witServiceLoop() {
  if (witConnectionState == CONNECTION_STATE_DISCONNECTED) {
    browseWitService(); 
  }

  if (witConnectionState == CONNECTION_STATE_ENTRY_REQUIRED) {
    enterWitServer();
  }

  if ( (witConnectionState == CONNECTION_STATE_SELECTED) 
  || (witConnectionState == CONNECTION_STATE_ENTERED) ) {
    connectWitServer();
  }
}

void browseWitService() {
  static mdns_search_once_t *search = nullptr;
  static mdns_result_t *results = nullptr;
  static unsigned long searchStartTime = 0;
  static unsigned long dotTime = 0;
  static bool searchInitialized = false;

  const char * service = "withrottle";
  const char * proto= "tcp";

  if (!searchInitialized) {
    debug_println("browseWitService()");
    keypadUseType = KEYPAD_USE_SELECT_WITHROTTLE_SERVER;

    debug_printf("Browsing for service _%s._%s.local. on %s ... ", service, proto, selectedSsid.c_str());
    clearOledArray();
    resetMenuScrollingRefreshCounters();
    writeBrowsingForWitServices();
    startWaitForSelection = millis();

    noOfWitServices = 0;
    searchStartTime = millis();
    if ( (selectedSsid.indexOf("DCCEX")>=0) || (selectedSsid.indexOf("DCC-EX")>=0) ) {
      debug_println(MSG_BYPASS_WIT_SERVER_SEARCH);
      writeBattery();
      writeBypassWitServiceBrowsing();
      delay(500);
      searchInitialized = true;
    } else {
      dotCount = 0;
      dotTime = searchStartTime;
      search = mdns_query_async_new(NULL, "_withrottle", "_tcp", MDNS_TYPE_PTR, 3000, 20, NULL);
      if (!search) {
        debug_println("Failed to start asynchronous mDNS service query");
        searchInitialized = true;
      } else {
        searchInitialized = true;
        return;
      }
    }
  }

  if (search) {
    if (millis() - dotTime >= SCROLLING_MENU_REFRESH_PERIOD) {
      dotTime = millis();
      dotCount++;
      debug_print(".");
      writeBrowsingForWitServices();
      checkMenuScrollingRefreshCounters();
    }

    if (!mdns_query_async_get_results(search, 0, &results)) {
      return;
    }

    esp_err_t deleteError = mdns_query_async_delete(search);
    if (deleteError != ESP_OK) {
      debug_printf("Failed to delete asynchronous mDNS query: %d\n", deleteError);
    }
    search = NULL;

    for (mdns_result_t *result = results; result; result = result->next) {
      noOfWitServices++;
    }

    if (noOfWitServices == 0 && millis() - searchStartTime <= MDNS_WAIT_TIME) {
      if (results) {
        mdns_query_results_free(results);
        results = NULL;
      }
      search = mdns_query_async_new(NULL, "_withrottle", "_tcp", MDNS_TYPE_PTR, 3000, 20, NULL);
      if (!search) {
        debug_println("Failed to restart asynchronous mDNS service query");
      } else {
        return;
      }
    }

    debug_println("");
  }

  foundWitServersCount = (noOfWitServices < maxFoundWitServers) ? noOfWitServices : maxFoundWitServers;  // only room for this many
  if (noOfWitServices > 0) {
    mdns_result_t *result = results;
    for (int i = 0; result && i < foundWitServersCount; ++i, result = result->next) {
      foundWitServersNames[i] = result->hostname ? result->hostname : "";

      mdns_ip_addr_t *address = result->addr;
      while (address && address->addr.type != MDNS_IP_PROTOCOL_V4) {
        address = address->next;
      }
      foundWitServersIPs[i] = address ? IPAddress(address->addr.u_addr.ip4.addr) : IPAddress();
      foundWitServersPorts[i] = result->port;

      const char *jmriVersion = NULL;
      const char *nodeName = NULL;
      for (size_t txtIndex = 0; txtIndex < result->txt_count; ++txtIndex) {
        if (strcmp(result->txt[txtIndex].key, "jmri") == 0) {
          jmriVersion = result->txt[txtIndex].value;
        } else if (strcmp(result->txt[txtIndex].key, "node") == 0) {
          nodeName = result->txt[txtIndex].value;
        }
      }
      if (jmriVersion) {
        String node = nodeName ? nodeName : "";
        node.toLowerCase();
        if (foundWitServersNames[i].equals(node)) {
          foundWitServersNames[i] = "JMRI  (v" + String(jmriVersion) + ")";
        }
      }
    }
  }
  if (results) {
    mdns_query_results_free(results);
    results = NULL;
  }
  searchInitialized = false;

  // if ( (selectedSsid.substring(0,6) == "DCCEX_") && (selectedSsid.length()==12) ) {
  if ( (selectedSsid.indexOf("DCCEX")>=0) || (selectedSsid.indexOf("DCC-EX")>=0) ) {
    foundWitServersIPs[foundWitServersCount].fromString("192.168.4.1");
    foundWitServersPorts[foundWitServersCount] = 2560;
    foundWitServersNames[foundWitServersCount] = MSG_GUESSED_EX_CS_WIT_SERVER;
    foundWitServersCount++;
  }

  if (foundWitServersCount == 0) {
    writeNoWitServicesFound();
    debug_println(oledText[SCREEN_LINE_STATUS]);
    delay(1000);
    buildWitEntry();
    witConnectionState = CONNECTION_STATE_ENTRY_REQUIRED;
  
  } else { // found some

    showListOfWitServicesFound();
  }
}

void showListOfWitServicesFound() {
  debug_println("showListOfWitServicesFound(): " + String(noOfWitServices) + " :" 
  + MSG_SERVICES_FOUND + " Max Menu Lines:  " + String(SCREEN_MAX_LINES_IN_MENU));
  
  lastOledScreen = last_oled_screen_wit_servers;
  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_WITHROTTLE_SERVER;
  clearOledArray(); 

  if (foundWitServersCount < (page+1) * SCREEN_MAX_LINES_IN_MENU)
      oledText[SCREEN_MAX_LINES_IN_MENU-1] = MSG_SERVICES_FOUND;

  for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && ((page*SCREEN_MAX_LINES_IN_MENU)+i) < foundWitServersCount; ++i) {
    // Print details for each service found
    debug_println("  " + String(i) + ": '" + String(foundWitServersNames[i]) 
    + "' (" + String(foundWitServersIPs[i]) + ":" + String(foundWitServersPorts[i]) + ")");
    
    if (foundWitServersIPs[(page * SCREEN_MAX_LINES_IN_MENU) + i].toString().length()>0) {
      int index = (page * SCREEN_MAX_LINES_IN_MENU)+i;
      String truncatedIp = ".." + foundWitServersIPs[index].toString().substring(foundWitServersIPs[index].toString().lastIndexOf("."));
      oledText[i] = String(i) + ": " + truncatedIp + ":" + String(foundWitServersPorts[index]) + " " + foundWitServersNames[index];
    }
  }

  if (foundWitServersCount > 0) {
    setMenuTextForOled(menu_select_wit_service);
  }
  writeWitServicesFound();

  // if ( (foundWitServersCount == 1) && (autoConnectToFirstWiThrottleServer) ) {
  if ( (foundWitServersCount == 1) && (AUTO_CONNECT_TO_FIRST_WITHROTTLE_SERVER) ) {
    debug_println("WiT Selection - only 1");
    selectedWitServerIP = foundWitServersIPs[0];
    selectedWitServerPort = foundWitServersPorts[0];
    selectedWitServerName = foundWitServersNames[0];
    witConnectionState = CONNECTION_STATE_SELECTED;
  } else {
    debug_println("WiT Selection required");
    witConnectionState = CONNECTION_STATE_SELECTION_REQUIRED;
  }
}

void selectWitServer(int selection) {
  debug_print("selectWitServer() "); debug_println(selection);

  if ((selection>=0) && (selection < foundWitServersCount)) {
    witConnectionState = CONNECTION_STATE_SELECTED;
    selectedWitServerIP = foundWitServersIPs[selection];
    selectedWitServerPort = foundWitServersPorts[selection];
    selectedWitServerName = foundWitServersNames[selection];
    keypadUseType = KEYPAD_USE_OPERATION;
  }
}

void connectWitServer() {
  // Pass the delegate instance to wiThrottleProtocol
  wiThrottleProtocol.setDelegate(getMyDelegate());
  #if WITHROTTLE_PROTOCOL_DEBUG == 0
    wiThrottleProtocol.setLogStream(&Serial);
    wiThrottleProtocol.setLogLevel(DEBUG_LEVEL);
  #endif

  debug_println("Connecting to the server...");
  clearOledArray(); 
  setAppNameInOledText(true);
  writeConnectingToWitService();
  
  startWaitForSelection = millis();

  if (!client.connect(selectedWitServerIP, selectedWitServerPort)) {
    debug_println(MSG_CONNECTION_FAILED);
    writeConnectionToWitServiceFailed();
    delay(5000);
    
    witConnectionState = CONNECTION_STATE_DISCONNECTED;
    ssidConnectionState = CONNECTION_STATE_DISCONNECTED;
    ssidSelectionSource = SSID_CONNECTION_SOURCE_LIST;
    witServerIpAndPortChanged = true;

  } else {
    debug_print("Connected to server: ");   debug_println(selectedWitServerIP); debug_println(selectedWitServerPort);

    // Pass the communication to WiThrottle. + Set the mimimum period between sent commands
    // wiThrottleProtocol.connect(&client, outboundCmdsMininumDelay);
    wiThrottleProtocol.connect(&client, OUTBOUND_COMMANDS_MINIMUM_DELAY);
    debug_println("WiThrottle connected");

    wiThrottleProtocol.setDeviceName(deviceName);  
    wiThrottleProtocol.setDeviceID(String(deviceId));  
    // wiThrottleProtocol.setCommandsNeedLeadingCrLf(commandsNeedLeadingCrLf);
    wiThrottleProtocol.setCommandsNeedLeadingCrLf(SEND_LEADING_CR_LF_FOR_COMMANDS);
    if (HEARTBEAT_ENABLED) {
      wiThrottleProtocol.requireHeartbeat(true);
    }

    witConnectionState = CONNECTION_STATE_CONNECTED;
    setLastServerResponseTime(true);

    if (!hashShowsFunctionsInsteadOfKeyDefs) {
      setMenuTextForOled(menu_menu);
    } else {
      setMenuTextForOled(menu_menu_hash_is_functions);
    }

    writeConnectedToWitService();
    // u8g2.sendBuffer();

    keypadUseType = KEYPAD_USE_OPERATION;

    doStartupCommands();
  }
}

void enterWitServer() {
  keypadUseType = KEYPAD_USE_ENTER_WITHROTTLE_SERVER;
  if (witServerIpAndPortChanged) { // don't refresh the screen if nothing nothing has changed
    debug_println("enterWitServer()");
    clearOledArray(); 
    setAppNameInOledText(true);
    setMenuTextForOled(menu_select_wit_entry);
    writeEnterWitServer();
    witServerIpAndPortChanged = false;
  }
}

void disconnectWitServer() {
  debug_println("disconnectWitServer()");
  for (int i=0; i<maxThrottles; i++) {
    releaseAllLocos(i);
  }
  wiThrottleProtocol.disconnect();
  debug_println("Disconnected from wiThrottle server\n");
  clearOledArray();
  writeDisconnectWitServer();
  witConnectionState = CONNECTION_STATE_DISCONNECTED;
  witServerIpAndPortChanged = true;
}

void witEntryAddChar(char key) {
  if (witServerIpAndPortEntered.length() < 17) {
    witServerIpAndPortEntered = witServerIpAndPortEntered + key;
    debug_print("wit entered: ");
    debug_println(witServerIpAndPortEntered);
    buildWitEntry();
    witServerIpAndPortChanged = true;
  }
}

void witEntryDeleteChar(char key) {
  if (witServerIpAndPortEntered.length() > 0) {
    witServerIpAndPortEntered = witServerIpAndPortEntered.substring(0, witServerIpAndPortEntered.length()-1);
    debug_print("wit deleted: ");
    debug_println(witServerIpAndPortEntered);
    buildWitEntry();
    witServerIpAndPortChanged = true;
  }
}

void ssidPasswordAddChar(char key) {
  ssidPasswordEntered = ssidPasswordEntered + key;
  debug_print("password entered: ");
  debug_println(ssidPasswordEntered);
  ssidPasswordChanged = true;
  ssidPasswordCurrentChar = ssidPasswordBlankChar;
}

void ssidPasswordDeleteChar(char key) {
  if (ssidPasswordEntered.length() > 0) {
    ssidPasswordEntered = ssidPasswordEntered.substring(0, ssidPasswordEntered.length()-1);
    debug_print("password char deleted: ");
    debug_println(ssidPasswordEntered);
    ssidPasswordChanged = true;
    ssidPasswordCurrentChar = ssidPasswordBlankChar;
  }
}

void buildWitEntry() {
  debug_println("buildWitEntry()");
  witServerIpAndPortConstructed = "";
  for (int i=0; i < witServerIpAndPortEntered.length(); i++) {
    if ( (i==3) || (i==6) || (i==9) ) {
      witServerIpAndPortConstructed = witServerIpAndPortConstructed + ".";
    } else if (i==12) {
      witServerIpAndPortConstructed = witServerIpAndPortConstructed + ":";
    }
    witServerIpAndPortConstructed = witServerIpAndPortConstructed + witServerIpAndPortEntered.substring(i,i+1);
  }
  debug_print("wit Constructed: ");
  debug_println(witServerIpAndPortConstructed);
  if (witServerIpAndPortEntered.length() < 17) {
    witServerIpAndPortConstructed = witServerIpAndPortConstructed + witServerIpAndPortEntryMask.substring(witServerIpAndPortConstructed.length());
  }
  debug_print("wit Constructed: ");
  debug_println(witServerIpAndPortConstructed);

  if (witServerIpAndPortEntered.length() == 17) {
     selectedWitServerIP.fromString( witServerIpAndPortConstructed.substring(0,15));
     selectedWitServerPort = witServerIpAndPortConstructed.substring(16).toInt();
  }
}

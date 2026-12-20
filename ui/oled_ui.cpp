#include <Arduino.h>
#include <WiThrottleProtocol.h>
#include <WiFi.h>
#include <Keypad.h>
#include <U8g2lib.h>

#include "oled_ui.h"
#include "../WiTcontroller.h"
#include "../config_buttons.h"
#include "../static.h"

extern U8G2 u8g2;

extern bool lastOledBoolParameter;
extern WiThrottleProtocol wiThrottleProtocol;
extern bool oledDirectCommandsAreBeingDisplayed;
extern bool functionHasBeenSelected;
extern int functionPage;
extern int lastOledScreen;
extern String lastOledStringParameter;
extern TurnoutAction lastOledTurnoutParameter;
extern int maxThrottles;
extern char currentThrottleIndexChar;
extern int dotCount;
extern int rosterSortedIndex[];
extern int scrollingMenuRefreshCounterMax[];
extern int scrollingMenuRefreshCounter[];
extern int scrollingMenuOptionsRefreshCounter;
extern int scrollingMenuOptionsRefreshCounterMax;

extern bool hashShowsFunctionsInsteadOfKeyDefs;

extern bool guestModeActive;

extern bool useBatteryTest;
extern ShowBattery showBatteryTest;
extern double lastBatteryCheckTime;
extern int lastBatteryTestValue;

// extern bool oledTextInvert[];

void writeOledBrowsingForSsids() {
  lastOledScreen = last_oled_screen_ssids_browsing;
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_SUB_STATUS] = MSG_BROWSING_FOR_SSIDS;
  oledText[SCREEN_LINE_PROGRESS_DOTS] = getDots(dotCount);
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledNoFoundSsids() {
  lastOledScreen = last_oled_screen_ssids_not_found;
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS_FAIL] = MSG_NO_SSIDS_FOUND;
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledFoundSSids(String soFar) {
  lastOledScreen = last_oled_screen_ssids_found_list;
  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_SSID_FROM_FOUND;
  if (soFar == "") { // nothing entered yet
    clearOledArray();
    for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && ((page*SCREEN_MAX_LINES_IN_MENU)+i)<foundSsidsCount; i++) {  // only networks found in this scan
      if (foundSsids[(page * SCREEN_MAX_LINES_IN_MENU) + i].length()>0) {
        oledText[i] = String(i) + ": " 
        + foundSsids[(page * SCREEN_MAX_LINES_IN_MENU)+i] 
        + "   (" + foundSsidRssis[(page * SCREEN_MAX_LINES_IN_MENU) + i] + ")" ;
      }
    }
    oledTextMenuOptions = "(" + String(page+1) +  ") " + menu_text[menu_select_ssids_from_found];
  }

  setMenuTextForOled(menu_select_ssids_from_found);
  writeOledArray(1, false, true, false, true, true);
}

void writeOledListedSsids() {
  lastOledScreen = last_oled_screen_ssids_listed;
  menuIsShowing = true;
  menuIsScrollingPossible = true;
  writeOledArray(1, false, true, false, true, true);
}

void writeOledConnectingToSsid() {
  lastOledScreen = last_oled_screen_ssids_connecting;
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS] = selectedSsid; 
  oledText[SCREEN_LINE_SUB_STATUS] =  String(MSG_TRYING_TO_CONNECT) + " (" + String(dotCount) + ")";
  oledText[SCREEN_LINE_PROGRESS_DOTS] = getDots(dotCount);
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledConnectedToSsid() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS] = MSG_CONNECTED; 
  oledText[SCREEN_LINE_SUB_STATUS] = MSG_ADDRESS_LABEL + String(WiFi.localIP());
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledBonjourSetupFailed() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS_FAIL] = MSG_BOUNJOUR_SETUP_FAILED;
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledConnectionToSsidFailed() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS_FAIL] = MSG_CONNECTION_FAILED;
  writeOledArray(1, false, true, true, true, true, true);
}

// -------------------------------------- //

void writeOledBrowsingForWitServices() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  setAppnameForOled();
  oledText[SCREEN_LINE_STATUS] = selectedSsid;   
  oledText[SCREEN_LINE_SUB_STATUS] = MSG_BROWSING_FOR_SERVICE;
  oledText[SCREEN_LINE_PROGRESS_DOTS] = getDots(dotCount);
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledBypassWitServiceBrowsing() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS] = MSG_BYPASS_WIT_SERVER_SEARCH;
  writeOledArray(1, false, false, true, true, true, true);
}

void writeOledNoWitServicesFound() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS_FAIL] = MSG_NO_SERVICES_FOUND;
  writeOledArray(1, false, true, false, true, true, true);
}

void writeOledWitServicesFound() {
  lastOledScreen = last_oled_screen_wit_servers;
  menuIsShowing = true;
  menuIsScrollingPossible = true;
  writeOledArray(1, false, true, false, true, true);
}

void writeOledConnectingToWitService() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS] = "        " + selectedWitServerIP.toString() + " : " + String(selectedWitServerPort); 
  oledText[SCREEN_LINE_SUB_STATUS] = "        " + selectedWitServerName; 
  oledText[SCREEN_LINE_PROGRESS_DOTS] = MSG_CONNECTING;
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledConnectionToWitServiceFailed() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS_FAIL] = MSG_CONNECTION_FAILED; 
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledConnectedToWitService() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  oledText[SCREEN_LINE_STATUS] = "        " + selectedWitServerName; 
  oledText[SCREEN_LINE_SUB_STATUS] = MSG_CONNECTED; 
  oledText[SCREEN_LINE_PROGRESS_DOTS] = "";
  writeOledArray(1, false, true, true, true, true, true);
}

void writeOledEnterWitServer() {
  oledText[SCREEN_LINE_QUESTION] = MSG_NO_SERVICES_FOUND_ENTRY_REQUIRED;
  oledText[SCREEN_LINE_QUESTION_ENTRY] = witServerIpAndPortConstructed;
  writeOledArray(false, false, true, true);
}
void writeOledDisconnectWitServer() {
  oledText[SCREEN_LINE_STATUS] = MSG_DISCONNECTED;
  writeOledArray(false, false, true, true);
}

// -------------------------------------- //

void writeOledAppStart() {
  setAppnameForOled();
  oledText[SCREEN_LINE_STATUS] = MSG_START;
  writeOledArray(false, false, true, true);
}

void writeOledReconnect() {
  setAppnameForOled();
  oledText[SCREEN_LINE_STATUS] = MSG_DISCONNECTED;
  writeOledArray(false, false);
}

// -------------------------------------- //

void writeOledRoster(String soFar) {
  lastOledScreen = last_oled_screen_roster;
  lastOledStringParameter = soFar;

  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_ROSTER;
  if (soFar == "") { // nothing entered yet
    clearOledArray();
    for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && ((page*SCREEN_MAX_LINES_IN_MENU)+i<rosterSize); i++) {
      int index = rosterSortedIndex[(page*SCREEN_MAX_LINES_IN_MENU)+i];
      if (rosterAddress[index] != 0) {
        oledText[i] = String(i) + ": " + rosterName[index] + " (" + rosterAddress[index] + ")" ;
      }
    }
    oledTextMenuOptions = "(" + String(page+1) +  ") " + menu_text[menu_roster];
    writeOledArray(1, false, true, false, true, true);
  }
}

void writeOledTurnoutList(String soFar, TurnoutAction action) {
  lastOledScreen = last_oled_screen_turnout_list;
  lastOledStringParameter = soFar;
  lastOledTurnoutParameter = action;

  menuIsShowing = true;
  menuIsScrollingPossible = true;

  if (action == TurnoutThrow) {
    keypadUseType = KEYPAD_USE_SELECT_TURNOUTS_THROW;
  } else {
    keypadUseType = KEYPAD_USE_SELECT_TURNOUTS_CLOSE;
  }
  if (soFar == "") { // nothing entered yet
    clearOledArray();
    // int j = 0;
    
    if ( (!SHOW_LONGER_ROUTE_AND_TURNOUT_LABELS) 
    && (SCREEN_MAX_COLUMNS > 1) ) { // show 10 
      for (int i=0; i<SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU && i<turnoutListSize; i++) {
        if (turnoutListUserName[(page*SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU)+i].length()>0) {
          oledText[i] = String(turnoutListIndex[i]) + ": " + turnoutListUserName[(page*10)+i];
        }
      }
      oledTextMenuOptions = "(" + String(page+1) +  ") " + menu_text[menu_turnout_list];
      writeOledArray(2, false, true, false, true, true);

    } else { // show 5
      for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && i<turnoutListSize; i++) {
        if (turnoutListUserName[(page*SCREEN_MAX_LINES_IN_MENU)+i].length()>0) {
          oledText[i] = String(turnoutListIndex[i]) + ": " + turnoutListUserName[(page*5)+i];
        }
      }
      oledTextMenuOptions = "(" + String(page+1) +  ") " + menu_text[menu_turnout_list];
      writeOledArray(1, false, true, false, true, true);
    }
  }
}

void writeOledRouteList(String soFar) {
  lastOledScreen = last_oled_screen_route_list;
  lastOledStringParameter = soFar;

  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_ROUTES;
  if (soFar == "") { // nothing entered yet
    clearOledArray();

    if ( (!SHOW_LONGER_ROUTE_AND_TURNOUT_LABELS)
    && (SCREEN_MAX_COLUMNS > 1) ) { // show two columns 
      for (int i=0; i<SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU && i<routeListSize; i++) {
        if (routeListUserName[(page*SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU)+i].length()>0) {
          oledText[i] = String(routeListIndex[i]) + ": " + routeListUserName[(page*SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU)+i];
        }
      }
      oledTextMenuOptions =  "(" + String(page+1) +  ") " + menu_text[menu_route_list];
      writeOledArray(2, false, true, false, true, true);

    } else { // show only one column
      for (int i=0; i<SCREEN_MAX_LINES_IN_MENU && i<routeListSize; i++) {
        if (routeListUserName[(page*SCREEN_MAX_LINES_IN_MENU)+i].length()>0) {
          oledText[i] = String(routeListIndex[i]) + ": " + routeListUserName[(page*SCREEN_MAX_LINES_IN_MENU)+i];
        }
      }
      oledTextMenuOptions =  "(" + String(page+1) +  ") " + menu_text[menu_route_list];
      writeOledArray(1, false, true, false, true, true);
    }
  }
}

void writeOledFunctionList(String soFar) {
  lastOledScreen = last_oled_screen_function_list;
  lastOledStringParameter = soFar;

  menuIsShowing = true;
  menuIsScrollingPossible = true;
  keypadUseType = KEYPAD_USE_SELECT_FUNCTION;
  functionHasBeenSelected = false;
  
  if (soFar == "") { // nothing entered yet
    clearOledArray();
    if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) > 0 ) {
      int j = 0; int k = 0;

      if ( (!SHOW_LONGER_FUNCTION_LABELS) 
      && (SCREEN_MAX_COLUMNS > 1) ) { // show two columns of functions
        for (int i=0; i<SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU; i++) {
          k = (functionPage*SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU) + i;
          if (k < MAX_FUNCTIONS) {
            oledText[i] = String(i) + ": " 
            + ( ((k<SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU ) || (HIDE_FUNCTION_NUMBERS_WITH_LABELS))
              ? functionLabels[currentThrottleIndex][k] 
              : String(k) + "-" + functionLabels[currentThrottleIndex][k]) ;
            
            if (functionStates[currentThrottleIndex][k]) {
              oledTextInvert[j] = true;
            }
          }
        }
        oledTextMenuOptions = "(" + String(functionPage) +  ") " + menu_text[menu_function_list];
        writeOledArray(2, false, true, false, true, true);

      } else { // show one column of functions
        for (int i=0; i<SCREEN_MAX_LINES_IN_MENU; i++) {
          k = (functionPage*SCREEN_MAX_LINES_IN_MENU) + i;
          if (k < MAX_FUNCTIONS) {
            oledText[i] = String(i) + ": " 
            + ( ((k<SCREEN_MAX_LINES_IN_MENU ) || (HIDE_FUNCTION_NUMBERS_WITH_LABELS)) 
              ? "" 
              : String(k) + "-" ) 
            + functionLabels[currentThrottleIndex][k] ;
              
            if (functionStates[currentThrottleIndex][k]) {
              oledTextInvert[i] = true;
            }
          }
        }
        oledTextMenuOptions = "(" + String(functionPage) +  ") " + menu_text[menu_function_list];
        writeOledArray(1, false, true, false, true, true, false);
      }

    } else {
      oledText[SCREEN_LINE_TITLE] = MSG_NO_FUNCTIONS;
      oledText[SCREEN_LINE_STATUS] = MSG_THROTTLE_NUMBER + String(currentThrottleIndex+1);
      oledText[SCREEN_LINE_SUB_STATUS] = MSG_NO_LOCO_SELECTED;
      setMenuTextForOled(menu_cancel);
      writeOledArray(1, false, true, true, true, true, true);
    }
  }
}

void writeOledEnterPassword() {
  keypadUseType = KEYPAD_USE_ENTER_SSID_PASSWORD;
  encoderUseType = ENCODER_USE_SSID_PASSWORD;
  clearOledArray(); 
  String tempSsidPasswordEntered;
  tempSsidPasswordEntered = ssidPasswordEntered+ssidPasswordCurrentChar;
  if (tempSsidPasswordEntered.length()>12) {
    tempSsidPasswordEntered = "\253"+tempSsidPasswordEntered.substring(tempSsidPasswordEntered.length()-12);
  } else {
    tempSsidPasswordEntered = " "+tempSsidPasswordEntered;
  }
  oledText[SCREEN_LINE_QUESTION] = MSG_ENTER_PASSWORD;
  oledText[SCREEN_LINE_QUESTION_ENTRY] = tempSsidPasswordEntered;
  setMenuTextForOled(menu_enter_ssid_password);
  writeOledArray(false, true);
}

void writeOledMenu(String soFar, bool primeMenu) {
  debug_print("writeOledMenu() : "); debug_print(primeMenu); debug_print(" : "); debug_println(soFar);
  lastOledStringParameter = soFar;

  int offset = 0;
  lastOledScreen = last_oled_screen_menu;
  if (!primeMenu) {  //Extra Menu
    offset = 10; // offset for the index into the list of menus labels. >10 is the sub menu.
    lastOledScreen = last_oled_screen_extra_submenu;
  }

  menuIsShowing = true;
  bool drawTopLine = false;
  if ( (soFar == "")
  || ((!primeMenu) && (soFar.length()==1))) { // nothing entered yet
    clearOledArray();
    int j = 0;
    for (int i=1+offset; i<10+offset; i++) {
      j = i-offset;
      oledText[j-1] = String(i-offset) + ": " + menuText[i][0];
    }
    #if SCREEN_MAX_COLUMNS != 1
      oledText[SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU-1] = "0: " + menuText[0+offset][0];
    #else
      oledText[SCREEN_MAX_LINES_IN_MENU-1] = "0: " + menuText[0+offset][0];
    #endif
    setMenuTextForOled(menu_cancel);
    writeOledArray(false, false);

  } else {  // text entry
    int cmd = menuCommand.substring(0, 1).toInt();

    clearOledArray();

    oledText[SCREEN_LINE_ENTRY_QUESTION] = ">> " + menuText[cmd][0] +":"; 
    oledText[SCREEN_LINE_ENTRY] =  menuCommand.substring(1, menuCommand.length());
    oledTextMenuOptions = menuText[cmd+offset][1];

    switch (soFar.charAt(0)) {
      case MENU_ITEM_DROP_LOCO: {
            if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) > 0) {
              writeOledAllLocos(false);
              drawTopLine = true;
            }
          } // fall through
      case MENU_ITEM_FUNCTION:
      case MENU_ITEM_TOGGLE_DIRECTION: {
          if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) <= 0 ) {
            oledText[SCREEN_LINE_SUB_STATUS] = MSG_THROTTLE_NUMBER + String(currentThrottleIndex+1);
            oledText[SCREEN_LINE_STATUS_FAIL] = MSG_NO_LOCO_SELECTED;
            drawTopLine = true;
            setMenuTextForOled(menu_cancel);
          } 
          break;
        }
    }

    writeOledArray(false, false, true, drawTopLine);
  }
}

void writeOledAllLocos(bool hideLeadLoco) {
  lastOledScreen = last_oled_screen_all_locos;
  lastOledBoolParameter = hideLeadLoco;

  int startAt = (hideLeadLoco) ? 1 :0;  // for the loco heading menu, we don't want to show the loco 0 (lead) as an option.
  debug_println("writeOledAllLocos(): ");
  String loco;
  int j = 0; int i = 0;
  if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) > 0) {
    for (int index=0; ((index < wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar)) && (i < SCREEN_MAX_COUNT_IN_DOUBLE_COLUMN_MENU-2)); index++) {  //can only show first 8
      loco = wiThrottleProtocol.getLocomotiveAtPosition(currentThrottleIndexChar, index);
      if (i>=startAt) {
        oledText[i] = String(i) + ": " + loco;
        if (wiThrottleProtocol.getDirection(currentThrottleIndexChar, loco) == Reverse) {
          oledTextInvert[j+1] = true;
        }
      }
      i++;      
    } 
  }
}

void writeOledEditConsist() {
  lastOledScreen = last_oled_screen_edit_consist;
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  clearOledArray();
  debug_println("writeOledEditConsist(): ");
  keypadUseType = KEYPAD_USE_EDIT_CONSIST;
  writeOledAllLocos(true);
  oledText[SCREEN_LINE_ENTRY_QUESTION] = MENU_ITEM_TEXT_TITLE_EDIT_CONSIST;
  oledTextMenuOptions = MENU_ITEM_TEXT_MENU_EDIT_CONSIST;
  writeOledArray(false, false);
}

void writeOledHeartbeatCheck() {
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  clearOledArray();
  oledText[SCREEN_LINE_TITLE] = MENU_ITEM_TEXT_TITLE_HEARTBEAT;
  if (heartbeatCheckEnabled) {
    oledText[SCREEN_LINE_STATUS] = MSG_HEARTBEAT_CHECK_ENABLED; 
  } else {
    oledText[SCREEN_LINE_STATUS] = MSG_HEARTBEAT_CHECK_DISABLED; 
  }
  oledTextMenuOptions = MENU_ITEM_TEXT_MENU_HEARTBEAT;
  writeOledArray(false, false);
}

// -------------------------------------- //

void writeOledSpeed() {
  lastOledScreen = last_oled_screen_speed;

  // debug_println("writeOledSpeed() ");
  
  menuIsShowing = false;
  menuIsScrollingPossible = false;
  String sLocos = "";
  String sSpeed = "";
  String sDirection = "";
  String sSpaceBetweenLocos = " ";

  bool foundNextThrottle = false;
  String sNextThrottleNo = "";
  String sNextThrottleSpeedAndDirection = "";

  bool drawTopLine = false; // the standard top line
  bool forceScroll = false;

  clearOledArray();
  
  // bool drawTopLine = false;

  if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) > 0 ) {
  
    // generate the loco list for the top of the speed screen
    for (int i=0; i < wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar); i++) {
      sLocos = sLocos + sSpaceBetweenLocos + getDisplayLocoString(currentThrottleIndex, i);
      sSpaceBetweenLocos = CONSIST_SPACE_BETWEEN_LOCOS;
    }
    sSpeed = String(getDisplaySpeed(currentThrottleIndex));
    sDirection = (currentDirection[currentThrottleIndex]==Forward) ? DIRECTION_FORWARD_TEXT : DIRECTION_REVERSE_TEXT;

    //find the next Throttle that has any locos selected - if there is one
    if (maxThrottles > 1) {
      int nextThrottleIndex = currentThrottleIndex + 1;

      for (int i = nextThrottleIndex; i<maxThrottles; i++) {
        if (wiThrottleProtocol.getNumberOfLocomotives(getMultiThrottleChar(i)) > 0 ) {
          foundNextThrottle = true;
          nextThrottleIndex = i;
          break;
        }
      }
      if ( (!foundNextThrottle) && (currentThrottleIndex>0) ) {
        for (int i = 0; i<currentThrottleIndex; i++) {
          if (wiThrottleProtocol.getNumberOfLocomotives(getMultiThrottleChar(i)) > 0 ) {
            foundNextThrottle = true;
            nextThrottleIndex = i;
            break;
          }
        }
      }
      if (foundNextThrottle) {
        sNextThrottleNo =  String(nextThrottleIndex+1);
        int speed = getDisplaySpeed(nextThrottleIndex);
        sNextThrottleSpeedAndDirection = String(speed);
        if (currentDirection[nextThrottleIndex]==Forward) {
          sNextThrottleSpeedAndDirection = sNextThrottleSpeedAndDirection + DIRECTION_FORWARD_TEXT_SHORT;
        } else {
          sNextThrottleSpeedAndDirection = DIRECTION_REVERSE_TEXT_SHORT + sNextThrottleSpeedAndDirection;
        }
        sNextThrottleSpeedAndDirection = "     " + sNextThrottleSpeedAndDirection ;
        sNextThrottleSpeedAndDirection = sNextThrottleSpeedAndDirection.substring(sNextThrottleSpeedAndDirection.length()-5);
      }
    }
  } else {
    setAppnameForOled();
    oledText[SCREEN_LINE_SUB_STATUS] = MSG_THROTTLE_NUMBER + String(currentThrottleIndex+1);
    oledText[SCREEN_LINE_SUB_SUB_STATUS] = MSG_NO_LOCO_SELECTED;
    drawTopLine = true;
    forceScroll = true;
  }

  if (!hashShowsFunctionsInsteadOfKeyDefs) {
      setMenuTextForOled(menu_menu);
    } else {
    setMenuTextForOled(menu_menu_hash_is_functions);
  }

  writeOledArray(1, false, false, drawTopLine, true, true, forceScroll);

  u8g2.setDrawColor(1);
  int baseline = SCREEN_Y_LOCOS + 1;
  if (sLocos.length()>0) {
    if (!USE_LARGER_FONT_FOR_LOCOS) {
      u8g2.setFont(FONT_DEFAULT);
    } else {  // special case for USE_LARGER_FONT_FOR_LOCOS
      u8g2.setFont(FONT_LARGE_LOCOS);
    }
    u8g2.drawStr(SCREEN_X_LOCOS,SCREEN_Y_LOCOS, sLocos.c_str());
  }

  if (wiThrottleProtocol.getNumberOfLocomotives(currentThrottleIndexChar) > 0 ) {
    writeOledFunctions();

    // special case for USE_LARGER_FONT_FOR_LOCOS  Draw a lower line after writing the functions
    // if ( (USE_LARGER_FONT_FOR_LOCOS) && (sLocos.length()>0) ) {
    u8g2.setDrawColor(1);
    // u8g2.drawHLine(0,14,127);
    u8g2.drawHLine(0,baseline,SCREEN_WIDTH);
    // }

     // throttle number
    u8g2.setDrawColor(0);
    // u8g2.drawBox(0,0,12,16);
    u8g2.drawBox(SCREEN_X_THROTTLE_NO-2,SCREEN_Y_THROTTLE_NO-16,12,16);
    u8g2.setDrawColor(1);
    u8g2.setFont(FONT_THROTTLE_NUMBER); // medium
    // u8g2.drawStr(2,15, String(currentThrottleIndex+1).c_str());
    u8g2.drawStr(SCREEN_X_THROTTLE_NO,SCREEN_Y_THROTTLE_NO, String(currentThrottleIndex+1).c_str());
  }

  writeOledBattery();
  writeOledSpeedStepMultiplier();

  writeOledGuestMode();

  // track power
  u8g2.setDrawColor(1);
  if (trackPower == PowerOn) {
    u8g2.drawRBox(SCREEN_X_POWER-1,SCREEN_Y_POWER-8,9,9,2);
    u8g2.setDrawColor(0);
  }
  u8g2.setFont(FONT_GLYPHS);
  u8g2.drawGlyph(SCREEN_X_POWER, SCREEN_Y_POWER, glyph_track_power);
  u8g2.setDrawColor(1);

  // heartbeat
  if (!heartbeatCheckEnabled) {
    u8g2.setFont(FONT_GLYPHS);
    u8g2.drawGlyph(SCREEN_X_HEARTBEAT, SCREEN_Y_HEARTBEAT, glyph_heartbeat_off);
    u8g2.setDrawColor(2);
    u8g2.drawLine(SCREEN_X_HEARTBEAT, SCREEN_Y_HEARTBEAT-1, SCREEN_X_HEARTBEAT+7, SCREEN_Y_HEARTBEAT-7);
    u8g2.setDrawColor(1);
  }

  // direction
  u8g2.setFont(FONT_DIRECTION); // medium
  u8g2.drawUTF8(SCREEN_X_DIRECTION, SCREEN_Y_DIRECTION, sDirection.c_str());

  // speed
  const char *cSpeed = sSpeed.c_str();
  u8g2.setFont(FONT_SPEED); // big
  int width = u8g2.getStrWidth(cSpeed);
  u8g2.drawStr(SCREEN_X_SPEED - width, SCREEN_Y_SPEED, cSpeed);

  // speed and direction of next throttle
  if ( (maxThrottles > 1) && (foundNextThrottle) ) {
    u8g2.setFont(FONT_NEXT_THROTTLE);
    u8g2.drawStr(SCREEN_X_NEXT_THROTTLE, SCREEN_Y_NEXT_THROTTLE, sNextThrottleNo.c_str() );
    u8g2.drawStr(SCREEN_X_NEXT_THROTTLE_SPEED_AND_DIRECTION, SCREEN_Y_NEXT_THROTTLE_SPEED_AND_DIRECTION, sNextThrottleSpeedAndDirection.c_str() );
  }

  u8g2.sendBuffer();
}

void writeOledSpeedStepMultiplier() {
  if (speedStep != currentSpeedStep[currentThrottleIndex]) {
    u8g2.setDrawColor(1);
    u8g2.setFont(FONT_GLYPHS);
    u8g2.drawGlyph(SCREEN_X_SPEED_STEP_MULTIPLIER, SCREEN_Y_SPEED_STEP_MULTIPLIER, glyph_speed_step);
    u8g2.setFont(FONT_DEFAULT);
    u8g2.drawStr(SCREEN_X_SPEED_STEP_MULTIPLIER + 8, SCREEN_Y_SPEED_STEP_MULTIPLIER - 1, String(speedStepCurrentMultiplier).c_str());
  }
}

void writeOledGuestMode() {
  if (guestModeActive) {
    u8g2.setDrawColor(1);
    u8g2.setFont(FONT_GLYPHS);
    u8g2.drawGlyph(SCREEN_X_GUEST_MODE, SCREEN_Y_GUEST_MODE, glyph_guest_mode);  
  }
}

void writeOledBattery() {
  // debug_print("writeOledBattery(): time: "); debug_println(lastBatteryCheckTime);
  if ( (useBatteryTest) && (showBatteryTest!=NONE) && (lastBatteryCheckTime>0)) {
    if (BATTERY_SHOW_RANDOM_TEST_VALUE) {  // for testing only
      lastBatteryTestValue = random(0,100);
    }
    u8g2.setFont(FONT_GLYPHS);
    u8g2.setDrawColor(1);
    int x = SCREEN_X_BATTERY; int y = SCREEN_Y_BATTERY;

    if (showBatteryTest==ICON_AND_PERCENT) x = x - 18;

    u8g2.drawStr(x, y, String("Z").c_str());
    if (lastBatteryTestValue>10) u8g2.drawLine(x+1, y-6, x+1, y-3);
    if (lastBatteryTestValue>25) u8g2.drawLine(x+2, y-6, x+2, y-3);
    if (lastBatteryTestValue>50) u8g2.drawLine(x+3, y-6, x+3, y-3);
    if (lastBatteryTestValue>75) u8g2.drawLine(x+4, y-6, x+4, y-3);
    if (lastBatteryTestValue>90) u8g2.drawLine(x+5, y-6, x+5, y-3);
    
    if (showBatteryTest==ICON_AND_PERCENT) {
      x = x + 9; y = y - 1;
      u8g2.setFont(FONT_FUNCTION_INDICATORS);
      if(lastBatteryTestValue<5) {
        u8g2.drawStr(x,y, String("LOW").c_str());
      } else {
        u8g2.drawStr(x,y, String(String(lastBatteryTestValue)+"%").c_str());
      }
    }
  }
}

void writeOledFunctions() {
  lastOledScreen = last_oled_screen_speed;

  // debug_println("writeOledFunctions():");
   for (int i=0; i < MAX_FUNCTIONS; i++) {
     if (functionStates[currentThrottleIndex][i]) {
      int x = i*4+SCREEN_X_FUNCTIONS;
      int y = SCREEN_Y_FUNCTIONS;
      if ( (SCREEN_FUNCTION_ROWS == 2) && (i > MAX_FUNCTIONS/2-1) ) {
        x = (i-MAX_FUNCTIONS/2)*4+SCREEN_X_FUNCTIONS;
        y = SCREEN_Y_FUNCTIONS + 8;
      }
      u8g2.drawRBox(x, y+1, 5, 7, 2);
      u8g2.setDrawColor(0);
      u8g2.setFont(FONT_FUNCTION_INDICATORS);   
      u8g2.drawUTF8( x+1, y+7, String( (i<10) ? i : ((i<20) ? i-10 : ((i<30) ? i-20 : i-30))).c_str());
      u8g2.setDrawColor(1);
     }
   }
}

void writeOledArray(bool isThreeColumns, bool isPassword) {
  writeOledArray(isThreeColumns, isPassword, true, false);
}

void writeOledArray(bool isThreeColumns, bool isPassword, bool sendBuffer) {
  writeOledArray(isThreeColumns, isPassword, sendBuffer, false);
}

void writeOledArray(bool isThreeColumns, bool isPassword, bool sendBuffer, bool drawTopLine) {
  writeOledArray(isThreeColumns ? 3 : 2, isPassword, sendBuffer, drawTopLine);
}

void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine) {
  writeOledArray(numberOfColumns, isPassword, sendBuffer, drawTopLine, false, false);
}

void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine) {
  writeOledArray(numberOfColumns, isPassword, sendBuffer, drawTopLine, scrollItems, ScrollTopLine, false);
}

void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine, bool forceScroll) {
  // debug_println("Start writeOledArray()");
  u8g2.clearBuffer();					// clear the internal memory

  forceScrollThisPage = forceScroll;

  u8g2.setFont(FONT_DEFAULT); // small
  
  int _numberOfColumns = numberOfColumns;
  if (numberOfColumns > SCREEN_MAX_COLUMNS) _numberOfColumns = SCREEN_MAX_COLUMNS;

  // numberOfColumns assume 2 by default
  int x = SCREEN_X_OLED_ARRAY;
  int y = SCREEN_Y_OLED_ARRAY;
  int xInc = SCREEN_Y_OLED_ARRAY_2_COLUMN_INCREMENT; 
  int max = SCREEN_OLED_ARRAY_2_COLUMN_MAX_ROWS;
  int trimAt = SCREEN_OLED_ARRAY_2_COLUMN_TRIM_AT;
  int trimFrom = 0;
  if (_numberOfColumns == 3) {
    xInc = SCREEN_Y_OLED_ARRAY_3_COLUMN_INCREMENT;
    max = SCREEN_OLED_ARRAY_3_COLUMN_MAX_ROWS;
    trimAt = SCREEN_OLED_ARRAY_3_COLUMN_TRIM_AT;
  } else if (_numberOfColumns == 1) {
    xInc = SCREEN_Y_OLED_ARRAY_1_COLUMN_INCREMENT;
    max = SCREEN_OLED_ARRAY_1_COLUMN_MAX_ROWS;
    trimAt = SCREEN_OLED_ARRAY_1_COLUMN_TRIM_AT;
  }

  // write all the page content lines
  for (int i=0; i < max; i++) {
    // const char *cLine1 = oledText[i].c_str();

    #if SCREEN_OLED_ARRAY_ALWAYS_TRIM
      oledText[i].trim();
      if (oledText[i].indexOf("  ") != -1)
        oledText[i] = collapseSpaces(oledText[i]);
    #endif

    if (oledText[i].length() > 0) {
      scrollingMenuRefreshCounterMax[i] = oledText[i].length();
    }

    String line = "";
    trimFrom = 0;
    int trimTo = 0;
    if ( (scrollItems) || (forceScroll) ) {

      if ( ((ScrollTopLine) && (i==0)) 
      || ((scrollItems) && (i!=0)) 
      || (forceScroll) ) {

        if (oledText[i].length() > trimAt) {
          trimFrom = scrollingMenuRefreshCounter[i]<0 ? 0 : scrollingMenuRefreshCounter[i];
        }

        if (!forceScroll) {
          trimTo = trimFrom + 3 + trimAt;
          line = oledText[i].substring(0,3) +
                 oledText[i].substring(trimFrom+3,trimTo);
        } else {
          trimTo = trimFrom + trimAt;
          line = oledText[i].substring(trimFrom,trimTo);
        }
      } else {
        line = oledText[i];
      }
      if(line.length() < trimAt) {
        scrollingMenuRefreshCounter[i] = SCROLLING_MENU_SECOND_WAIT;
        // debug_println("writeOledArray(): counter2: " + String(scrollingMenuRefreshCounter[i]));
      }
    } else {
      line = oledText[i];
    }

    const char *cLine1 = line.c_str();

    if ((isPassword) && (i==SCREEN_LINE_QUESTION_ENTRY)) u8g2.setFont(FONT_PASSWORD); 

    if (oledTextInvert[i]) {
      u8g2.drawBox(x,y-8,xInc-2,10);
      u8g2.setDrawColor(0);
    }
    u8g2.drawUTF8(x,y, cLine1);
    u8g2.setDrawColor(1);

    if ((isPassword) && (i==SCREEN_LINE_QUESTION_ENTRY)) u8g2.setFont(FONT_DEFAULT);

    y = y + 10;
    if ( ((_numberOfColumns == 2) && (i == SCREEN_MAX_LINES_IN_MENU-1)) 
    || ((_numberOfColumns == 3) && (i == ((SCREEN_MAX_LINES_IN_MENU-1)*2)+1)) ) {
      x = x + xInc;
      y = 10;
    }
  }

  // write the menu options line
  #if SCREEN_OLED_ARRAY_ALWAYS_TRIM
    oledTextMenuOptions.trim();
    if (oledTextMenuOptions.indexOf("  ") != -1)
      oledTextMenuOptions = collapseSpaces(oledTextMenuOptions);
  #endif
  scrollingMenuOptionsRefreshCounterMax = oledTextMenuOptions.length();

  #if SCREEN_LINE_MENU_OPTIONS_SCROLL
    if (oledTextMenuOptions.length() > trimAt) {
      trimFrom = scrollingMenuOptionsRefreshCounter<0 ? 0 : scrollingMenuOptionsRefreshCounter;
    }
    int trimTo = trimFrom + trimAt;
    String line = oledTextMenuOptions.substring(trimFrom,trimTo);
    if(line.length() < trimAt) {
      scrollingMenuOptionsRefreshCounter = SCROLLING_MENU_SECOND_WAIT;
    }
  #else
    String line = oledTextMenuOptions;
  #endif
  const char *cLine1 = line.c_str();
  u8g2.setDrawColor(1);
  y = 10 * SCREEN_LINE_MENU_OPTIONS;
  u8g2.drawUTF8(0,y, cLine1);

  // standard top line if required
  if (drawTopLine) {
    u8g2.drawHLine(SCREEN_X_TOP_LINE,SCREEN_Y_TOP_LINE,SCREEN_WIDTH-1);
    writeOledBattery();
  }

  // bottom line
  u8g2.drawHLine(SCREEN_X_BOTTOM_LINE,SCREEN_Y_BOTTOM_LINE,SCREEN_WIDTH-1);

  // transfer internal memory to the display
  if (sendBuffer) u8g2.sendBuffer();					
}

void clearOledArray() {
  for (unsigned int i=0; i < OLED_TEXT_MAX_LINES; i++) {
    oledText[i] = "";
    oledTextInvert[i] = false;
  }
}

void writeOledDirectCommands() {
  lastOledScreen = last_oled_screen_direct_commands;

  oledDirectCommandsAreBeingDisplayed = true;
  clearOledArray();
  #if SCREEN_MAX_COLUMNS == 3
    oledText[0] = DIRECT_COMMAND_LIST;
    for (int i=0; i < 4; i++) {
      oledText[i+1] = directCommandText[i][0];
    }
    int j = 0;
    for (int i=6; i < 10; i++) {
      oledText[i+1] = directCommandText[j][1];
      j++;
    }
    j=0;
    for (int i=12; i < 16; i++) {
      oledText[i+1] = directCommandText[j][2];
      j++;
    }
  #else
    int j = 0;
    int k = 0;
    for (int i=0; i < 12; i++) {
      oledText[i] = directCommandText[j][k];
      j++;
      if ( (i==8) || (i==12) ) {
        j = 0;
        k++;
      }
    }
  #endif

  writeOledArray(true, false);
  menuCommandStarted = false;
}

void writeOledDeepSleepStart(int shutdownReason) {
  if (shutdownReason==SLEEP_REASON_INACTIVITY) {
    oledText[SCREEN_LINE_STATUS] = MSG_AUTO_SLEEP;
  } else if (shutdownReason==SLEEP_REASON_BATTERY) {
    oledText[SCREEN_LINE_STATUS] = MSG_BATTERY_SLEEP;
  }
  oledText[SCREEN_LINE_SUB_STATUS] = MSG_START_SLEEP;

  writeOledArray(false, false, true, true);
}
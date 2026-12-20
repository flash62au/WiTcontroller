#include <Arduino.h>
#include <WiThrottleProtocol.h>

void writeOledBrowsingForSsids();
void writeOledNoFoundSsids();
void writeOledFoundSSids(String soFar);
void writeOledListedSsids();
void writeOledConnectingToSsid();
void writeOledConnectedToSsid();
void writeOledBonjourSetupFailed();
void writeOledConnectionToSsidFailed();

void writeOledBrowsingForWitServices();
void writeOledBypassWitServiceBrowsing();
void writeOledNoWitServicesFound();
void writeOledWitServicesFound();
void writeOledConnectingToWitService();
void writeOledConnectionToWitServiceFailed();
void writeOledConnectedToWitService();
void writeOledEnterWitServer();
void writeOledDisconnectWitServer();

void writeOledAppStart();
void writeOledReconnect();

void writeOledRoster(String soFar);
void writeOledTurnoutList(String soFar, TurnoutAction action);
void writeOledRouteList(String soFar);
void writeOledFunctionList(String soFar);
void writeOledEnterPassword();
void writeOledMenu(String soFar, bool primeMenu);
void writeOledAllLocos(bool hideLeadLoco);
void writeOledEditConsist();
void writeOledHeartbeatCheck();

void writeOledSpeed();

void writeOledSpeedStepMultiplier();
void writeOledGuestMode();
void writeOledBattery();
void writeOledFunctions();

void writeOledArray(bool isThreeColumns, bool isPassword);
void writeOledArray(bool isThreeColumns, bool isPassword, bool sendBuffer);
void writeOledArray(bool isThreeColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine);
void writeOledArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine, bool forceScroll);

void clearOledArray();
void writeOledDirectCommands();

void writeOledDeepSleepStart(int shutdownReason);
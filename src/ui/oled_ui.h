#include <Arduino.h>
#include <WiThrottleProtocol.h>

void writeBrowsingForSsids();
void writeNoFoundSsids();
void writeFoundSsids();
void writeListedSsids();
void writeConnectingToSsid();
void writeConnectedToSsid();
void writeBonjourSetupFailed();
void writeConnectionToSsidFailed();

void writeBrowsingForWitServices();
void writeBypassWitServiceBrowsing();
void writeNoWitServicesFound();
void writeWitServicesFound();
void writeConnectingToWitService();
void writeConnectionToWitServiceFailed();
void writeConnectedToWitService();
void writeEnterWitServer();
void writeDisconnectWitServer();

void writeAppStart();
void writeReconnect();

void writeRoster();
void writeTurnoutList();
void writeRouteList();
void writeFunctionList();
void writeEnterPassword();
void writeMenu(String soFar, bool primeMenu);
void writeAllLocos(bool hideLeadLoco);
void writeEditConsist();
void writeHeartbeatCheck();

void writeSpeed();

void writeSpeedStepMultiplier();
void writeGuestMode();
void writeBattery();
void writeVersion();
void writeFunctions();

void writeArray(bool isThreeColumns, bool isPassword);
void writeArray(bool isThreeColumns, bool isPassword, bool sendBuffer);
void writeArray(bool isThreeColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine, bool forceScroll);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine, bool forceScroll, bool showVersion);

void writeDirectCommands();

void writeDeepSleepStart(int shutdownReason);
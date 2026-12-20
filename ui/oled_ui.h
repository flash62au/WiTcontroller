#include <Arduino.h>
#include <WiThrottleProtocol.h>

void writeBrowsingForSsids();
void writeNoFoundSsids();
void writeFoundSSids(String soFar);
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

void writeRoster(String soFar);
void writeTurnoutList(String soFar, TurnoutAction action);
void writeRouteList(String soFar);
void writeFunctionList(String soFar);
void writeEnterPassword();
void writeMenu(String soFar, bool primeMenu);
void writeAllLocos(bool hideLeadLoco);
void writeEditConsist();
void writeHeartbeatCheck();

void writeSpeed();

void writeSpeedStepMultiplier();
void writeGuestMode();
void writeBattery();
void writeFunctions();

void writeArray(bool isThreeColumns, bool isPassword);
void writeArray(bool isThreeColumns, bool isPassword, bool sendBuffer);
void writeArray(bool isThreeColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine);
void writeArray(int numberOfColumns, bool isPassword, bool sendBuffer, bool drawTopLine, bool scrollItems, bool ScrollTopLine, bool forceScroll);

void writeDirectCommands();

void writeDeepSleepStart(int shutdownReason);
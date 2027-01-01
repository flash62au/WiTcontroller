
// *********************************************************************************
// WiThrottle 
// *********************************************************************************

void witServiceLoop();
void browseWitService();
void showListOfWitServicesFound();
void selectWitServer(int);
void connectWitServer();
void enterWitServer();
void disconnectWitServer();
void witEntryAddChar(char);
void witEntryDeleteChar(char);
void ssidPasswordAddChar(char);
void ssidPasswordDeleteChar(char );
void buildWitEntry();

extern int deviceId;
extern int dotCount;
extern double startWaitForSelection;
extern bool hashShowsFunctionsInsteadOfKeyDefs;
extern int maxThrottles;

extern String witServerIpAndPortEntryMask;

extern void writeBattery();
extern void writeVersion();
extern void writeBrowsingForWitServices();
extern void writeBypassWitServiceBrowsing();
extern void writeWitServicesFound();
extern void writeNoWitServicesFound();
extern void writeConnectingToWitService();
extern void writeConnectionToWitServiceFailed();
extern void writeConnectedToWitService();
extern void writeEnterWitServer();
extern void writeDisconnectWitServer();

extern void doStartupCommands();


void ssidsLoop();
void browseSsids();
void selectSsidFromFound(int);
int configuredSsidIndex(String);
bool isConfiguredSsid(String);
void getSsidPasswordAndWitIpForFound();
void enterSsidPassword();
void showListOfFoundSSids();
void showListOfSsids();
void selectSsid(int);
void connectSsid();

extern const int maxSsids;
extern int dotCount;
extern double startWaitForSelection;
extern bool haveTriedGuessedDccexPassword;
extern String retrievedPassword;
extern int lastOledScreen;

extern bool retrieveSsidAndPasswordPreference();

extern void writeBattery();
extern void writeVersion();
extern void writeBrowsingForSsids();
extern void writeNoFoundSsids();
extern void writeEnterPassword();
extern void writeFoundSsids();
extern void writeListedSsids();
extern void writeConnectingToSsid();
extern void writeConnectedToSsid();
extern void writeBonjourSetupFailed();
extern void writeConnectionToSsidFailed();

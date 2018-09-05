
#ifndef _API_H
#define _API_H

#include "Particle.h"
#include "application.h"
#include "Subscriber.h"
#include "Spark-Websockets.h"
#include "state_machine.h"
#include "CellLocate.h"
#include "command_set.h"
#include <vector>
#include <string>
#include "ArduinoJson.h"

#define PLAT_ELECTRON   10
#define PLAT_PHOTON     6

#define API_TESTING

#define CLOUD_SEND_INTERVAL_DEFAULT     60000
#define SD_LOG_INTERVAL_DEFAULT         60000
#define SD_CLOUD_SYNC_INTERVAL_DEFAULT  15000
#define SD_BACKUP_INTERVAL_DEFAULT      10000
#define ENV_READ_INTERVAL_DEFAULT       1000
#define HEROKU_SEND_COUNT               1      // messages received before sending

#define SLEEP_LENGTH                    30    // seconds

#define WATCHDOG_TIMEOUT                100000
#define PING_TIMEOUT                    60000

#define LPR_SAMPLE_RATE                 5

#define LPR_TIMESTAMP_IDX               0
#define LPR_FLOWRATE_IDX                1
#define LPR_PSA_PRESSURE_IDX            2
#define LPR_PRESSURE_IDX                3
#define LPR_O2VOL_REMAIN_IDX            4
#define LPR_O2TIME_REMAIN_IDX           5
#define LPR_ACLINESTATUS_IDX            6
#define LPR_ACSWITCHSTATUS_IDX          7
#define LPR_RESORVOIR_SIZE_IDX          8
#define LPR_SYS_TEMP_IDX                9
#define LPR_SYS_HUMIDITY_IDX            10
#define LPR_SYS_ALARM_IDX               11
#define LPR_SYS_O2_ALARM_IDX            12
#define LPR_SD_ALARM_IDX                13

const char idx2keep[] = {LPR_TIMESTAMP_IDX,LPR_FLOWRATE_IDX,LPR_PRESSURE_IDX,\
  LPR_O2VOL_REMAIN_IDX,LPR_O2TIME_REMAIN_IDX,LPR_ACLINESTATUS_IDX,\
  LPR_ACSWITCHSTATUS_IDX,LPR_SYS_TEMP_IDX,LPR_SYS_HUMIDITY_IDX,LPR_SYS_ALARM_IDX,\
  LPR_SYS_O2_ALARM_IDX,LPR_PSA_PRESSURE_IDX,LPR_RESORVOIR_SIZE_IDX,LPR_SD_ALARM_IDX};

extern volatile unsigned long lastPing;

/*
extern Timer cloudTimer;
extern Timer sdLogTimer;
extern Timer syncTimer;
extern Timer sdBkupTimer;
extern Timer envReadTimer;
*/

extern enum system_state State;
extern bool timestampUpdateFlag;

extern ApplicationWatchdog wd;

extern Subscriber pSubscriber;

extern WebSocketClient client;
extern WebSocketClient report;

extern Timer serial_handler;

// structure has placeholder for API_KEY for testing
// new implimentation puts WRITE_API_KEY directly into WEBHOOK integration
// this way PARICLE sends less data to cloud and we don't have to manage API_KEY
// directly in this firmware
struct json_t {

  //std::string dataMsg[25];
  //std::vector<std::string> dataMsg;

  //std::string msgHeader[14] = { "timestamp","flowrate","psaPressure","lprPressure",\
                    "volumeO2","timeRemainingO2","acLineStatus","acSwitchStatus", \
                    "reservoirSize", "temperature","humidity","alarmSystem",\
                    "alarmO2" };

  String dataMsgHeader[25] = {"timestamp","flowrate","mprPressure","patientPressure",\
                    "AuxPressure", "volumeO2","timeRemainingO2","acLineStatus",\
                    "acSwitchStatus", "reservoirSize","PCBtemperature","humidity",\
                    "compressorTemp","o2Percent","batteryVoltage","AC0","AC1","AC2","AC3",\
                    "mprState","criticalAlarm","techAlarm","warnAlarm"};
/*
  String dataMsgHeader[19] = { "timestamp","flowrate","mprPressure","patientPressure",\
                    "volumeO2","timeRemainingO2","acLineStatus","acSwitchStatus", \
                    "reservoirSize", "temperature","humidity","alarmSystem",\
                    "alarmO2","alarmSD", "statusSDLogging", "o2Percent", "mprState"};
*/
  String idMsgHeader[4] = {"name","part","swVersion"};
  String metaMsgHeader[5] = {"latitude","longitude","rssi","qual"};

  String testArray[27];

  String fullMsg2Send;
  String dataJson2Send;
  String metaJson2Send;
  String idJson2Send;
  String eventJson2Send;

  uint8_t msgSize = 0;
  String api_key = ""; // Replace this string with a valid ThingSpeak Write API Key.

  String field1 = "";
  String field2 = "";
  String field3 = "";
  String field4 = "";
  String field5 = "";
  String field6 = "";
  String field7 = "";
  String field8 = "";
  String field9 = "";
  String field10 = "";
  String field11 = "";
  String field12 = "";
  String field13 = "";
  String rssi = "";
  String qual = "";
  String loc = "";
  String deviceName = "";
  String evnt = "";
  String lat = "";
  String lon = "";
  String el = "";
  String status = "";
  String createdAt = "";

  char tHolder[25];;
  //char msg[17][50];
  char msg[1][25]; //unused
};

extern json_t TSjson;

//TSjson.api_key = "blah";//"H6SBZRQMULDQ57E2";

void stateHandler();
uint8_t cloud_connection_handler();

void findLocation();
void parseCSV(char *buf);
void parseCSV();

void generateJSON(String &toJson, String dataMsg[], String headerMsg[],uint8_t msgSize);
void wrapJsonTableColumn(String &toWrap, char *columnName);
void concatJson(String &dest, String &addition);

void createTSjsonTEST(json_t j, String &dest);
void createTSjson(json_t j, String &dest);
void publishJSON();
void push2Heroku();
void push2Heroku(String &toSend);
void updateDeviceName();

void getTimeStamp(char *tstamp);
void csv2Json();
void meas2Json();
void clearFields();

void printCellularStats();
void printAuxStats();

void watchdogCallback();

int cloudCMD(String command);
int cloudMsgFwd(String command);
int cloudGenericRouter(String command);

void lprSerialHandler(char *s);
void serial_router();
void serialRXhandler(int msg, std::vector<uint8_t> *buff);
void notify_sleep_status();

int compareTS(String ots);
int compareTS(char* oTs);
//void onMessage(WebSocketClient client, char* message);

#endif

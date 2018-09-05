
#include "API.h"

// make INTEGRAGE WEBHOOK have API_KEY value hardcoded
// let this file send LESS DATA and doesn't tie FIRMWARE to thingspeak channel
//"B47JW5I72JBCRLM5";
const char* device_part = "pedox_mpr_v1";
const char* sw_version = "1.0.0";

String serialBuffer = String("");
String lastSerialMsg = String("");

enum system_state State;

volatile unsigned long lastPing;
// watchdog timer,
ApplicationWatchdog wd(WATCHDOG_TIMEOUT, watchdogCallback);
Timer serial_handler(5,serial_router);

#if (PLATFORM_ID == PLAT_ELECTRON)
CellLocate cl;
#endif

bool timestampUpdateFlag = false;
WebSocketClient client;
WebSocketClient report;


Subscriber pSubscriber = Subscriber();
json_t TSjson;

StaticJsonBuffer<200> jsonbuffer;

// timer are setup to JUST trigger a FLAG variable
// this prevents SD data access overlap and CLOUD publish
// overlaps
// thus independent timing used in a sequential program
/*
Timer cloudTimer(CLOUD_SEND_INTERVAL_DEFAULT, cloud_ISR);
Timer sdLogTimer(SD_LOG_INTERVAL_DEFAULT, sdLog_ISR);
Timer syncTimer(SD_CLOUD_SYNC_INTERVAL_DEFAULT, sync_ISR);
Timer sdBkupTimer(SD_BACKUP_INTERVAL_DEFAULT, sdbkup_ISR);
Timer envReadTimer(ENV_READ_INTERVAL_DEFAULT, envRead_ISR);
*/

std::vector<uint8_t> rxBuffer;
std::vector<uint8_t> rxBuffer1;

// heading and data have to be Strings
#define JSON_TOKEN(heading,data)\
    ("\"" + String(heading) + "\": \"" + String(data) + "\"")

int cloudFunctionRouter(String command) {
  return 0;
}



JsonObject createJson() {
  JsonObject& root = jsonbuffer.createObject();

  JsonObject& data = root.createNestedObject("data");
  JsonObject& identification = root.createNestedObject("identification");
  JsonObject& event = root.createNestedObject("event");
  JsonObject& meta = root.createNestedObject("meta");

  data["timestamp"] = TSjson.msg[0];
  data["flowrate"] = TSjson.msg[1];
  data["mprPressure"] = TSjson.msg[2];
  data["patientPressure"] = TSjson.msg[3];
  data["AuxPressure"] = TSjson.msg[4];
  data["volumeO2"] = TSjson.msg[5];
  data["timeRemainingO2"] = TSjson.msg[6];
  data["acLineStatus"] = TSjson.msg[7];
  data["acSwitchStatus"] = TSjson.msg[8];
  data["reservoirSize"] = TSjson.msg[9];
  data["PCBtemperature"] = TSjson.msg[10];
  data["compressorTemp"] = TSjson.msg[11];
  data["o2Percent"] = TSjson.msg[12];
  data["batteryVoltage"] = TSjson.msg[13];
  data["AC0"] = TSjson.msg[14];
  data["AC1"] = TSjson.msg[15];
  data["AC2"] = TSjson.msg[16];
  data["AC3"] = TSjson.msg[17];
  data["mprState"] = TSjson.msg[18];
  data["criticalAlarm"] = TSjson.msg[19];
  data["techAlarm"] = TSjson.msg[20];
  data["warnAlarm"] = TSjson.msg[21];

  event["id"] = "update/data";

  identification["name"] = pSubscriber.device_name;
  identification["part"] = device_part;
  identification["swVersion"] = sw_version;

  #if (PLATFORM_ID == PLAT_ELECTRON)
  //CellularSignal sig = Cellular.RSSI();
  //meta["rssi"] = sig.rssi;
  //meta["qual"] = sig.qual;
  #elif (PLATFORM_ID == PLAT_PHOTON)
  meta["rssi"] = WiFi.RSSI();
  #endif


  root.prettyPrintTo(Serial);
  //meta["lat"] =
//  meta["lng"] =


}

int cloudGenericRouter(String command) {
  if (command == "OPSTATS") {
    printAuxStats();
    printCellularStats();
    findLocation();
  }
  return 0;
}

int cloudCMD(String command){
  String toPrint, parameter;

  // find parameters, if exist
  int idx = command.indexOf(",");
  if (idx >= 0) {
    parameter = command.substring(idx+1);
    command = command.substring(0,idx);
  }

  if (command == "TIMESYNC") {
    uint8_t command = static_cast<uint8_t>(COMMAND_TIMESYNC);
    //toPrint.concat(String(command + ",")); // OPCODE
    toPrint.concat(String(command));
    toPrint.concat(String(","));

    //Serial.println(toPrint);
    switch(Time.month()) {
      case (1):
        toPrint.concat(String("Jan"));
        break;
      case (2):
        toPrint.concat(String("Feb"));
        break;
      case (3):
        toPrint.concat(String("Mar"));
        break;
      case(4):
        toPrint.concat(String("Apr"));
        break;
      case(5):
        toPrint.concat(String("May"));
        break;
      case(6):
        toPrint.concat(String("Jun"));
        break;
      case(7):
        toPrint.concat(String("Jul"));
        break;
      case(8):
        toPrint.concat(String("Aug"));
        break;
      case(9):
        toPrint.concat(String("Sep"));
        break;
      case(10):
        toPrint.concat(String("Oct"));
        break;
      case(11):
        toPrint.concat(String("Nov"));
        break;
      case(12):
        toPrint.concat(String("Dec"));
        break;
    }
    char t[25];
    sprintf(t," %02d %04d,%02d:%02d:%02d\n",\
      Time.day(),Time.year(),Time.hour(),Time.minute(),Time.second());
    toPrint.concat(String(t));

    Serial.println("updating Timestamp....");
    Serial.println(toPrint);
    // EX. 1,Sep 9 2016,13:12:55
    Serial1.write(toPrint);

    Particle.publish(String(pSubscriber.device_name) + "/TIME", toPrint);
    return 0;
  } else if(command == "RESET") {
    uint8_t command = static_cast<uint8_t>(COMMAND_RESET);
    Serial.print("RESETING LPR\n");
    toPrint.concat(String(command));
    toPrint.concat(String(",\n"));
    //Serial.write(toPrint);
    Serial1.write(toPrint);
    return 0;
  }else if(command == "RELAY") {
    uint8_t command = static_cast<uint8_t>(COMMAND_RELAY);
    toPrint.concat(String(command));
    toPrint.concat(String(",\n"));
    Serial1.write(toPrint);
    return 0;
  }else if(command == "SET_LOC_REC") {
    uint8_t command = static_cast<uint8_t>(COMMAND_SET_LOC_REC);
    toPrint.concat(String(command));
    toPrint.concat(String(","));
    toPrint.concat(parameter);
    toPrint.concat(String(",\n"));
    Serial1.write(toPrint);
    return 0;
  }

  return 1;
}

int cloudMsgFwd(String command) {
  command.concat(String("\n"));
  Serial.println("Forward msg: ");
  Serial.write(command);
  Serial1.write(command);
  return 0;
}

void serialRXhandler(int msg, std::vector<uint8_t> *buff) {
  static int i = 0;

  static unsigned long lastMessage = 99999;
  //Serial.println(millis() - lastMessage);
  if ((millis() - lastMessage) >= 1000) {
    // timeout, data receive error, delete buffer
    // last message was incomplete, using BUFFER length as indicator
    Serial.println("Message recieve error");
    Serial.print("message Timeout: ");
    Serial.println(millis() - lastMessage);
    Serial.println((char*)buff->data());
    i = 0;
    memset(TSjson.msg,0,sizeof(TSjson.msg));
    //TSjson.dataMsg.erase(0,TSjson.dataMsg.length());
    //TSjson.dataMsg.erase(0,TSjson.dataMsg.size());

    //TSjson.dataMsg.resize(0);
    buff->clear();
    //memset(buffer,0,sizeof(buffer));
  }

  // update last parsed character
  lastMessage = millis();


  //Serial.println(msg);
  if (msg == 44 || msg == 10) {
    // sepearte at COMMA ','
    //uint8_t* p = rxBuffer.data();
    //Serial.println("found command or LR");
    uint8_t* p = buff->data();
    //TSjson.dataMsg.push_back(p);

    String pp;
    for (int ii=0;ii<buff->size();ii++) {
      pp.concat(String((char)*p));
      //TSjson.dataMsg[i].push_back((char)*p);
      //Serial.println(TSjson.dataMsg.back());
      //Serial.println(String(*p));
      p++;
    }
    TSjson.testArray[i] = pp;
    Serial.println(TSjson.testArray[i]);
    //const char* ptrData = TSjson.dataMsg[i].data();
    //Serial.println(ptrData);
    // need to define global string
    //TSjson.dataMsg[i].push_back((char)pp.c_str());

    //strcpy(TSjson.msg[i],pp.c_str());

    //Serial.print("MSG: ");
    //Serial.println(TSjson.msg[i]);

    i++;
    buff->clear();

//  }else if(msg == 10) {
    if (msg == 10) {
      TSjson.msgSize = i-1; // full message minus COMMAND index
      i = 0;
      bool sendLogic = false;
      bool sleepLogic = false;

      // JSON creator
      //createJson();
      //Particle.publish("/RELAY","MESSAGE");
      //buff->clear();
      // send
      //Serial.println("Creating STRING");
      String jsonMsg0,jsonMsg1,dd,jsonTest,s;
      enum serial_commands command = static_cast<serial_commands>(TSjson.testArray[TSjson.msgSize].toInt());
      switch (command) {
        case COMMAND_GENERIC_EVENT:
          Serial.println("COMMAND_GENERIC_EVENT");
          TSjson.eventJson2Send = "{\"event\":{\"id\":\"" + TSjson.testArray[0] + "\"}}";
/*
          jsonMsg0 = String("\"" + TSjson.testArray[0] + "\"");
          wrapJsonTableColumn(jsonMsg0,"id");

          if (TSjson.msgSize == 2) {
            jsonMsg1 = String("\"" + TSjson.testArray[1] + "\"");
            wrapJsonTableColumn(jsonMsg1,"data");
            concatJson(jsonMsg0,jsonMsg1);
          }
          jsonMsg0 = "{" + jsonMsg0 + "}";
          wrapJsonTableColumn(jsonMsg0,"event");
          jsonMsg0 = "{" + jsonMsg0 + "}";
*/
          TSjson.fullMsg2Send = TSjson.eventJson2Send;
          sendLogic = true;
          break;
        case COMMAND_DATA:
          Serial.println("COMMAND_DATA");
          // create JSON
          generateJSON(jsonTest,TSjson.testArray,TSjson.dataMsgHeader,TSjson.msgSize);
          wrapJsonTableColumn(jsonTest,"data");
          dd = "{\"id\":\"update/data\"}";
          wrapJsonTableColumn(dd,"event");
          concatJson(jsonTest,dd);


          jsonTest = "{" + jsonTest + "}";
          // MESSAGE SENT TO HEROKU
          TSjson.fullMsg2Send = jsonTest;
          //csv2Json();

          // Store TIMESTAMP for later check
          s = TSjson.testArray[LPR_TIMESTAMP_IDX];

          Serial.print("TIMESTAMP STORED: ");
          Serial.println(TSjson.testArray[LPR_TIMESTAMP_IDX]);

          s.toCharArray(TSjson.msg[LPR_TIMESTAMP_IDX], 16);
          s.toCharArray(TSjson.tHolder,16);

          static uint8_t sendIntervalCounter = 0;
          sendIntervalCounter += 1;
          if (sendIntervalCounter >= HEROKU_SEND_COUNT) {
            sendLogic = true;
            sendIntervalCounter = 0;
          }
          break;
        case COMMAND_PARTICLE_SLEEP:
          sendLogic = false;
          sleepLogic = true;
        break;
        case QUERY_PARTICLE_AWAKE:
          notify_sleep_status();
        break;
      }

      //TSjson.msg[LPR_TIMESTAMP_IDX] = TSjson.testArray[LPR_TIMESTAMP_IDX].c_str();
      //TSjson.msg[LPR_TIMESTAMP_IDX] = s.c_str();
      //TSjson.fullMsg2Send[LPR_TIMESTAMP_IDX].toCharArray(TSjson.msg[LPR_TIMESTAMP_IDX],TSjson.fullMsg2Send[LPR_TIMESTAMP_IDX].length());

      //Serial.println("Moving STATE");
      if (sendLogic) {
        State = TO_HEROKU;  // publish cannot be issued here, inside ISR
      }else {
        clearFields();
        TSjson.fullMsg2Send = "";
      }
      if (sleepLogic) {
        State = TO_SLEEP;
      }
      //publishJSON();
      //push2Heroku();
      //clearFields();
    }
  } else {
    //rxBuffer.push_back(msg);
    //Serial.print("adding: ");
    //Serial.println(msg);
    buff->push_back(msg);

  }
}

void serial_router() {
  while (Serial.available() > 0) {
    //Serial1.readStringUntil(',');
    serialRXhandler(Serial.read(),&rxBuffer);
  }

  while (Serial1.available() > 0) {
    serialRXhandler(Serial1.read(),&rxBuffer1);
  }
}

void notify_sleep_status() {
  // notify MASTER of AWAKEN
  String toPrint;
  uint8_t command = static_cast<uint8_t>(COMMAND_WIRELESS_AWAKE);
  toPrint.concat(String(command));
  toPrint.concat(String(",\n"));
  Serial1.write(toPrint);
}

uint8_t cloud_connection_handler() {
  #if (PLATFORM_ID == PLAT_ELECTRON)
    // connectionless UDP,
    Particle.process();
    /*
    if (Particle.connected()) {
      return 0;
    } else if(!Cellular.ready()) {
      return 1;
    } else if(!Particle.connected()) {
      return 2;
    }
    */
    return 0;
  #endif

  #if (PLATFORM_ID == PLAT_PHOTON)
    uint8_t timeout = 5;
    Particle.process();
    while(!Particle.connected() && timeout--) {
      Particle.process();
      delay(1);
    }
    return 0;
  #endif
}

void watchdogCallback() {
  Serial.println("WATCHDOG!!!");
  System.reset();
}

int compareTS(String ots) {

  String s = ots.substring(1,4);
  float holder = s.toFloat();
  int result = Time.year() - holder;

  Serial.print("helpers: ");
  Serial.print(ots);
  Serial.print("  ");
  Serial.print(s);
  Serial.print("  ");
  Serial.print(holder);
  Serial.print("  ");
  Serial.println(result);
  return 0;
}

int compareTS(char* oTs)
/*
 * compare PARTICLE TIME with other hardware TIME
 * RETURN:  1 - Timestamp is off by 25 seconds or more
 *          0 - Timestamp is under 25 second difference
*/
{
  int result,holder;
  char pHolder[5];
  char *ptr = oTs;
  result = 0;

  Serial.print("TIMESTAMP TO COMPARE: ");
  Serial.println(oTs);

  strncpy(pHolder,ptr,4);
  holder = atoi(pHolder);
  result = Time.year() - holder;

  Serial.print("year OFFSET: ");
  Serial.println(abs(result));

  if (abs(result)) return 1;


  memset(pHolder,0,sizeof(pHolder));
  ptr += 4;
  strncpy(pHolder,ptr,2);
  holder = atoi(pHolder);
  result = Time.month() - holder;

  Serial.print("month OFFSET: ");
  Serial.println(abs(result));

  if (abs(result)) return 1;


  memset(pHolder,0,sizeof(pHolder));
  ptr += 2;
  strncpy(pHolder,ptr,2);
  holder = atoi(pHolder);
  result = Time.day() - holder;

  Serial.print("day OFFSET: ");
  Serial.println(abs(result));

  if (abs(result)) return 1;


  memset(pHolder,0,sizeof(pHolder));
  ptr += 3;
  strncpy(pHolder,ptr,2);
  holder = atoi(pHolder);
  result = Time.hour() - holder;

  Serial.print("hour OFFSET: ");
  Serial.println(abs(result));

  if (abs(result)) return 1;


  memset(pHolder,0,sizeof(pHolder));
  ptr += 2;
  strncpy(pHolder,ptr,2);
  holder = atoi(pHolder);
  result = Time.minute() - holder;

  Serial.print("MINUTE OFFSET: ");
  Serial.println(abs(result));

  if (abs(result)) return 1;


  memset(pHolder,0,sizeof(pHolder));
  ptr += 2;
  strncpy(pHolder,ptr,2);
  holder = atoi(pHolder);
  result = Time.second() - holder;

  Serial.print("SECONDS OFFSET: ");
  Serial.println(abs(result));

  if (abs(result) > 25) {
    return 1;
  }
  return 0;
}


void csv2Json(){
  // DEBUGGING
  /*
  for (int i = 0; i < 6; i++) {
   Serial.print(TSjson.msg[i]);
   Serial.print(",");
 }*/
  //Serial.println();
  //Serial.print("freeMemory: ");
  //Serial.println(System.freeMemory());
  TSjson.evnt = "data";
/*
  TSjson.f1 = String(TSjson.msg[LPR_TIMESTAMP_IDX]);
  TSjson.f2 = String(TSjson.msg[LPR_FLOWRATE_IDX]);
  TSjson.f3 = String(TSjson.msg[LPR_PRESSURE_IDX]);
  TSjson.f4 = String(TSjson.msg[LPR_O2VOL_REMAIN_IDX]);
  TSjson.f5 = String(TSjson.msg[LPR_O2TIME_REMAIN_IDX]);
  TSjson.f6 = String(TSjson.msg[LPR_ACLINESTATUS_IDX]);
  TSjson.f7 = String(TSjson.msg[LPR_ACSWITCHSTATUS_IDX]);
  //TSjson.f8 = String(TSjson.msg[LPR_O2_VOLTAGE_IDX]);
  TSjson.f9 = String(TSjson.msg[LPR_SYS_TEMP_IDX]);
  TSjson.f10 = String(TSjson.msg[LPR_SYS_HUMIDITY_IDX]);
  TSjson.f11 = String(TSjson.msg[LPR_PSA_PRESSURE_IDX]);
*/
  TSjson.field1 = String(TSjson.msg[LPR_TIMESTAMP_IDX]);
  TSjson.field2 = String(TSjson.msg[LPR_FLOWRATE_IDX]);
  TSjson.field3 = String(TSjson.msg[LPR_PSA_PRESSURE_IDX]);

  TSjson.field4 = String(TSjson.msg[LPR_PRESSURE_IDX]);
  TSjson.field5 = String(TSjson.msg[LPR_O2VOL_REMAIN_IDX]);
  TSjson.field6 = String(TSjson.msg[LPR_O2TIME_REMAIN_IDX]);
  TSjson.field7 = String(TSjson.msg[LPR_ACLINESTATUS_IDX]);
  TSjson.field8 = String(TSjson.msg[LPR_ACSWITCHSTATUS_IDX]);
  TSjson.field9 = String(TSjson.msg[LPR_RESORVOIR_SIZE_IDX]);

  TSjson.field10 = String(TSjson.msg[LPR_SYS_TEMP_IDX]);

  TSjson.field11 = String(TSjson.msg[LPR_SYS_HUMIDITY_IDX]);

  TSjson.field12 = String(TSjson.msg[LPR_SYS_ALARM_IDX]);
  TSjson.field13 = String(TSjson.msg[LPR_SYS_O2_ALARM_IDX]);

  int diff = compareTS(TSjson.msg[LPR_TIMESTAMP_IDX]);
  if (diff) {
    Serial.println("timestamp offset found....event queue submitted");
    timestampUpdateFlag = true;
  }


  // Temperture and humidity
  //TSjson.status = String(TSjson.msg[LPR_SYS_TEMP_IDX]) + " " + String(TSjson.msg[LPR_SYS_HUMIDITY_IDX]);

  #if (PLATFORM_ID == PLAT_PHOTON)
    //TSjson.rssi = Wifi.RSSI();
  #endif
  #if (PLATFORM_ID == PLAT_ELECTRON)

  #endif
  //TSjson.createdAt = String(TSjson.msg[0]);
  //TSjson.field7 = String("");

  //publishJSON();
/*
  // can only publish every 15 seconds to THINGSPEAK
  Particle.publish(String(pSubscriber.device_name) + "/LPR", \
      "{ \"1\":\"" + TSjson.field1 + "\",\
      \"2\":\"" + TSjson.field2 + "\",\
      \"3\":\"" + TSjson.field3 + "\",\
      \"4\":\"" + TSjson.field4 + "\",\
      \"5\":\"" + TSjson.field5 + "\",\
      \"6\":\"" + TSjson.field6 + "\",\
      \"s\":\"" + TSjson.status + "\"}",\
      60,PRIVATE);
*/
  //Serial.println("SD Sync Publish");
}
void idFillData(String s[]) {
  s[0] = String(pSubscriber.device_name);
  s[1] = String(device_part);
  s[2] = String(sw_version);
}

void metaFillData(String s[]) {

  #if (PLATFORM_ID == PLAT_ELECTRON)
  //findLocation();
  CellularSignal sig = Cellular.RSSI();
  TSjson.rssi = String(sig.rssi);
  TSjson.qual = String(sig.qual);

  s[0] = cl.lat;
  s[1] = cl.lng;
  s[2] = TSjson.rssi;
  s[3] = TSjson.qual;
  #endif

}
//void eventFillData(String &s)

void updateDeviceName() {
  clearFields();

  /** Deprecated version
  //TSjson.evnt = String("ack");
  //TSjson.deviceName = String(pSubscriber.device_name);
  */


  // create IDENTIFICATION
  String idMsg[4];
  idFillData(idMsg);
  generateJSON(TSjson.idJson2Send,idMsg,TSjson.idMsgHeader,3);
  wrapJsonTableColumn(TSjson.idJson2Send,"identification");

  // create EVENT
  TSjson.eventJson2Send = "\"event\":{\"id\":\"connect\"}";
  String toSend = "{" + TSjson.idJson2Send + "," + TSjson.eventJson2Send + \
                   "}";
  push2Heroku(toSend);

  #if (PLATFORM_ID == PLAT_ELECTRON)
    // create META

    String metaMsg[5];
    metaFillData(metaMsg);
    generateJSON(TSjson.metaJson2Send,metaMsg,TSjson.metaMsgHeader,4);
    wrapJsonTableColumn(TSjson.metaJson2Send,"meta");

    TSjson.eventJson2Send = "\"event\":{\"id\":\"update/meta\"}";
    toSend = "{" + TSjson.eventJson2Send + \
              "," + TSjson.metaJson2Send + "}";
    //publishJSON();
    push2Heroku(toSend);

  #endif

  TSjson.idJson2Send = "";
  clearFields();


}

void meas2Json() {

}

void clearFields() {
  TSjson.api_key.remove(0);
  TSjson.field1.remove(0);
  TSjson.field2.remove(0);
  TSjson.field3.remove(0);
  TSjson.field4.remove(0);
  TSjson.field5.remove(0);
  TSjson.field6.remove(0);
  TSjson.field7.remove(0);
  TSjson.field8.remove(0);
  TSjson.field9.remove(0);
  TSjson.field10.remove(0);
  TSjson.field11.remove(0);
  TSjson.field12.remove(0);
  TSjson.field13.remove(0);
  TSjson.rssi.remove(0);
  TSjson.qual.remove(0);
  TSjson.loc.remove(0);
  TSjson.deviceName.remove(0);
  TSjson.evnt.remove(0);
  TSjson.lat.remove(0);
  TSjson.lon.remove(0);
  TSjson.el.remove(0);
  TSjson.status.remove(0);
  TSjson.createdAt.remove(0);

  TSjson.metaJson2Send = "";
  TSjson.dataJson2Send = "";
  TSjson.idJson2Send = "";
  TSjson.eventJson2Send = "";
}

// Publish can only be called every second
// Thus this can only do a line at a time,
// function called on a SECOND timer
void parseCSV() {
  // open file with "_TEMP", if not open
    // if file doesnt exist, STATE = CLOUD_CONNECTED
  // read line
  // convert line to JSON
  // publish
  char buf[400];
  int i;
  /*
  int status = sd.tempFileHandler(buf);
  switch(status) {
    case (1):
      Serial.println("moving to CLOUD CONNECTED");
      currentState = CLOUD_CONNECTED;
      break;
    case (2):
      // forces rescan
      break;
    case (0):
      Serial.println("reading Line:");
      Serial.print(buf);
      // still reading file, break apart BUF
      */
      lastSerialMsg.toCharArray(buf,lastSerialMsg.length());

      i = 0;
      char *pch;
      //char* strArray[40];
      char strArray[40];
      Serial.println(System.freeMemory());

      pch = strtok(buf,",");
      while (pch != NULL) {
        //Serial.print(pch);
        //Serial.print(",");
        //TSjson.msg[i] = (char*)malloc(strlen(pch) + 1);
        strcpy(TSjson.msg[i],pch);
        //strcpy(strArray, pch);
        //Serial.println(strArray);
        i++;
        pch = strtok(NULL,",");
      }
      Serial.println();

      //csv2Json();
      //publishJSON();
  //}
}

void stateHandler() {
  /*
  enum State next_state = currentState;

  switch (currentState) {
    case STATE_START:
      if (Particle.connected()) {
          Serial.println("MADE IT TO START");
          Serial.println("Moving to SYNC");
          // SYNC will check for LOCAL SD storage, send data,
          // then return to CLOUD_CONNECTED
          //next_state = CLOUD_CONNECTED;
          next_state = SYNC;
      }else {
          Serial.println("Moving to LOG");
          next_state = LOCAL_LOG;
      }
      break;
    case CLOUD_CONNECTED:
      // STATE MACHINE should only reach this STATE from SYNC
      // Cloud disconnected, move state
      if (syncTimer.isActive()) {syncTimer.stop();}
      if (!Particle.connected()) {
        Serial.println("Moving to LOG");
        next_state = LOCAL_LOG;
      }
      break;
    case LOCAL_LOG:
      // stop CLOUD SEND
      if (cloudTimer.isActive()){cloudTimer.stop();}
      // start SD timer
      if (!sdLogTimer.isActive()){sdLogTimer.start();}
      if (Particle.connected()) {
        Serial.println("Moving to SYNC");
        next_state = SYNC;
      }
      break;
    case SYNC:
      if (sdLogTimer.isActive()){sdLogTimer.stop();}
      if (Particle.connected()) {
        // CLOUD SEND interval running
        if (!cloudTimer.isActive()){cloudTimer.start();}

        // Cloud/SD sync interval running
        if (!syncTimer.isActive()) {syncTimer.start();}

      } else {
        // this is difficult. means system was reading file
        // and sending to CLOUD
        // we need to remember where in the file (last send)
        // and/or delete each data line as it is sent out
        if (syncTimer.isActive()) {syncTimer.stop();}
        Serial.println("Moving to LOG");
        next_state = LOCAL_LOG;
      }
      break;
  }
  // update SYSTEM
  currentState = next_state;
*/
}


// param[out] - tstamp
void getTimeStamp(char *tstamp) {
  // ISO 8601
  sprintf(tstamp,"%04d%02d%02dT%02d%02d%02d",\
      Time.year(),Time.month(),Time.day(),Time.hour(),Time.minute(),Time.second());
}

void parseCSV(char *buf){
  int i = 0;
  char *pch;
  //char* strArray[40];
  char strArray[40];
  Serial.println(System.freeMemory());

  pch = strtok(buf,",");
  while (pch != NULL) {
    //Serial.print(pch);
    //Serial.print(",");
    //TSjson.msg[i] = (char*)malloc(strlen(pch) + 1);
    strcpy(TSjson.msg[i],pch);
    //strcpy(strArray, pch);
    //Serial.println(strArray);
    i++;
    pch = strtok(NULL,",");
  }
  Serial.println();
  csv2Json();
  publishJSON();
  clearFields();
}


void lprSerialHandler(char *s) {
  static int counter = 0;
  static int idx = 0;
  static char buffer[400];
  static unsigned long lastMessage = 99999;

  if (strlen(buffer) >= 30 && (millis() - lastMessage) >= 1000) {
    // timeout, data receive error, delete buffer
    // last message was incomplete, using BUFFER length as indicator
    Serial.println("Message recieve error");
    Serial.print("message Timeout: ");
    Serial.println(millis() - lastMessage);
    idx = 0;
    memset(buffer,0,sizeof(buffer));
  }

  // update last parsed character
  lastMessage = millis();

  // copy char into buffer
  strcpy(&buffer[idx],s);
  //Serial.print("buff: ");
  //Serial.println(buffer);
  //buffer[idx] = *s;
  idx++;
  if (strcmp(&buffer[idx-1],"\n") == 0) {
  //char *pch = strstr(buffer,"\n");
  //if (pch != NULL) {
    // erase line feed
    memset(&buffer[idx-1],0,1);
    //memset(pch,0,1);
    //strcpy(&buffer[idx-1],0);
    Serial.println(buffer);
    if (counter++ >= LPR_SAMPLE_RATE) {
      parseCSV(buffer);
      counter = 0;
      //System.sleep(SLEEP_MODE_DEEP,60);
      //lastSerialMsg = String("");
    }
    idx = 0;
    memset(buffer,0,sizeof(buffer));
  }
/*
  String buf = String(s);
  serialBuffer.concat(buf);
  if (serialBuffer.endsWith("\n"))
  {
    //Serial.println("FOUND END");
    serialBuffer.remove(serialBuffer.length()-1);
    Serial.println(serialBuffer);
    //Particle.publish("lpr_test",serialBuffer,60,PRIVATE);
    lastSerialMsg = serialBuffer;
    serialBuffer = String("");
    if (counter++ >= LPR_SAMPLE_RATE) {
      parseCSV();
      counter = 0;
      lastSerialMsg = String("");
    }
  }else {
    //Serial.println("didnt find end");
  }
  */
}

void publishJSON() {
  String json2Send;
  createTSjson(TSjson,json2Send);
  Serial.println("SENDING:");
  Serial.println(json2Send);

  // make sure DEVICE_NAME is filled in,
  int s = strcmp(pSubscriber.device_name,"");
  Serial.print("DEVICE NAME: ");
  Serial.println(s);
  if (s == 0){
  //if (strcmp(pSubscriber.device_name,"unknown") == 0) {
    Serial.println("PUBLISHED spark/device/name");
    Particle.process();
    Particle.publish("spark/device/name");
    Particle.process();
    Particle.process();
    Particle.process();
  }
  if (!Particle.publish(String(pSubscriber.device_name) + "/TS", json2Send,60,PRIVATE)) {
    // event did not publish, enable SD logging
    //currentState = LOCAL_LOG;
  }
}

//void generateJSON(String& toJson, String dataMsg[], std::string headerMsg[]) {
void generateJSON(String &toJson, String dataMsg[], String headerMsg[], uint8_t msgSize) {
  toJson = "{";
  for (int i = 0; i < msgSize; i++) {
      toJson = toJson + String("\"") + headerMsg[i] + String("\":\"") + dataMsg[i] + String("\"");
      //Serial.println(toJson);

      toJson = toJson + ",";
  }

  toJson.remove(toJson.length()-1);

  toJson = toJson + "}";

}

void wrapJsonTableColumn(String &toWrap, char *columnName) {
  String wrapper;
  //wrapper = "{";
  wrapper = wrapper + "\"" + String(columnName) + "\":" + toWrap;
  //wrapper = wrapper + "}";
  toWrap = wrapper;
}

void concatJson(String &dest, String &addition) {
  dest = dest + "," + addition;
}

void push2Heroku() {

}
void push2Heroku(String &json2Send) {
  static char msg[500];

  String jsonTest = json2Send;
  // create JSON string
  createTSjsonTEST(TSjson,json2Send);

  // convert to char array
  jsonTest.toCharArray(msg,jsonTest.length()+1);

//  Serial.println("SENDING:");
//  Serial.println(msg);

  // make sure DEVICE_NAME is filled in,
  int s = strcmp(pSubscriber.device_name,"");
  Serial.print("DEVICE NAME: ");
  Serial.println(pSubscriber.device_name);
  if (s == 0){
  //if (strcmp(pSubscriber.device_name,"unknown") == 0) {
    Serial.println("PUBLISHED spark/device/name");
    Particle.process();
    Particle.publish("spark/device/name");
    Particle.process();
    Particle.process();
    Particle.process();
  }

  // websocket send
  client.send(msg);

  //Particle.publish("/HEROKU",msg);
  memset(msg,0,sizeof(msg));
}
//void updateSystemStatus(system_status_t status) {
    // state machine logic goes here

//}



// Function to build the 'json' to trigger the Webhook.  To save characters the string only includes parameters that are not null.
void createTSjsonTEST(json_t j, String &dest) {
  char t[50];
  getTimeStamp(t);

  dest = "{";

  dest = dest + "\"identification\":{\"name\":\"TEST\",\"part\":\"TEST\"},";
  dest = dest + "\"meta\":{\"lat\":\"12\",\"lng\":\"32\",\"rssi\":\"-98\"},";
  dest = dest + "\"data\":{\"timestamp\":\"" + String(t) + "\",\"psaPressure\":\"32\",\"flow\":\"4\"},";
  //dest = dest + "\"data\":{\"psaPressure\":\"32\",\"flow\":\"4\"},";
  dest = dest + "\"evnt\":\"data\"";
  dest = dest + "}";

}
void createTSjson(json_t j, String &dest)
{
  // dest = "{ \"k\":\"" + api_key + "\", \"1\":\""+ field1 +"\", \"2\":\""+ field2 +"\",\"3\":\""+ field3 +"\",\"4\":\""+ field4 +"\",\"5\":\""+ field5 +"\",\"6\":\""+ field6 +"\",\"7\":\""+ field7 +"\",\"8\":\""+ field8 +"\",\"a\":\""+ lat +"\",\"o\":\""+ lon +"\",\"e\":\""+ el +"\", \"s\":\""+ status +"\"}";

    dest = "{";

    if(j.evnt.length()>0){
        //dest = dest + "\"s\":\""+ j.status +"\",";
        //dest = dest + ",";
        dest = dest + "\"evnt\":\""+ j.evnt +"\"";
    }

    if(j.field1.length()>0){
        dest = dest + ",";
        dest = dest + "\"f1\":\""+ j.field1 +"\"";
    }

    if(j.field2.length()>0){
        dest = dest + ",";
        dest = dest + "\"f2\":\""+ j.field2 +"\"";
    }

    if(j.field3.length()>0){
        dest = dest + ",";
        dest = dest + "\"f3\":\""+ j.field3 +"\"";
    }

    if(j.field4.length()>0){
        dest = dest + ",";
        dest = dest + "\"f4\":\""+ j.field4 +"\"";
    }

    if(j.field5.length()>0){
        dest = dest + ",";
        dest = dest + "\"f5\":\""+ j.field5 +"\"";
    }

    if(j.field6.length()>0){
        dest = dest + ",";
        dest = dest + "\"f6\":\""+ j.field6 +"\"";
    }

    if(j.field7.length()>0){
        dest = dest + ",";
        dest = dest + "\"f7\":\""+ j.field7 +"\"";
    }

    if(j.field8.length()>0){
        dest = dest + ",";
        dest = dest + "\"f8\":\""+ j.field8 +"\"";
    }

    if(j.field9.length()>0){
        dest = dest + ",";
        dest = dest + "\"f9\":\""+ j.field9 +"\"";
    }

    if(j.field10.length()>0){
        dest = dest + ",";
        dest = dest + "\"f10\":\""+ j.field10 +"\"";
    }

    if(j.field11.length()>0){
        dest = dest + ",";
        dest = dest + "\"f11\":\""+ j.field11 +"\"";
    }

    if(j.field12.length()>0){
        dest = dest + ",";
        dest = dest + "\"f12\":\""+ j.field12 +"\"";
    }

    if(j.field13.length()>0){
        dest = dest + ",";
        dest = dest + "\"f13\":\""+ j.field13 +"\"";
    }

    if(j.rssi.length()>0) {
      dest = dest + ",";
      dest = dest + "\"rssi\":\""+ j.rssi + "\"";
    }

    if(j.qual.length()>0) {
      dest = dest + ",";
      dest = dest + "\"qual\":\""+ j.qual + "\"";
    }

    if(j.loc.length()>0) {
      // is already in JSON FORMAT
      dest = dest + ",";
      //dest = dest + "\"loc\":\""+ j.loc + "\"";
      dest = dest + "\"loc\":"+ j.loc ;
    }

    if(j.deviceName.length()>0) {
      dest = dest + ",";
      dest = dest + "\"n\":\""+ j.deviceName + "\"";
    }

    if(j.lat.length()>0){
        dest = dest + ",";
        dest = dest + "\"a\":\""+ j.lat +"\"";
    }

    if(j.lon.length()>0){
        dest = dest + ",";
        dest = dest + "\"o\":\""+ j.lon +"\"";
    }

    if(j.el.length()>0){
        dest = dest + ",";
        dest = dest + "\"e\":\""+ j.el +"\"";
    }

    if(j.status.length()>0){
        //dest = dest + "\"s\":\""+ j.status +"\",";
        dest = dest + ",";
        dest = dest + "\"s\":\""+ j.status +"\"";
    }

    if(j.api_key.length()>0){
      dest = dest + ",";
      dest = dest + "\"k\":\"" + j.api_key + "\"";
    }

    if (j.createdAt.length()>0) {
      dest = dest + ",";
      dest = dest + "\"created_at\":\"" + j.createdAt + "\"";
    }
    dest = dest + "}";

    //dest = dest + "\"k\":\"" + j.api_key + "\"}";
}

void printCellularStats(){
  #if (PLATFORM_ID == PLAT_ELECTRON)

    String bands;

    CellularSignal sig = Cellular.RSSI();
    // SYNTAX
    CellularBand band_avail;
    Cellular.getBandAvailable(band_avail);

    if (Cellular.getBandSelect(band_avail)) {
        Serial.print("Available Bands: ");
        for (int x=0; x<band_avail.count; x++) {
            Serial.printf("%d", band_avail.band[x]);
            bands.concat(String(band_avail.band[x]));
            if (x+1 < band_avail.count) {
              Serial.printf(",");
              bands.concat(String(","));
            }
        }
        Serial.println();
    }else {
        Serial.printlnf("Bands available not retrieved from the modem!");
    }

    Serial.print("RSI: ");
    Serial.println(sig.rssi);
    Serial.print("QUAL: ");
    Serial.print(sig.qual);

    Particle.publish(String(pSubscriber.device_name) + "/OP", "RSI: " + String(sig.rssi) + " QUAL: " + String(sig.qual) + \
                      " BANDS: " + bands);
  #endif
}

void printAuxStats() {
  #if (PLATFORM_ID == PLAT_ELECTRON)
    FuelGauge fuel;
    float soc = fuel.getSoC();
    float battV = fuel.getVCell();
    Serial.print("SoC: ");
    Serial.println( soc);
    Serial.print("BattVOLTAGE: ");
    Serial.println( battV );
    Particle.publish(String(pSubscriber.device_name) + "/OP","SOC: " + String(soc) + " BattVOLTAGE: " + String(battV));
  #endif
}

void findLocation(){

  #if (PLATFORM_ID == PLAT_ELECTRON)
  uint8_t tries = 0;
  cl.reprogramUBLOX();
  cl.locate();
  while (!cl.completed() &&  tries++ < 10) {
    if (cl.get_response()) {
      cl.display();
      cl.googleMaps();
      String s;
      cl.jsonReportPartial(s);
      Serial.println(s.c_str());
      TSjson.loc = s;

   } else {
      Serial.printlnf("Failed to locate position, did not get valid response, try %d", tries);
      if (tries < 50) delay(100);
    }
  }
  #endif

}

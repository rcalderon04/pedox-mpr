/*
 * Project rev2
 * Description:
 * Author:
 * Date:
 */

 //#include "Subscriber.h"
 //#include "application.h"
 //#include "Particle.h"
 #include "API.h"

 PRODUCT_ID(7742);
 PRODUCT_VERSION(2);

 #define ONE_DAY_MILLIS 					(24 * 60 * 60 * 1000)
 #define HALF_DAY_MILLIS         (12 * 60 * 60 * 1000)

 //extern Subscriber pSubscriber;
 //Subscriber pSubscriber = Subscriber();
 char PING[] = "9";
 char PONG[] = "A";
 char clientURL[] = "blooming-harbor-89565.herokuapp.com";

 int led2blue(String extra);
 void socketMessageHandler(WebSocketClient client, char* message);
 void system_sleep_handler();

 unsigned long lastSync = millis();

 /*
 void serialEvent1() {
   while(Serial1.available() > 0) {
     char buf[5];
     int c = Serial1.read();
     sprintf(buf,"%c",c);
     //Serial.print(c);
     lprSerialHandler(buf);
   }
 }
 */

 void socketMessageHandler(WebSocketClient client, char* message) {
   RGB.control(true);
   if (strcmp(message,"ack") == 0) {
   //  deviceSendFlag = true;
     RGB.color(128,128,0);
     updateDeviceName();

   //  wd.checkin();
   }

   if (strcmp(message,"pong") == 0) {
     //deviceSendFlag = true;
     lastPing = millis();
     RGB.color(128,128,0);
     Serial.println("got PING");
   }

   if (strcmp(message, PING) == 0){
     //deviceSendFlag = true;
     lastPing = millis();
     RGB.color(128,128,0);
     Serial.println("got PING");
   }

   RGB.control(false);
 }


 int led2blue(String extra) {

   digitalWrite(D7,!digitalRead(D7));
   return 0;
 }

 int systemCtrlHandler(String msg) {
   int cmdIdx = msg.indexOf(",");

   Serial.println("recieved: ");
   Serial.println(msg.substring(0));

   String cmd = msg.substring(0,cmdIdx);

   // system calls end before function RETURNS
   // leaving the calling CLIENT hanging
   if (cmd.compareTo("dfu") == 0){
     Particle.publish(String(pSubscriber.device_name) + "/DFU");
     State = TO_DFU;
     //System.dfu();
   }else if (cmd.compareTo("safe") == 0){
     Particle.publish(String(pSubscriber.device_name) + "/SAFEMODE");
     State = TO_SAFEMODE;
     //System.enterSafeMode();
   }else if (cmd.compareTo("reset") == 0){
     Particle.publish(String(pSubscriber.device_name) + "/RESET");
     State = TO_RESET;
     //System.reset();
   } else if (cmd.compareTo("ping") == 0) {

     Particle.publish(String(pSubscriber.device_name) + "/PONG","IP: " + String(pSubscriber.publicIP));
   } else if (cmd.compareTo("meta") == 0 ) {
     updateDeviceName();
   }

   //System.dfu();
   //System.enterSafeMode();
   //System.reset();

   return 0;
 }


void system_sleep_handler() {
  Serial.println("entering sleep mode.....");
  delay(5000);  // need to delay in order to wait for PUBLISH to finsih
  //client.disconnect();

  delay(100);
  // PIN + TIME, either or but the PIN is not configured on MPR application
 //System.sleep(A7,RISING,SLEEP_NETWORK_STANDBY,SLEEP_LENGTH);

 Serial.println("waking up....");

 //client.connect(clientURL,80);

 notify_sleep_status();

}

 void setup() {
   pinMode(D7,OUTPUT);

   Serial.begin(115200);
   Serial1.begin(9600);

   pSubscriber.startSubscriber();
   Particle.publish("spark/device/name");
   Particle.publish("spark/device/ip");
   Particle.function("LED_BLUE",led2blue);
   Particle.function("SYSTEM_CTRL",systemCtrlHandler);

   Particle.function("CMD",cloudCMD);
   Particle.function("MSGFWD",cloudMsgFwd);
   Particle.function("SYSPRT", cloudGenericRouter);

   client.onMessage(socketMessageHandler);
 	 client.connect(clientURL,80);
   lastPing = millis();

   // notify Particle startup
   notify_sleep_status();


   State = RUNNING;
   // Start serial timer
   serial_handler.start();

 }

 void loop() {
   switch (State) {
     case (RUNNING):
       // update watchdog
       wd.checkin();

       // check WEBSOCKET
       client.monitor();

       if (millis() - lastPing > PING_TIMEOUT) {
         Serial.println("reconnecting....");
         client.disconnect();
         client.connect(clientURL,80);
         lastPing = millis();
       }

       // simple sync time,
       if (millis() - lastSync > ONE_DAY_MILLIS) {
           // Sync updated time from cloud
           Particle.syncTime();
           // update LAT,LNG location
           // removed for data usage
           //findLocation();
           lastSync = millis();
       }

       if (timestampUpdateFlag) {
         // update time in other hardware
         cloudCMD(String("TIMESYNC"));
         //String toSend;
         TSjson.eventJson2Send = "{\"event\":{\"id\":\"update/mpr/timestamp\"}}";
         //publishJSON();
         push2Heroku(TSjson.eventJson2Send );
         clearFields();
         timestampUpdateFlag = false;
       }

       break;
     case (TO_RESET):
       System.reset();
       break;
     case (TO_DFU):
       System.dfu();
       break;
     case (TO_SAFEMODE):
       System.enterSafeMode();
       break;
     case (TO_SLEEP):
       system_sleep_handler();
       State = RUNNING;
       break;
     case (TO_HEROKU):
       //Particle.publish("/RELAY","MESSAGE");
       push2Heroku(TSjson.fullMsg2Send);
       if (client.connected()) {
         //push2Heroku(TSjson.fullMsg2Send);
       }


       //if (compareTS(TSjson.msg[LPR_TIMESTAMP_IDX])) {
       //if (compareTS(TSjson.testArray[LPR_TIMESTAMP_IDX])) {
       if (compareTS(TSjson.tHolder)){
         Serial.println("timestamp offset found....event queue submitted");
         timestampUpdateFlag = true;
       }

       clearFields();
       TSjson.fullMsg2Send = "";
       //State = RUNNING;
       State = RUNNING;
       break;
     default:
       break;
   }
   /*
   // update watchdog
   wd.checkin();

   // check WEBSOCKET
   client.monitor();

   if (millis() - lastPing > PING_TIMEOUT) {
     Serial.println("reconnecting....");
     client.disconnect();
     client.connect(clientURL,80);
     lastPing = millis();
   }
   */
 }

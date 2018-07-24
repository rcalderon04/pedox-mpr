/*
 * Project websocket
 * Description:
 * Author:
 * Date:
 */

#include "WebSocketsClient.h"


char clientURL[] = "blooming-harbor-89565.herokuapp.com";

WebSocketsClient webSocket;

void webSocketEvent(WStype_t type, uint8_t* payload, size_t length)
{
	switch (type)
	{
	case WStype_DISCONNECTED:
		Serial.printlnf("[WSc] Disconnected!");
		break;
	case WStype_CONNECTED:
		Serial.printlnf("[WSc] Connected to URL: %s", payload);
		webSocket.sendTXT("Connected\r\n");
		break;
	case WStype_TEXT:
		Serial.printlnf("[WSc] get text: %s", payload);
		break;
	case WStype_BIN:
		Serial.printlnf("[WSc] get binary length: %u", length);
		break;
	}
}


// setup() runs once, when the device is first turned on.
void setup() {
  // Put initialization like pinMode and begin functions here.
  Serial.begin(9600);

	webSocket.begin("192.168.1.153", 80, "clientURL");
	webSocket.onEvent(webSocketEvent);
}

// loop() runs over and over again, as quickly as it can execute.
void loop() {
  // The core of your code will likely live here.
webSocket.sendTXT("Hello world!");
delay(500);
webSocket.loop();
}

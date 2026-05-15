/*****
 * Subscriber for DCF77 MQTT server
 * 
 * by Oberoner 05/2026
 */
#include "Arduino.h"
#include <WiFi.h>
#include <SmartDebug.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <RTClib.h>
#include "ClockDisplay.h"

// Constants
const char* ssid = "Ubiquiti6545A-UAP";
const char* pass = "GF615M-P33";

// Add your MQTT Broker IP address, example:
//const char* mqtt_server = "192.168.1.144";
const char* mqtt_server = "192.168.178.81";
//const char* clientId = "ESP32Max";

// Define MAX7219 display pins
const uint8_t DIN_PIN = 21;
const uint8_t CS_PIN = 22;
const uint8_t CLK_PIN = 23;

// Variables
uint32_t lastUpdateTime = 0;
bool blink = false;
int currentTime;
String clientId;

// Define random client id
//String clientId = "arduino-" + String(random(0xffff), HEX);


// Objects
WiFiClient wifiClient;
PubSubClient client(wifiClient);
RTC_Millis rtc;
ClockDisplayClass clockDisplay;

void setup_wifi();
void reconnect();
void callback(char* topic, byte* message, unsigned int length);

void setup() 
{
    DEBUG_BEGIN(115200);

    // Setup and connect WiFi
    setup_wifi();

    // Generate a random MQTT client id
    clientId = "ESP32-" + String(random(0xffff), HEX);

    client.setServer(mqtt_server, 1883);
    client.setCallback(callback);

    rtc.adjust(DateTime(2000, 1, 1, 0, 0, 0));

    // Init the clock display 
    clockDisplay.init(DIN_PIN, CS_PIN, CLK_PIN);
}


void loop() 
{
    if (!client.connected()) {
        reconnect();
    }
    client.loop();

    long nowMillis = millis();
    if(nowMillis - lastUpdateTime >= 1000)
    {
        lastUpdateTime = nowMillis;

        static DateTime now = rtc.now();
        now = rtc.now();

        clockDisplay.printTime(now.hour(), now.minute());
    }
}


void setup_wifi() 
{
    delay(10);
    // We start by connecting to a WiFi network
    DEBUG_PRINTLN();
    DEBUG_PRINT("Connecting to ");
    DEBUG_PRINTLN(ssid);

    WiFi.begin(ssid, pass);

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        DEBUG_PRINT(".");
    }

    DEBUG_PRINTLN("");
    DEBUG_PRINTLN("WiFi connected");
    DEBUG_PRINTLN("IP address: ");
    DEBUG_PRINTLN(WiFi.localIP());
}

void reconnect() 
{
    // Loop until we're reconnected
    while (!client.connected()) {
        DEBUG_PRINT("Attempting MQTT connection...");
        // Attempt to connect
        if (client.connect(clientId.c_str()))
        {
            DEBUG_PRINTLN("connected");
            // Subscribe
            client.subscribe("dcf77/data");
        } else 
        {
            DEBUG_PRINT("failed, rc=");
            DEBUG_PRINT(client.state());
            DEBUG_PRINTLN(" try again in 5 seconds");
            // Wait 5 seconds before retrying
            delay(5000);
        }
    }
}


/*****
 * Handle received data from the subscripted token
 */
void callback(char* topic, byte* message, unsigned int length) 
{
    DEBUG_PRINT("Message arrived on topic: ");
    DEBUG_PRINT(topic);
    DEBUG_PRINT(". Message: ");
    String messageTemp;
    
    for (int i = 0; i < length; i++) 
    {
        DEBUG_PRINT((char)message[i]);
        messageTemp += (char)message[i];
    }
    DEBUG_PRINTLN();

    // JSON parsen
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, messageTemp);

    if(!error)
    {
        // Adjust RTC settings with new values received from MQTT server
        rtc.adjust(DateTime(uint8_t(doc["Year"]) + 2000, doc["Month"], doc["DayOfWeek"], doc["Hour"], doc["Minute"], 0));
    }
    else
    {
        DEBUG_PRINTLN("Error by JSON deserialization");
    }

}
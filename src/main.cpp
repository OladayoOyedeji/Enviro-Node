#include <Arduino.h>
#include <DHT.h>
#include <WiFi.h>
#include <PubSubClient.h>

#ifndef WOKWI
#include <Wire.h>
#include "Adafruit_SGP30.h"
Adafruit_SGP30 sgp;
#endif

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const char * WIFI_SSID = "Wokwi-GUEST";
const char * WIFI_PASSWORD = "";

const char * MQTT_BROKER = "broker.hivemq.com";
const int    MQTT_PORT   = 1883;
const char * MQTT_TOPIC = "enviro/data";
// const char * MQTT_TOPIC_TEMP = "enviro/temperature";
// const char * MQTT_TOPIC_HUMIDITY = "enviro/humidity";
// const char * MQTT_TOPIC_VOC = "enviro/voc";

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

void connectWiFi()
{
    Serial.print("Connecting to WiFi");
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
    while(WiFi.status() != WL_CONNECTED)
    {
        delay(500);
        Serial.print(".");
    }
    Serial.println();
    Serial.print("Connected! IP: ");
    Serial.println(WiFi.localIP());
}

void connectMQTT()
{
    mqtt.setServer(MQTT_BROKER, MQTT_PORT);
    Serial.print("Connecting to MQTT");
    while (!mqtt.connected())
    {
        String clientId = "enviro-node-" + String(random(0xffff), HEX);
        if (mqtt.connect(clientId.c_str()))
        {
            Serial.println(" connected!");
        }
        else
        {
            Serial.print(".");
            delay(1000);
        }
        
    }
}

void setup()
{
    Serial.begin(112500);
    Serial.println("begin");
    dht.begin();

#ifndef WOKWI
    Wire.begin();
    if (!sgp.begin())
    {
        Serial.println("SGP30 not found!");
        while (1);
    }
    Serial.println("SGP30 found!");
#endif
    
    connectWiFi();
    connectMQTT();
}

void loop()
{
    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi lost, reconnecting..");
        connectWiFi();
    }

    if (!mqtt.connected())
    {
        connectMQTT();
    }
    mqtt.loop();

#ifdef WOKWI
    uint16_t tvoc = 125;
#else
    sgp.IAQmeasure();
    uint16_t tvoc = sgp.TVOC;
#endif
    
    String temp = String(dht.readTemperature(), 2);
    String humidity = String(dht.readHumidity(), 1);
    String vocStr = String(tvoc);

    String payload = "{";
    payload += "\"temperature\":" + temp + ",";
    payload += "\"humidity\":" + humidity + ",";
    payload += "\"voc\":" + vocStr;
    payload += "}";
    
    mqtt.publish(MQTT_TOPIC, payload.c_str());

    Serial.println(payload);
    Serial.println("Published to MQTT");
    Serial.println("---");
    
    delay(2000);
}

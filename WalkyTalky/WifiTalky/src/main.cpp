#include <Arduino.h>

#include "BleBridge.h"
#include "WifiLink.h"
#include "Config.h"

BleBridge ble;
WifiLink wifi;

void setup() {
    Serial.begin(115200);
    delay(1000);

#if NODE_A
    Serial.println("Starter som Nano A");
#else
    Serial.println("Starter som Nano B");
#endif

    wifi.begin();
    ble.begin();

    Serial.println("System klart");
}

void loop() {
    ble.update();
    wifi.update();

    if (ble.hasMessageFromPhone()) {
        Message message = ble.readMessageFromPhone();

        Serial.print("Videresender fra telefon til WiFi: ");
        Serial.println(message.text());

        wifi.sendMessage(message);
    }

    if (wifi.hasMessageFromPeer()) {
        Message message = wifi.readMessageFromPeer();

        Serial.print("Videresender fra WiFi til telefon: ");
        Serial.println(message.text());

        ble.sendMessageToPhone(message);
    }

    delay(10);
}
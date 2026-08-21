#include "WifiLink.h"

#include <WiFi.h>
#include "Config.h"

void WifiLink::begin() {
#if NODE_A
    WiFi.mode(WIFI_AP);
    WiFi.softAP(WIFI_NAME, WIFI_PASS);

    Serial.println("Nano A lager WiFi-nettverk");
    Serial.print("SSID: ");
    Serial.println(WIFI_NAME);
    Serial.print("AP IP: ");
    Serial.println(WiFi.softAPIP());

#else
    WiFi.mode(WIFI_STA);
    WiFi.begin(WIFI_NAME, WIFI_PASS);

    Serial.print("Nano B kobler til WiFi");

    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println();
    Serial.print("Nano B IP: ");
    Serial.println(WiFi.localIP());

    peerIP = IPAddress(192, 168, 4, 1);
    peerKnown = true;

    Serial.print("Nano B antar at Nano A er: ");
    Serial.println(peerIP);
#endif

    udp.begin(UDP_PORT);

    Serial.print("UDP startet på port ");
    Serial.println(UDP_PORT);
}

void WifiLink::update() {
    handleIncomingPacket();
    sendHelloIfNeeded();
}

bool WifiLink::sendMessage(const Message& message) {
    if (message.isEmpty()) {
        return false;
    }

    if (!peerKnown) {
        Serial.println("Kan ikke sende: kjenner ikke IP-en til andre Nano ennå");
        return false;
    }

    String wire = message.toWire();

    udp.beginPacket(peerIP, UDP_PORT);
    udp.print(wire);
    int result = udp.endPacket();

    Serial.print("Sendt over WiFi: ");
    Serial.println(wire);

    return result == 1;
}

bool WifiLink::hasMessageFromPeer() const {
    return newMessageFromPeer;
}

Message WifiLink::readMessageFromPeer() {
    newMessageFromPeer = false;
    return incomingFromPeer;
}

bool WifiLink::hasPeer() const {
    return peerKnown;
}

void WifiLink::handleIncomingPacket() {
    int packetSize = udp.parsePacket();

    if (packetSize <= 0) {
        return;
    }

    peerIP = udp.remoteIP();
    peerKnown = true;

    char buffer[MAX_PACKET_SIZE + 1];

    int len = udp.read(buffer, MAX_PACKET_SIZE);

    if (len <= 0) {
        return;
    }

    buffer[len] = '\0';

    String raw = String(buffer);

    if (raw == "HELLO") {
        Serial.print("Fikk HELLO fra: ");
        Serial.println(peerIP);
        return;
    }

    incomingFromPeer = Message::fromWire(raw);
    newMessageFromPeer = true;

    Serial.print("Fra andre Nano: ");
    Serial.println(raw);
}

void WifiLink::sendHelloIfNeeded() {
#if NODE_A == 0
    if (millis() - lastHelloTime < 2000) {
        return;
    }

    lastHelloTime = millis();

    IPAddress nanoAIP(192, 168, 4, 1);

    udp.beginPacket(nanoAIP, UDP_PORT);
    udp.print("HELLO");
    udp.endPacket();
#endif
}
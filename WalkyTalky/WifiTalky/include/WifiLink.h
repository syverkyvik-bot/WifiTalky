#pragma once

#include <Arduino.h>
#include <WiFiUdp.h>
#include "Message.h"

class WifiLink {
public:
    void begin();
    void update();

    bool sendMessage(const Message& message);

    bool hasMessageFromPeer() const;
    Message readMessageFromPeer();

    bool hasPeer() const;

private:
    WiFiUDP udp;

    IPAddress peerIP;
    bool peerKnown = false;

    Message incomingFromPeer;
    bool newMessageFromPeer = false;

    unsigned long lastHelloTime = 0;

    void handleIncomingPacket();
    void sendHelloIfNeeded();
};
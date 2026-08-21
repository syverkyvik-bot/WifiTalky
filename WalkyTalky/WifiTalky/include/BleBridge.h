#pragma once

#include <Arduino.h>
#include "Message.h"

class BleBridge {
public:
    void begin();
    void update();

    bool hasMessageFromPhone() const;
    Message readMessageFromPhone();

    void sendMessageToPhone(const Message& message);

    void onPhoneWrite(const String& text);
    void onPhoneConnected(const String& address);
    void onPhoneDisconnected(const String& address);

private:
    Message incomingFromPhone;
    bool newMessageFromPhone = false;
    bool phoneConnected = false;
};
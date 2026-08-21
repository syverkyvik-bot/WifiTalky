#include "BleBridge.h"

#include <ArduinoBLE.h>
#include "Config.h"

static BleBridge* activeBridge = nullptr;

static BLEService chatService(CHAT_SERVICE_UUID);

static BLEStringCharacteristic phoneRx(
    PHONE_RX_UUID,
    BLEWrite,
    MAX_MESSAGE_LENGTH
);

static BLEStringCharacteristic phoneTx(
    PHONE_TX_UUID,
    BLERead | BLENotify,
    MAX_MESSAGE_LENGTH
);

static void bleConnectHandler(BLEDevice central) {
    if (activeBridge != nullptr) {
        activeBridge->onPhoneConnected(central.address());
    }
}

static void bleDisconnectHandler(BLEDevice central) {
    if (activeBridge != nullptr) {
        activeBridge->onPhoneDisconnected(central.address());
    }
}

static void phoneWriteHandler(BLEDevice central, BLECharacteristic characteristic) {
    if (activeBridge != nullptr) {
        activeBridge->onPhoneWrite(phoneRx.value());
    }
}

void BleBridge::begin() {
    activeBridge = this;

    if (!BLE.begin()) {
        Serial.println("Kunne ikke starte BLE");
        while (true) {
            delay(1000);
        }
    }

    BLE.setLocalName(BLE_NAME);
    BLE.setDeviceName(BLE_NAME);

    BLE.setAdvertisedService(chatService);

    chatService.addCharacteristic(phoneRx);
    chatService.addCharacteristic(phoneTx);

    BLE.addService(chatService);

    BLE.setEventHandler(BLEConnected, bleConnectHandler);
    BLE.setEventHandler(BLEDisconnected, bleDisconnectHandler);

    phoneRx.setEventHandler(BLEWritten, phoneWriteHandler);

    phoneTx.writeValue("");

    BLE.advertise();

    Serial.print("BLE startet som: ");
    Serial.println(BLE_NAME);
}

void BleBridge::update() {
    BLE.poll();
}

bool BleBridge::hasMessageFromPhone() const {
    return newMessageFromPhone;
}

Message BleBridge::readMessageFromPhone() {
    newMessageFromPhone = false;
    return incomingFromPhone;
}

void BleBridge::sendMessageToPhone(const Message& message) {
    if (message.isEmpty()) {
        return;
    }

    phoneTx.writeValue(message.text());

    Serial.print("Sendt til telefon: ");
    Serial.println(message.text());
}

void BleBridge::onPhoneWrite(const String& text) {
    incomingFromPhone = Message(text);
    newMessageFromPhone = true;

    Serial.print("Fra telefon: ");
    Serial.println(text);
}

void BleBridge::onPhoneConnected(const String& address) {
    phoneConnected = true;

    Serial.print("Telefon koblet til: ");
    Serial.println(address);
}

void BleBridge::onPhoneDisconnected(const String& address) {
    phoneConnected = false;

    Serial.print("Telefon frakoblet: ");
    Serial.println(address);
}
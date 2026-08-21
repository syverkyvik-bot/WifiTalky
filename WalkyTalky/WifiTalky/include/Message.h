#pragma once

#include <Arduino.h>

class Message {
public:
    Message();
    explicit Message(const String& text);

    String text() const;
    String toWire() const;

    bool isEmpty() const;

    static Message fromWire(const String& raw);

private:
    String text_;
};
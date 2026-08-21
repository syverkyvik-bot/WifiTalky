#include "Message.h"
#include "Config.h"

Message::Message() : text_("") {}

Message::Message(const String& text) : text_(text) {
    if (text_.length() > MAX_MESSAGE_LENGTH) {
        text_.remove(MAX_MESSAGE_LENGTH);
    }
}

String Message::text() const {
    return text_;
}

String Message::toWire() const {
    return text_;
}

bool Message::isEmpty() const {
    return text_.length() == 0;
}

Message Message::fromWire(const String& raw) {
    return Message(raw);
}
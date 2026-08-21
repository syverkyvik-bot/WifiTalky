#pragma once

#ifndef NODE_A
#define NODE_A 1
#endif

constexpr const char* WIFI_NAME = "NanoLink";
constexpr const char* WIFI_PASS = "12345678";

constexpr int UDP_PORT = 4210;
constexpr int MAX_MESSAGE_LENGTH = 80;
constexpr int MAX_PACKET_SIZE = 120;

constexpr const char* CHAT_SERVICE_UUID =
    "19B10000-E8F2-537E-4F6C-D104768A1214";

constexpr const char* PHONE_RX_UUID =
    "19B10001-E8F2-537E-4F6C-D104768A1214";

constexpr const char* PHONE_TX_UUID =
    "19B10002-E8F2-537E-4F6C-D104768A1214";

#if NODE_A
constexpr const char* BLE_NAME = "NanoChat_A";
#else
constexpr const char* BLE_NAME = "NanoChat_B";
#endif
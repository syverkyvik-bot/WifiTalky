# WifiTalky

WifiTalky lets two Bluetooth Low Energy (BLE) devices exchange short text messages through a pair of Arduino Nano ESP32 boards. Each device connects to a nearby Nano over BLE. The boards forward messages to each other over Wi-Fi using UDP. Nano A creates the Wi-Fi network, so the link works without a router or internet connection.

## Flash the boards

You need two Arduino Nano ESP32 boards, a USB data cable, and PlatformIO. From the repository root, open the [firmware project](WalkyTalky/WifiTalky) in your terminal:

```sh
cd WalkyTalky/WifiTalky
```

1. Connect the first board by USB and run `pio run -e nano_a -t upload`. This board creates the `NanoLink` Wi-Fi network and advertises as `NanoChat_A` over BLE.
2. Swap in the second board and run `pio run -e nano_b -t upload`. This board joins `NanoLink` and then advertises as `NanoChat_B`.
3. Power both boards. To check that they can reach each other, open Nano A’s serial monitor at 115200 baud and look for `Fikk HELLO fra:` followed by Nano B’s IP address.

## Send a test message

The [Python test client](WalkyTalky/testFraPc/pc_test.py) lets you try both ends of the link from one Bluetooth-enabled computer. With both boards in BLE range, open a terminal at the repository root and run the following commands in a Python 3.9+ environment:

```sh
python -m pip install bleak
python WalkyTalky/testFraPc/pc_test.py
```

At the prompt, type `a: hello`. The client writes `hello` to Nano A over BLE. Nano A forwards it over Wi-Fi, and the client prints `[Nano B] mottok: hello` when Nano B sends the BLE notification. Type `b: hello` to test the reverse direction or `q` to quit.

## Connect from a phone

Use a BLE client app on each phone and connect to the nearby board, either `NanoChat_A` or `NanoChat_B`. Open the chat service (`19B10000-E8F2-537E-4F6C-D104768A1214`) and use these characteristics:

| Action | Characteristic UUID |
| --- | --- |
| Subscribe to incoming text | `19B10002-E8F2-537E-4F6C-D104768A1214` |
| Write text to send | `19B10001-E8F2-537E-4F6C-D104768A1214` |

Keep messages within 80 bytes. The exact text `HELLO` is reserved for peer discovery. The Wi-Fi credentials, UDP port, and message length limit are defined in [Config.h](WalkyTalky/WifiTalky/include/Config.h).

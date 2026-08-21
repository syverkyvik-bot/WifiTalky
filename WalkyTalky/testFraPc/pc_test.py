import asyncio
from bleak import BleakScanner, BleakClient

SERVICE_UUID = "19B10000-E8F2-537E-4F6C-D104768A1214"
PHONE_RX_UUID = "19B10001-E8F2-537E-4F6C-D104768A1214"  # PC skriver hit
PHONE_TX_UUID = "19B10002-E8F2-537E-4F6C-D104768A1214"  # PC mottar notifications her


async def find_device_by_name(name: str):
    print(f"Søker etter {name}...")
    devices = await BleakScanner.discover(timeout=8.0)

    for device in devices:
        if device.name == name:
            print(f"Fant {name}: {device.address}")
            return device

    raise RuntimeError(f"Fant ikke {name}")


def make_notification_handler(label: str):
    def handler(sender, data: bytearray):
        try:
            message = data.decode("utf-8")
        except UnicodeDecodeError:
            message = str(data)

        print(f"\n[{label}] mottok: {message}")
        print("> ", end="", flush=True)

    return handler


async def main():
    nano_a = await find_device_by_name("NanoChat_A")
    nano_b = await find_device_by_name("NanoChat_B")

    async with BleakClient(nano_a.address) as client_a, BleakClient(nano_b.address) as client_b:
        print("Koblet til begge Nanoene.")

        await client_a.start_notify(PHONE_TX_UUID, make_notification_handler("Nano A"))
        await client_b.start_notify(PHONE_TX_UUID, make_notification_handler("Nano B"))

        print()
        print("Skriv meldinger slik:")
        print("  a: hei til Nano A")
        print("  b: hei til Nano B")
        print("  q  for å avslutte")
        print()

        while True:
            text = await asyncio.to_thread(input, "> ")

            if text.lower() == "q":
                break

            if text.lower().startswith("a:"):
                msg = text[2:].strip()
                await client_a.write_gatt_char(PHONE_RX_UUID, msg.encode("utf-8"))
                print(f"Sendte til Nano A: {msg}")

            elif text.lower().startswith("b:"):
                msg = text[2:].strip()
                await client_b.write_gatt_char(PHONE_RX_UUID, msg.encode("utf-8"))
                print(f"Sendte til Nano B: {msg}")

            else:
                print("Bruk formatet 'a: melding' eller 'b: melding'.")

        await client_a.stop_notify(PHONE_TX_UUID)
        await client_b.stop_notify(PHONE_TX_UUID)


if __name__ == "__main__":
    asyncio.run(main())
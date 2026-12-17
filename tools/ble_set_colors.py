#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
# Copyright (C) 2026 Theannor
"""Farbpalette und Lichtmodus von led_signal_basis per Bluetooth LE lesen oder setzen.

Beispiele:
    python tools/ble_set_colors.py "LED Signal" ff0000 00ff00   # setzen
    python tools/ble_set_colors.py "LED Signal"                 # lesen
    python tools/ble_set_colors.py "LED Signal" --clear         # zufällige Farbtöne
    python tools/ble_set_colors.py "LED Signal" --mode snow     # Lichtmodus setzen

Eine neue Palette schaltet den Lichtmodus zurück auf Signal; mit Farben und
--mode zusammen wird daher erst die Palette, dann der Lichtmodus geschrieben.

Braucht bleak: pip install bleak
"""
import argparse
import asyncio
import sys

from bleak import BleakClient, BleakScanner

PALETTE_CHR_UUID = "e5e16445-2813-4387-904d-6624f8aa0f03"
MODE_CHR_UUID = "6504e676-fbfc-4052-9840-e1af0f75dc9e"
# Namen wie bei /api/mode
MODES = ["signal", "candle", "stars", "string", "fade", "snow", "ember", "rocket"]
PALETTE_MAX = 16
SCAN_TIMEOUT_S = 10.0


def parse_color(text: str) -> bytes:
    """'#ff8000' oder 'ff8000' -> b'\\xff\\x80\\x00'"""
    value = text.removeprefix("#")
    if len(value) != 6:
        raise argparse.ArgumentTypeError(f"Farbe {text!r}: 6 Hex-Ziffern erwartet")
    try:
        return bytes.fromhex(value)
    except ValueError:
        raise argparse.ArgumentTypeError(f"Farbe {text!r}: keine Hex-Zahl") from None


def format_palette(data: bytes) -> str:
    if not data:
        return "(leer: zufällige Farbtöne)"
    return " ".join("#" + data[i:i + 3].hex() for i in range(0, len(data), 3))


async def run(name: str, colors: list[bytes], clear: bool, mode: str | None) -> int:
    device = await BleakScanner.find_device_by_name(name, timeout=SCAN_TIMEOUT_S)
    if device is None:
        print(f"Gerät {name!r} nicht gefunden", file=sys.stderr)
        return 1
    async with BleakClient(device) as client:
        # Ältere Firmware kennt die Characteristic für den Lichtmodus noch nicht
        has_mode = client.services.get_characteristic(MODE_CHR_UUID) is not None
        if mode is not None and not has_mode:
            print("Gerät kennt keinen Lichtmodus (Firmware zu alt)", file=sys.stderr)
            return 1
        if colors or clear:
            # Mit Antwort schreiben, damit Fehler (falsche Länge) gemeldet werden
            await client.write_gatt_char(PALETTE_CHR_UUID, b"".join(colors), response=True)
        if mode is not None:
            await client.write_gatt_char(MODE_CHR_UUID, mode.encode("ascii"), response=True)
        data = await client.read_gatt_char(PALETTE_CHR_UUID)
        print(format_palette(bytes(data)))
        if has_mode:
            current = await client.read_gatt_char(MODE_CHR_UUID)
            print(f"Lichtmodus: {bytes(current).decode('ascii', errors='replace')}")
    return 0


def main() -> int:
    parser = argparse.ArgumentParser(description=__doc__,
                                     formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("name", help="Bluetooth-Gerätename (Standard: LED Signal)")
    parser.add_argument("colors", nargs="*", type=parse_color, help="Farben als rrggbb")
    parser.add_argument("--clear", action="store_true", help="leere Palette setzen")
    parser.add_argument("--mode", choices=MODES,
                        help="Lichtmodus setzen (nicht gespeichert; signal = Funkeln mit der Palette)")
    args = parser.parse_args()
    if len(args.colors) > PALETTE_MAX:
        parser.error(f"höchstens {PALETTE_MAX} Farben")
    if args.clear and args.colors:
        parser.error("--clear und Farben zusammen geht nicht")
    return asyncio.run(run(args.name, args.colors, args.clear, args.mode))


if __name__ == "__main__":
    sys.exit(main())

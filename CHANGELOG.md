# Changelog

## 1.0.1 - 2026-12-07

- Read the flash lookup table directly, removing the incorrectly flash-qualified pointer on AVR.
- Use explicit 32-bit arithmetic for the existing integer approximation; preserve all 256 outputs.
- Add beginner serial examples, a non-blocking LED fade, exhaustive native tests, and Arduino CI.
- Add PlatformIO metadata, English documentation, wiring, and reproducible plots from the real library.
- Keep both public static methods and the fixed gamma 2.8 table unchanged.

## 1.0.0

- Original integer and table-based 8-bit gamma correction.

# Results

Measured results per milestone. Nothing here has run on real hardware yet.

## Milestone 1: skeleton (2027-01-02)

Zephyr 4.5.1, Arm GNU Toolchain 16.2.Rel1, default size optimization.

| Target | Flash (text + data) | Static RAM (data + bss) | RAM available |
| --- | --- | --- | --- |
| `blackpill_f411ce` (USB shell, flash driver) | 102,004 B | 27,399 B | 128 KB |
| `nucleo_f303k8` (no shell) | 18,880 B | 6,874 B | 12 KB |
| `nucleo_f411re` | 60,668 B | 16,835 B | 128 KB |
| `nucleo_h723zg` | 64,272 B | 33,319 B | 320 KB |
| `nucleo_h723zg`, `tools/hil-host` | 20,848 B | 21,019 B | 320 KB |

On `native_sim/native/64`, 500 Hz sampling serviced 1000 ticks in the first 2 s with 0 overruns. Simulated time does not measure jitter or CPU load; those need hardware.

Still to do for this milestone on a Black Pill:

- [ ] LED heartbeat
- [ ] USB shell responds
- [ ] `rfc flash` reads the JEDEC ID
- [ ] `rfc status` shows 500 Hz with no overruns

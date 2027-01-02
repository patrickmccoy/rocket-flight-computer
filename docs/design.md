# Design notes

Decisions made while building, beyond the plan in [PROJECT.md](PROJECT.md).

## Code structure

- `lib/` is hardware-free C. `zephyr/module.yml` exposes it, and `include/rfc/`, to the application, tests and external modules alike.
- `include/rfc/channels.h` is the public interface: zbus channels and message types. Observers attach with `ZBUS_CHAN_ADD_OBS()`, so adding one does not change this repository.
- Channel messages use SI units and 64-bit microsecond timestamps. They are not the on-flash format, which milestone 3 defines.

## Timing

- The kernel tick is 100 µs on every target. `native_sim` defaults to 10 ms, which silently turned 500 Hz sampling into 100 Hz. A build assertion now requires the sample rate to divide the tick rate.
- Sampling counts missed periods as overruns; `rfc status` shows them.

## Logger

- zbus subscribers are told that a channel changed but can miss values under load. Raw samples will need a lossless queue (milestone 3).
- CRC is CRC-16/CCITT-FALSE. Firmware and Python tools are tested with the same vectors, and a Python test compares record types with the C header.

## Open items

| Item | Milestone |
| --- | --- |
| ADXL375 driver: none in Zephyr 4.5.1 | 2 |
| Confirm the LSM6DSOX works with the `st,lsm6dso` driver, and add `hal_st` to `west.yml` | 2 |
| F303K8 pre-launch buffer does not fit as first planned, see PROJECT.md §6 | 3 |
| USB uses Zephyr's shared test vendor/product ID; get our own before distributing boards | Before release |
| Move to Zephyr 4.6 LTS, planned for April 2027 | After its release |

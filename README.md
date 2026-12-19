# Hardware-in-the-Loop Test Station

A bench setup for testing ESP32 firmware with real electrical inputs and measured outputs. The goal is to repeat the same test after a firmware change and compare the response.

**Status:** Initial project layout. Firmware, wiring and automated tests are still to be added.

## Hardware

| Board | Role |
| --- | --- |
| ESP32 | Device under test (DUT). Runs the firmware being evaluated. |
| Raspberry Pi Pico W | Proposed station controller. Selects tests and reports results to the host. |
| STM32 | Proposed timing controller. Generates input signals and timestamps output transitions. |

The two station roles are provisional. The STM32 model and pin assignments are still open.

## Repository layout

| Path | Purpose |
| --- | --- |
| `firmware/pico_w/` | Pico W station firmware |
| `firmware/stm32/` | STM32 stimulus generation and measurement |
| `firmware/esp32/` | ESP32 reference firmware for validating the station |
| `host/` | Computer-side scripts for running tests and collecting results |
| `tests/` | Test cases and acceptance criteria |
| `hardware/` | Wiring, pin assignments and schematics |
| `docs/` | Setup instructions and communication protocol |

## First milestone

Start with the [GPIO response test](tests/gpio-response.md). Use a known ESP32 input-to-output behavior to check that the station can detect a correct transition, a late response and a missing response. Record the board models and [signal assignments](hardware/pin-map.md) before implementing the test.

Keep raw captures in `results/` locally. Include the firmware revision, test case, expected response, measured response and verdict in each run.

# C4002 in an Everything Presence One

ESPHome configs to run the
[Everything Presence One](https://github.com/everythingsmarthome/everything-presence-one)
(EP1) with a DFRobot C4002 (SEN0691) mmWave sensor instead of the SEN0609.

The C4002 has the same pin order as the SEN0609 (VIN, GND, RX, TX, OUT), so it goes
in the same header. The other EP1 sensors keep working as in the stock firmware.

## Entities

These replace the SEN0609 ones:

- mmWave occupancy (from the OUT pin)
- Presence distance, movement distance, movement speed and target status
- Minimum and maximum distance, off latency
- OUT mode: `Mode_1` motion only, `Mode_2` presence only, `Mode_3` both
- LED switches, environment calibration, factory reset

## Requirements

- An EP1 rev 1.6
- A C4002 (SEN0691)
- ESPHome 2026.12 or newer

## Setup

1. Turn the power off and swap the sensor. Check the pin labels before you power up.
2. Copy [`example.yaml`](example.yaml) to your ESPHome folder.
3. Pick the config for your board:

   | Config | Bluetooth proxy | CO2 module |
   | --- | --- | --- |
   | `everything-presence-one-c4002-rev1.6.yaml` | no | no |
   | `everything-presence-one-c4002-ble-rev1.6.yaml` | yes | no |
   | `everything-presence-one-c4002-ble-co2-rev1.6.yaml` | yes | yes |

4. Set your Wi-Fi details and add your own `api` encryption key and `ota` password.
5. Flash it.
6. Set `mmWave OUT Mode` to `Mode_3` for normal occupancy use.
7. Leave the room and turn on `mmWave Environment Calibration`.

The EP1 base config is pinned to one commit. The EP1 firmware update entity never
finds an update with this sensor, so update through ESPHome.

## The component

`components/dfrobot_c4002` is DFRobot's ESPHome component from
[cdjq/esphome](https://github.com/cdjq/esphome) at commit `630396f`, with these changes:

- Replies are matched to the request, so sensor notifications are no longer read as replies.
- The detection range is read back after writing, and changing one limit keeps the other.
- LED and OUT mode settings are restored at boot.
- Frame lengths are checked, and reading resyncs on the frame header.

You can use it without an EP1 too. [`c4002.yaml`](c4002.yaml) shows the options.

## License

GPLv3, see [`LICENSE`](LICENSE). The C4002 component is by DFRobot. In ESPHome its
C++ code is GPLv3 and its Python code is
[MIT](https://github.com/esphome/esphome/blob/dev/LICENSE).

# PulSar lighting power calibration

The raw data is stored in `Lighting_PowerProfile_Calibration.json`. Run the
interactive Python script alongside it, then commit the updated data after a
bench test. No automatic Git commits or pushes are performed by the script.

## Install and run

```powershell
python -m pip install "paho-mqtt>=2"
python power_calibration_mqtt.py
```

The default device is `testbed__lgt__hub75__icicles` and the default session
is the initial P2.5 128x64 panel measurement. Enter the MQTT broker when
prompted, edit the configuration at the top, or pass `--broker HOST` and
`--device NAME`. The exact command topic is `<device>/set/python`.

Before starting, use the **full-panel** device build and verify that Segment0
covers the full physical panel (or entire test sample), that no other segments
or playlists are active, and that the supply and current limit are appropriate.
Record any current limiting, gamma settings, measurement boundary and actual IC
markings in the session metadata. The script does not disable protection or
change bus geometry.

Each test waits for Enter before sending a command, then waits for a reading.
Enter a value in mA (e.g. `850` or `850mA`), amps (`0.850A`), or append a
measured voltage (`0.850A,5.02`). A missing voltage is saved as null.
Press Enter to skip the reading, r to resend the test, or q to stop. Values
are appended to the selected session immediately, preserving prior rows.
On exit, black/zero brightness is sent as a best-effort cleanup. Always
verify the physical colour before recording a measurement, and confirm the
panel is dark on exit; MQTT PUBACK is not proof that the ESP32 applied a command.

The RGB test sequence starts with black at 0% and at the maximum selected
brightness, then red, green, blue and RGB white at 10/25/50/75/100%.
RGBW sessions additionally test the independent W channel and all channels.
RGBWW requires deliberate CCT endpoint calibration and is not implemented here.

## Useful options

```powershell
python power_calibration_mqtt.py --dry-run
python power_calibration_mqtt.py --brightness 10 25 50 --max-brightness 50
python power_calibration_mqtt.py --resume
python power_calibration_mqtt.py --session ANOTHER_EXISTING_SESSION_ID --device OTHER_DEVICE
```

Use a separate session in the JSON when testing a different physical specimen,
LED type, supply voltage or firmware configuration. The existing session's
hardware profile determines its colour channels and test pixel count.
`--dry-run` prints all payloads without MQTT or file writes. `--resume`
skips colour/brightness combinations that already have a current reading in
that session; omit it to take repeat measurements.

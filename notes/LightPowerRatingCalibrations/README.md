# PulSar lighting power calibration

The master dataset is `Lighting_PowerProfile_Calibration.json`. The interactive
script reads it but never writes to it. It saves new readings separately to
`calibration_drafts/<session_id>_master_brightness.json`, awaiting manual review and import into
the master. No automatic merge, Git commit or push is performed.

The root `Brightness` command (0–100) updates actual bus brightness via
`CommandSet_Brt_255()`. The older root `BrightnessRGB` command only updated
stored brightness, so earlier draft readings may be invalid. Start again
with a new v2 draft; original v1 drafts remain untouched and cannot be resumed
with the corrected script.

## Install and run

```powershell
python -m pip install "paho-mqtt>=2"
python power_calibration_mqtt.py
```

The default device is `testbed__lgt__hub75__icicles` and the default session
is the initial P2.5 128x64 panel measurement. Enter the MQTT broker when
prompted, set `MQTT_BROKER = "your-broker-ip"` at the top of the script,
or pass `--broker HOST` and `--device NAME`. The exact command topic is
`<device>/set/python`.

Before starting, use the **full-panel** device build and verify that Segment0
covers the full physical panel (or entire test sample), that no other segments
or playlists are active, and that the supply and current limit are appropriate.
Record any current limiting, gamma settings, measurement boundary and actual IC
markings in the session metadata. The script does not disable protection or
change bus geometry.

Once confirmed at startup, each test publishes automatically, waits for
settling, then displays one short input prompt, for example (illustrative readings):

```text
[3/22] RED 10% - Enter current (A): 0.239
[4/22] RED 25% - Enter current (A): 0.781
```

A valid reading is saved immediately and advances to the next test. MQTT
payloads are hidden during normal runs; use `--dry-run` to inspect them.
Enter current in amps (e.g. `0.850` or `0.850A`), or append a measured
voltage (`0.850,5.02`). A missing voltage is saved as null. Explicit mA
inputs (`850mA`) also work. The draft stores current in `current_ma`. Readings
from earlier script versions entered as bare amps may have been stored as mA;
review those separately rather than applying automatic conversions.
Press Enter to skip the reading, r to resend the test, or q to stop. Values
are appended to the separate draft immediately, preserving prior draft rows.
The draft includes the session ID, hardware metadata, device name and raw
readings so that it can be reviewed and imported into the master later.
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
python power_calibration_mqtt.py --output my_test_draft.json
python power_calibration_mqtt.py --session ANOTHER_EXISTING_SESSION_ID --device OTHER_DEVICE
```

Use a separate session in the JSON when testing a different physical specimen,
LED type, supply voltage or firmware configuration. The existing session's
hardware profile determines its colour channels and test pixel count.
`--dry-run` prints all payloads without MQTT or file writes. `--resume`
skips colour/brightness combinations that already have a current reading in
the selected draft; omit it to take repeat measurements. The master is not
modified even when passing a custom output path; existing non-draft files
cannot be overwritten. Review the draft and explicitly merge accepted
observations into the master once the test is complete.

#!/usr/bin/env python3
"""Interactive PulSar power calibration. Install: python -m pip install paho-mqtt>=2."""
import argparse
from datetime import datetime
import json
import math
import os
from pathlib import Path
import tempfile
import threading
import time
import uuid

# Edit these defaults, or pass them on the command line.
MQTT_BROKER = "192.168.3.70"  # Enter your broker IP or hostname here, or leave blank to be prompted.
MQTT_PORT = 1883
DEVICE_NAME = "testbed__lgt__hub75__icicles"
SESSION_ID = "hub75_p25_2026-12-29_01"
DATASET = Path(__file__).with_name("Lighting_PowerProfile_Calibration.json")
DRAFTS_DIR = Path(__file__).with_name("calibration_drafts")
SETTLE_SECONDS = 2.0


def command_for(channels, brightness):
    """Palette 0 = SegColour0; Solid fills the entire existing segment."""
    rgbw = [channels.get(c, 0) for c in ("R", "G", "B", "W")]
    return {
        # Master brightness updates BusManager; BrightnessRGB only changes the stored value.
        "Brightness": brightness,
        "Segment0": {
            "ColourPalette": 0,
            "SegColour0": {
                "RGBWC": rgbw + [0],  # Fifth byte is CCT, not a second white channel.
            },
            "Effects": {
                "Function": "Solid", "ColourType": 4 if "W" in channels else 3,
                "Grouping": 1, "Spacing": 0,
                "Offset": 0, "Opacity": 255, "Speed": 255,
            },
        },
    }


def build_steps(channels, brightness_levels):
    # This raw colour command supports RGB and RGBW. RGBWW needs explicit CCT
    # endpoint tests and is deliberately not guessed.
    if set(channels or []) not in ({"R", "G", "B"}, {"R", "G", "B", "W"}):
        raise ValueError("Confirm RGB or RGBW channel type before running this script.")
    off = dict.fromkeys(channels, 0)
    yield "black", 0, off.copy()
    yield "black", 100, off.copy()  # Powered/refreshing black, rather than brightness zero.
    patterns = [
        ("red", {"R": 255}), ("green", {"G": 255}), ("blue", {"B": 255}),
        ("rgb_white", {"R": 255, "G": 255, "B": 255}),
    ]
    if "W" in channels:
        patterns += [("white_channel", {"W": 255}),
                     ("all_channels", dict.fromkeys(channels, 255))]
    for name, values in patterns:
        for level in brightness_levels:
            if level:
                yield name, level, {**off, **values}


def parse_reading(value):
    """Examples: 850, 0.850A, 850mA, 0.850A,5.02 (optional measured voltage)."""
    parts = [p.strip().lower() for p in value.split(",")]
    if len(parts) not in (1, 2) or not parts[0]:
        raise ValueError("Enter current, optionally followed by comma and measured voltage.")
    raw = parts[0]
    if raw.endswith("ma"):
        current = float(raw[:-2])
    elif raw.endswith("a"):
        current = float(raw[:-1]) * 1000
    else:
        current = float(raw)
    voltage = float(parts[1].removesuffix("v")) if len(parts) == 2 else None
    if not math.isfinite(current) or current < 0:
        raise ValueError("Current must be a finite non-negative value.")
    if voltage is not None and (not math.isfinite(voltage) or voltage <= 0):
        raise ValueError("Measured voltage must be positive and finite.")
    return current, voltage


def protect_master(master, output):
    # Reject the master itself, including symlink and hard-link aliases.
    if master.resolve() == output.resolve() or (
        output.exists() and master.exists() and output.samefile(master)
    ):
        raise ValueError("Draft output must be separate from the master calibration JSON.")


def load_draft(path, session, hardware, device):
    if path.exists():
        draft = json.loads(path.read_text(encoding="utf-8"))
        if (draft.get("format") != "pulsar_calibration_draft_v2"
                or draft.get("session_id") != session["id"]
                or draft.get("hardware_id") != hardware["id"]
                or draft.get("device") != device
                or not isinstance(draft.get("measurements"), list)):
            raise ValueError("Existing output is not a matching calibration draft. Choose another --output.")
        return draft
    return {
        "format": "pulsar_calibration_draft_v2",
        "status": "awaiting_review",
        "brightness_command": "Brightness",
        "created_at": datetime.now().astimezone().isoformat(timespec="seconds"),
        "session_id": session["id"],
        "hardware_id": hardware["id"],
        "device": device,
        "session_metadata": {k: v for k, v in session.items() if k != "measurements"},
        "hardware_metadata": hardware,
        "measurements": [],
    }


def save_reading(master, output, session, hardware, device, record):
    protect_master(master, output)
    # Reload the draft for every reading, preserving repeated observations.
    draft = load_draft(output, session, hardware, device)
    rows = draft["measurements"]
    record["sequence"] = max((r.get("sequence") or 0 for r in rows), default=0) + 1
    rows.append(record)
    draft["last_updated_at"] = datetime.now().astimezone().isoformat(timespec="seconds")
    output.parent.mkdir(parents=True, exist_ok=True)
    # Atomic replacement of the draft only, never of the master.
    with tempfile.NamedTemporaryFile(mode="w", encoding="utf-8", dir=output.parent,
                                     prefix=output.name + ".", suffix=".tmp", delete=False) as temp:
        tmp_path = Path(temp.name)
        try:
            json.dump(draft, temp, indent=2, ensure_ascii=False)
            temp.write("\n")
        except BaseException:
            temp.close()
            tmp_path.unlink(missing_ok=True)
            raise
    try:
        os.replace(tmp_path, output)
    finally:
        tmp_path.unlink(missing_ok=True)


class MqttSender:
    def __init__(self, broker, port, device):
        try:
            import paho.mqtt.client as mqtt
        except ImportError:
            raise RuntimeError("Install paho-mqtt 2.x: python -m pip install 'paho-mqtt>=2'") from None
        self.mqtt = mqtt
        self.topic = f"{device}/set/python"
        self.connected = threading.Event()
        self.client = mqtt.Client(mqtt.CallbackAPIVersion.VERSION2,
                                  client_id=f"PulSarPower_{uuid.uuid4().hex[:8]}")

        def on_connect(client, userdata, flags, reason_code, properties):
            if reason_code == 0:
                self.connected.set()
            else:
                print(f"MQTT connection rejected: {reason_code}")

        def on_disconnect(client, userdata, flags, reason_code, properties):
            self.connected.clear()

        self.client.on_connect = on_connect
        self.client.on_disconnect = on_disconnect
        self.client.connect(broker, port, keepalive=30)
        self.client.loop_start()
        if not self.connected.wait(10):
            self.close()
            raise RuntimeError("MQTT connection timed out.")

    def publish(self, command):
        if not self.connected.is_set():
            raise RuntimeError("MQTT broker connection lost.")
        payload = json.dumps(command, separators=(",", ":"))
        print(f"TX {self.topic}\n{payload}")
        info = self.client.publish(self.topic, payload, qos=1, retain=False)
        if info.rc != self.mqtt.MQTT_ERR_SUCCESS:
            raise RuntimeError(f"MQTT publish failed: {info.rc}")
        info.wait_for_publish(timeout=5)
        if not info.is_published():
            raise RuntimeError("MQTT broker did not acknowledge the publish.")
        # PUBACK confirms delivery to the broker, not execution by the ESP32.

    def close(self):
        self.client.disconnect()
        self.client.loop_stop()


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--broker", default=MQTT_BROKER or os.getenv("PULSAR_MQTT_BROKER", ""))
    parser.add_argument("--port", type=int, default=MQTT_PORT)
    parser.add_argument("--device", default=DEVICE_NAME)
    parser.add_argument("--session", default=SESSION_ID)
    parser.add_argument("--dataset", type=Path, default=DATASET, help="Read-only master calibration data.")
    parser.add_argument("--output", type=Path, help="Draft JSON path (default: calibration_drafts/<session>_master_brightness.json).")
    parser.add_argument("--brightness", nargs="+", type=int,
                        help="Override test_plan brightness values (0-100).")
    parser.add_argument("--max-brightness", type=int, default=100)
    parser.add_argument("--settle", type=float, default=SETTLE_SECONDS)
    parser.add_argument("--resume", action="store_true", help="Skip combinations already measured in this draft.")
    parser.add_argument("--dry-run", action="store_true", help="Print commands; no MQTT and no file changes.")
    args = parser.parse_args()
    if any(c in args.device for c in "+#/") or not args.device.strip():
        parser.error("Use an individual device name, without MQTT wildcards or slashes.")
    if not 0 <= args.max_brightness <= 100 or args.settle < 0 or not math.isfinite(args.settle):
        parser.error("Invalid maximum brightness or settling time.")
    dataset = json.loads(args.dataset.read_text(encoding="utf-8"))
    sessions = {s["id"]: s for s in dataset["sessions"]}
    if args.session not in sessions:
        parser.error("Unknown session. Available: " + ", ".join(sessions))
    session = sessions[args.session]
    hardware = next(h for h in dataset["hardware"] if h["id"] == session["hardware_id"])
    if any(c not in "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-" for c in session["id"]):
        parser.error("Session ID must contain only letters, digits, underscores or hyphens.")
    output = args.output or DRAFTS_DIR / f"{session['id']}_master_brightness.json"
    try:
        protect_master(args.dataset, output)
        draft = load_draft(output, session, hardware, args.device)
    except (ValueError, OSError) as exc:
        parser.error(str(exc))
    levels = args.brightness if args.brightness is not None else dataset["test_plan"]["brightness_percent"]
    if any(not 0 <= level <= 100 for level in levels):
        parser.error("Brightness must be 0-100.")
    levels = sorted(set(level for level in levels if level <= args.max_brightness))
    try:
        steps = list(build_steps(hardware["channels"], levels))
    except ValueError as exc:
        parser.error(str(exc))
    # Keep black-at-brightness-zero and use the selected maximum for powered black.
    steps = [(name, min(brightness, args.max_brightness), channel_values)
             for name, brightness, channel_values in steps]
    steps = list({(name, brightness): (name, brightness, colors)
                  for name, brightness, colors in steps}.values())
    if args.resume:
        recorded = {(r["pattern"], r["global_brightness_percent"])
                    for r in draft["measurements"] if r.get("current_ma") is not None}
        steps = [step for step in steps if (step[0], step[1]) not in recorded]
    topic = f"{args.device}/set/python"
    print(f"Session: {session['id']} | {hardware['name']} | {session['test_pixels']} test pixels")
    print(f"MQTT topic: {topic} | {len(steps)} tests")
    print(f"Read-only master: {args.dataset}")
    print(f"Draft output: {output}")
    if args.dry_run:
        for i, (name, level, colors) in enumerate(steps, 1):
            print(f"{i:02d} {name:15s} {level:3d}%  {json.dumps(command_for(colors, level), separators=(',', ':'))}")
        return
    if not steps:
        print("No tests remaining.")
        return
    broker = args.broker or input("MQTT broker IP/hostname: ").strip()
    if not broker:
        parser.error("MQTT broker is required.")
    print("Use the intended test device only. Confirm one active segment covers the entire test sample,")
    print("no playlist/standby or external automation is changing it, and the supply/current limit is suitable.")
    print(f"Highest requested brightness: {args.max_brightness}%. Measurement boundary: {session['measurement_boundary']}.")
    print("The script changes the lighting state and sends black/zero brightness on exit; it does not restore the prior effect.")
    if input(f"Send test commands to {args.device}? [y/N] ").strip().lower() != "y":
        return
    sender = MqttSender(broker, args.port, args.device)
    off = command_for({}, 0)
    try:
        sender.publish(off)
        for index, (name, brightness, colors) in enumerate(steps, 1):
            print(f"\n[{index}/{len(steps)}] {name.upper()} at {brightness}%")
            if input("Press Enter to apply this test, or q to stop: ").strip().lower() == "q":
                break
            sender.publish(command_for(colors, brightness))
            time.sleep(args.settle)
            while True:
                raw = input("Verify colour/brightness. Enter current (e.g. 239mA or 0.239A; bare numbers = mA), optional ,voltage; Enter=skip, r=repeat, q=quit: ").strip()
                if raw.lower() == "q":
                    return
                if raw.lower() == "r":
                    sender.publish(command_for(colors, brightness))
                    time.sleep(args.settle)
                    continue
                if not raw:
                    break
                try:
                    current, voltage = parse_reading(raw)
                except ValueError as exc:
                    print(f"Invalid reading: {exc}")
                    continue
                record = dict(dataset["measurement_record_template"])
                record.update(timestamp=datetime.now().astimezone().isoformat(timespec="seconds"),
                              pattern=name, channel_values=colors,
                              global_brightness_percent=brightness, segment_brightness_percent=100,
                              active_pixels=session["test_pixels"] if any(colors.values()) and brightness else 0,
                              voltage_v=voltage, current_ma=current,
                              notes=f"Manual reading; MQTT device {args.device}")
                save_reading(args.dataset, output, session, hardware, args.device, record)
                print(f"Saved draft reading #{record['sequence']}: {current:g} mA"
                      + (f" at {voltage:g} V" if voltage is not None else ""))
                break
    except KeyboardInterrupt:
        print("\nStopped by user.")
    finally:
        try:
            sender.publish(off)
            print("Black/zero-brightness command sent. Verify the panel is dark.")
        except Exception as exc:
            print(f"Could not send final black command: {exc}. Turn the lights off manually.")
        finally:
            sender.close()


if __name__ == "__main__":
    main()

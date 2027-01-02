"""Read live PulSar lighting state via HTTP GET only.
Run: py get_pulsar_current_state.py
No external Python packages required.
"""
import json
import sys
from datetime import datetime
from urllib.request import Request, build_opener, ProxyHandler

# ======================== CONFIGURATION ========================
# [Enabled, IP or mDNS hostname, Device Name]
devices = [
    # OFFICE TESTERS
    # [False, "192.168.2.102", "ConeHTree"],
    # [False, "",              "MeadowsHub75Icicles"],  # IP needed; not yet installed

    # MEADOWS
    # [True, "192.168.2.133", "MeadowsFrontTree"], 
    [True, "192.168.2.102",                                     "MeadowsFrontTreeTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    # [True, "192.168.2.11",  "MeadowsSideTree"],
    # [True, "192.168.2.76",                                     "MeadowsSideTreeTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    # [True, "192.168.2.56",  "MeadowsIcicles"],
    # [True, "192.168.2.8",                                     "MeadowsIciclesTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    # [True, "192.168.2.15",  "MeadowsWreath"],

    # WHITEHALL
    # [False, "192.168.0.207", "WhitehallFrontTree"],
]

include_names = True  # Resolve effect, palette, preset and playlist names
timeout_seconds = 5
# ===============================================================

# Bypass system HTTP proxies for LAN/VPN devices.
HTTP = build_opener(ProxyHandler({}))


def get_json(base, endpoint):
    request = Request(base + endpoint, headers={
        "Accept": "application/json",
        "Cache-Control": "no-cache",
    }, method="GET")
    with HTTP.open(request, timeout=timeout_seconds) as response:
        return json.loads(response.read())


def optional_json(base, endpoint, expected_type, warnings):
    try:
        result = get_json(base, endpoint)
        if not isinstance(result, expected_type):
            raise ValueError("Unexpected JSON response type")
        return result
    except (OSError, ValueError) as exc:
        warnings.append(f"{endpoint}: {exc}")
        return expected_type()


def lookup_name(names, index):
    if type(index) is int and 0 <= index < len(names):
        return names[index]
    return None


def preset_name(presets, preset_id):
    if type(preset_id) is int and preset_id > 0:
        entry = presets.get(str(preset_id), {})
        if isinstance(entry, dict):
            return entry.get("n")
    return None


def read_device(host):
    base = "http://" + host
    state = get_json(base, "/json/state")
    if not isinstance(state, dict) or not isinstance(state.get("seg"), list):
        raise ValueError("Response is not a PulSar lighting state")

    result = {
        "ip": host,
        "captured_at": datetime.now().astimezone().isoformat(timespec="seconds"),
        "current_preset_id": state.get("ps"),
        "current_playlist_id": state.get("pl"),
        "state": state,
    }

    if include_names:
        warnings = []
        effects = optional_json(base, "/json/effects", list, warnings)
        palettes = optional_json(base, "/json/palettes", list, warnings)
        presets = optional_json(base, "/presets.json", dict, warnings)

        result["current_preset_name"] = preset_name(presets, state.get("ps"))
        result["current_playlist_name"] = preset_name(presets, state.get("pl"))

        for seg in state["seg"]:
            if not isinstance(seg, dict):
                continue
            for field, names in (("fx", effects), ("pal", palettes), ("pal2", palettes)):
                name = lookup_name(names, seg.get(field))
                if name is not None:
                    seg[field + "_name"] = name

        if warnings:
            result["warnings"] = warnings

    return result


def main():
    results = {}
    failed = False

    for enabled, host, device_name in devices:
        if not enabled:
            continue

        if not host.strip():
            results[device_name] = {"error": "No IP or hostname configured"}
            failed = True
            continue

        print(f"Reading {device_name} ({host})...", file=sys.stderr)
        try:
            results[device_name] = read_device(host)
        except (OSError, ValueError) as exc:
            results[device_name] = {"ip": host, "error": str(exc)}
            failed = True

    # Keep stdout as a single valid JSON document for copying or redirection.
    print(json.dumps(results, indent=2, ensure_ascii=False))
    return int(failed)


if __name__ == "__main__":
    sys.exit(main())

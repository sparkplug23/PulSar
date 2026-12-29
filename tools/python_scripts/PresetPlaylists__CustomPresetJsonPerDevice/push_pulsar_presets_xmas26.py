
"""Push device-specific Christmas 2026 PulSar presets.json files via the /edit filesystem API.

No external packages required.
Run: py push_pulsar_presets_xmas26.py
"""
from pathlib import Path
from datetime import datetime
from urllib.parse import urlsplit, urlencode
from urllib.request import Request, build_opener, ProxyHandler
from urllib.error import HTTPError, URLError
import hashlib
import json
import re
import socket
import sys
import uuid

# ======================== CONFIGURATION ========================
repo_root = Path(r"U:\GitHub\PulSar")
preset_root = repo_root / "notes" / "PresetJsonFiles" / "Christmas2026"

flag_forced_overwrite = True
flag_backup = False  # Save existing device presets before upload.

# Each row: [enabled, device IP / hostname, preset subdirectory].
# All preset folders are initialized, even when disabled.
device_presets = [
    # OFFICE TESTERS
    # [True, "192.168.2.102", "ConeHTree"],
    # [False, "",              "MeadowsHub75Icicles"],  # IP needed; not yet installed

    # MEADOWS
    # [True, "192.168.2.133", "MeadowsFrontTree"], 
    # [True, "192.168.2.102",                                     "MeadowsFrontTreeTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    # [True, "192.168.2.11",  "MeadowsSideTree"],
    # [True, "192.168.2.76",                                     "MeadowsSideTreeTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    # [True, "192.168.2.56",  "MeadowsIcicles"],
    # [True, "192.168.2.8",                                     "MeadowsIciclesTester"], # 1DTESTER =  also push to 1d tester on desk, so I can see what outside is doing
    [True, "192.168.2.15",  "MeadowsWreath"],
    # [True, "192.168.2.8",  "Hub75_1D_Tester"], # HUB75-P2.5 as 1D Tester
    # [True, "192.168.2.76", "Hub75__2D_Tester"], # HUB75-P2 as 2D Tester

    # WHITEHALL
    # [True, "192.168.0.207", "WhitehallFrontTree"],
]

filesystem_path = "/presets.json"
backup_folder_name = "gitignore_Backup"
http_timeout_seconds = 5

# ===============================================================


def device_url(device):
    device = device.strip()
    if not device:
        raise ValueError("Empty device name")
    if "://" not in device:
        if not device.endswith(".local") and not _is_ip(device):
            device += ".local"
        device = "http://" + device
    u = urlsplit(device)
    if u.scheme not in ("http", "https") or not u.hostname:
        raise ValueError(f"Invalid device address: {device}")
    return f"{u.scheme}://{u.netloc}"


def _is_ip(host):
    try:
        socket.inet_aton(host)
        return True
    except OSError:
        return False


def sha256(data):
    return hashlib.sha256(data).hexdigest()


# Bypass Windows/system HTTP proxies for local device connections.
HTTP = build_opener(ProxyHandler({}))


def http_get(url):
    request = Request(url, headers={"Cache-Control": "no-cache"})
    with HTTP.open(request, timeout=http_timeout_seconds) as response:
        return response.read()


def read_existing_presets(endpoint, download_url):
    # A new or freshly formatted device may not have presets.json yet.
    try:
        return http_get(download_url)

    except HTTPError as exc:
        if exc.code != 404:
            raise

        # Confirm the filesystem API is working and the file is genuinely absent.
        # A failed download of an existing file must never bypass the backup.
        list_url = endpoint + "?" + urlencode({"list": "/"})

        try:
            files = json.loads(http_get(list_url).decode("utf-8-sig"))
        except (UnicodeError, json.JSONDecodeError) as list_exc:
            raise RuntimeError("Invalid device filesystem listing") from list_exc

        if not isinstance(files, list) or any(
            not isinstance(entry, dict) or not isinstance(entry.get("name"), str)
            for entry in files
        ):
            raise RuntimeError("Unexpected device filesystem listing")

        if any("/" + entry["name"].lstrip("/") == filesystem_path for entry in files):
            raise RuntimeError("Existing presets file could not be downloaded") from exc

        return None


def http_post_file(url, filename, payload):
    # Matches FileEditor::handleUpload: multipart field "data", filename "/presets.json".
    boundary = "----PulSar" + uuid.uuid4().hex
    header = (
        f"--{boundary}\r\n"
        f'Content-Disposition: form-data; name="data"; filename="{filename}"\r\n'
        "Content-Type: application/json\r\n\r\n"
    ).encode("ascii")
    body = header + payload + f"\r\n--{boundary}--\r\n".encode("ascii")
    request = Request(url, data=body, method="POST", headers={
        "Content-Type": f"multipart/form-data; boundary={boundary}",
        "Content-Length": str(len(body)),
    })
    with HTTP.open(request, timeout=http_timeout_seconds) as response:
        return response.read().decode("utf-8", errors="replace")


def initialize_gitignore():
    # Ignore any directory starting with gitignore, anywhere in PulSar.
    if not repo_root.is_dir():
        raise ValueError(f"Repository root not found: {repo_root}")

    gitignore = repo_root / ".gitignore"
    pattern = b"gitignore*/"
    existing = gitignore.read_bytes() if gitignore.exists() else b""
    if pattern not in [line.strip() for line in existing.splitlines()]:
        with gitignore.open("ab") as f:
            if existing and not existing.endswith(b"\n"):
                f.write(b"\n")
            f.write(b"# Local backup and generated folders\n" + pattern + b"\n")
        print(f"Added gitignore*/ to {gitignore}")


def initialize_sources():
    # Set up all configured folders, without overwriting existing preset files.
    for _, _, folder in device_presets:
        source = preset_root / folder / "presets.json"
        source.parent.mkdir(parents=True, exist_ok=True)
        if flag_backup:
            (source.parent / backup_folder_name).mkdir(exist_ok=True)
        try:
            with source.open("xb") as f:
                f.write(b"{}\n")
            print(f"Created: {source}")
        except FileExistsError:
            if not source.is_file():
                raise ValueError(f"Preset path is not a file: {source}")


def save_backup(source, original):
    backup_directory = source.parent / backup_folder_name
    backup_directory.mkdir(parents=True, exist_ok=True)

    # Use local date/time only. Add fractional seconds if a backup already
    # exists for the same second, without overwriting any existing backup.
    date_format = "%Y%m%d_%H%M%S"
    while True:
        stamp = datetime.now().strftime(date_format)
        backup_path = backup_directory / f"{stamp}.json"
        try:
            with backup_path.open("xb") as f:
                f.write(original)
            return backup_path
        except FileExistsError:
            date_format = "%Y%m%d_%H%M%S_%f"


def prepare_source(src, revision_stamp):
    if not src.is_file():
        raise ValueError(f"Source file not found: {src.resolve()}")

    try:
        parsed = json.loads(src.read_text(encoding="utf-8-sig"))
        if not isinstance(parsed, dict):
            raise ValueError("Top-level JSON must be an object")

        # An initialized empty source must never be deployed.
        if not parsed:
            return None

        # Find the lowest numerical preset ID.
        # Exclude metadata (0), playlists (20000+) and non-preset entries.
        preset_keys = [
            key for key, value in parsed.items()
            if key.isascii()
            and key.isdigit()
            and 0 < int(key) < 20000
            and isinstance(value, dict)
            and "playlist" not in value
            and isinstance(value.get("n"), str)
        ]

        if not preset_keys:
            raise ValueError("No valid named presets found in range 1-19999")

        lowest_preset_key = min(preset_keys, key=int)
        lowest_preset = parsed[lowest_preset_key]

    except (UnicodeError, json.JSONDecodeError, ValueError) as exc:
        raise ValueError(f"Invalid presets JSON in {src}: {exc}") from exc

    # Temporary deployment marker: DDMMHHMM, refreshed on each invocation.
    # Only the lowest preset is renamed; IDs, effects and playlist references remain untouched.
    old_name = lowest_preset["n"]

    # Remove any previous deployment timestamp.
    clean_name = re.sub(r"^(?:\d{2}[A-Za-z]{3}\d{2}[a-z]|\d{8})\s+", "", old_name)

    # Preserve preset validation markers (* and $*) at the start of the name.
    marker_match = re.match(r"^([*$]+)\s*", clean_name)
    marker = marker_match.group(1) if marker_match else ""

    if marker_match:
        clean_name = clean_name[marker_match.end():]

    # Remove any previous timestamp located after the validation marker.
    clean_name = re.sub(r"^(?:\d{2}[A-Za-z]{3}\d{2}[a-z]|\d{8})\s+", "", clean_name)

    new_name = marker + revision_stamp + " " + clean_name
    lowest_preset["n"] = new_name

    # Generate the exact bytes to be written locally and uploaded.
    # One compact JSON object per preset/playlist instead of a single huge line.
    entries = [f'  {json.dumps(key)}:{json.dumps(value, ensure_ascii=False, separators=(",", ":"))}' for key, value in parsed.items()]
    payload = ("{\n" + ",\n".join(entries) + "\n}\n").encode("utf-8")

    revision_message = f"Preset {lowest_preset_key} revision: {old_name!r} -> {new_name!r}"
    return payload, revision_message, len(parsed)


def main():
    try:
        initialize_gitignore()
        initialize_sources()
    except (OSError, ValueError) as exc:
        sys.exit(f"ERROR: Initialization failed: {exc}")

    # Validate enabled targets and sources before writing any preset revisions
    # or contacting devices. Empty initialized files are skipped.
    prepared = {}
    targets = []
    seen_devices = set()
    revision_stamp = datetime.now().strftime("%d%m%H%M")

    for enabled, name, folder in device_presets:
        if not enabled:
            continue
        try:
            source = (preset_root / folder / "presets.json").resolve()
            if source not in prepared:
                prepared[source] = prepare_source(source, revision_stamp)
            if prepared[source] is None:
                print(f"SKIPPED: {folder} has no presets; populate {source} first")
                continue

            base = device_url(name)
            if base in seen_devices:
                raise ValueError("Device configured more than once")
            seen_devices.add(base)
            targets.append((name, base, folder, source))
        except (OSError, ValueError) as exc:
            sys.exit(f"ERROR: {folder} ({name}): {exc}")

    if not targets:
        print("No populated preset files enabled for deployment.")
        return

    # Synchronize the local source files with the actual upload payloads.
    payloads = {}
    for source, preparation in prepared.items():
        if preparation is None:
            continue
        payload, revision_message, entry_count = preparation
        try:
            source.write_bytes(payload)
        except OSError as exc:
            sys.exit(f"ERROR: Cannot write {source}: {exc}")
        payloads[source] = payload
        print(f"Source: {source}")
        print(revision_message)
        print(f"Entries: {entry_count} | Size: {len(payload)} bytes | SHA256: {sha256(payload)}")

    print(f"Destination: {filesystem_path}")
    print(f"Target devices: {len(targets)}")
    print(f"Forced overwrite: {'ENABLED' if flag_forced_overwrite else 'DISABLED'}")
    print(f"Backup: {'ENABLED' if flag_backup else 'DISABLED'}")

    results = []

    for name, base, folder, source in targets:
        payload = payloads[source]
        label = f"{folder} ({name})"
        print(f"\n--- {label} ---")
        print(f"Source: {source}")

        try:
            endpoint = base + "/edit"

            # Read current file first for validation and identical-file detection.
            # When backups are enabled, a backup must succeed before overwrite.
            # If the file is genuinely absent, allow first-time installation.
            download_url = endpoint + "?" + urlencode({"download": filesystem_path})
            original = read_existing_presets(endpoint, download_url)

            if original is None:
                print("No existing presets file. Performing first-time installation.")
                action = "Create"

            else:
                action = "Overwrite"

                if not original:
                    raise RuntimeError("Existing presets file is empty; refusing overwrite")

                try:
                    json.loads(original.decode("utf-8-sig"))
                except (UnicodeError, json.JSONDecodeError) as exc:
                    raise RuntimeError(f"Existing device file is not valid JSON: {exc}") from exc

                if flag_backup:
                    backup_path = save_backup(source, original)
                    print(f"Backup: {backup_path} ({len(original)} bytes)")

                if original == payload:
                    print("Already identical; skipped upload.")
                    results.append((label, "IDENTICAL"))
                    continue

            if not flag_forced_overwrite:
                answer = input(f"{action} {base}{filesystem_path}? [y/N]: ").strip().lower()
                if answer != "y":
                    print("Skipped.")
                    results.append((label, "SKIPPED"))
                    continue
            else:
                print(f"Forced overwrite enabled; proceeding to {action.lower()} without confirmation.")

            # FileEditor::handleUpload opens the incoming filename in write mode.
            # This creates the file if it does not exist, or overwrites it if it does.
            # The multipart form field must be named 'data'.
            response_text = http_post_file(endpoint, filesystem_path, payload)

            if "UPLOADED:" not in response_text or filesystem_path not in response_text:
                raise RuntimeError(f"Unexpected upload response: {response_text[:200]!r}")

            # Download the uploaded file and verify that it matches the source exactly.
            verified_data = http_get(download_url)

            if verified_data != payload:
                raise RuntimeError(
                    f"Readback mismatch: local {sha256(payload)}, device {sha256(verified_data)}"
                )

            print(f"Verified: {len(payload)} bytes, SHA256 {sha256(payload)}")
            results.append((label, "OK"))

        except (HTTPError, URLError, OSError, ValueError, RuntimeError) as exc:
            print(f"FAILED: {exc}")
            results.append((label, "FAILED"))

    print("\nSummary:")
    for name, status in results:
        print(f"  {status:9} {name}")

    if any(status == "FAILED" for _, status in results):
        sys.exit(1)


if __name__ == "__main__":
    main()

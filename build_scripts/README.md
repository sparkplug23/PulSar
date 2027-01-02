# PlatformIO build scripts

The shared chipset settings in `build_ini/platformio_base.ini` select the active hooks. Per-device overrides should be used only when needed.

- `build_webpages.py`: invokes the root npm/cdata pipeline; installs missing dependencies from the lock file.
- `strip-floats.py`, `name-firmware.py`, `gzip-firmware.py`, `gzip_fw.py`: existing firmware build hooks. The two gzip hooks have distinct jobs: one produces a separate build-output gzip; the other replaces an ESP8266 OTA image with its compressed form while saving the original.
- `override_copy.py`: local configuration handling.
- `post_copy_artifacts.py`: archives matching firmware, ELF and metadata in local `saved_compiles/`.
- `pre_populate_dynamic_templates.py`: optional dynamic-template generation.
- `check_upload_port.py`, `http-uploader.py`, `espupload.py`, `sftp-uploader.py`, `download_fs.py`, `obj-dump.py`: optional development tools, not automatically enabled.

Keep `package.json` and `package-lock.json` at repository root; the cdata generators remain in `tools/`. Previous superseded scripts and unused SDK/library versions remain accessible through Git history.

# PlatformIO build scripts

The shared chipset configuration selects the active hooks.

- `build_webpages.py` invokes npm and the cdata generators in `webpages/`.
- `strip-floats.py` and `override_copy.py` configure the existing build.
- `gzip_fw.py` prepares the ESP8266 OTA upload image only.
- `post_copy_artifacts.py` is the sole authoritative artifact collector: `output/firmware/<environment>/` contains the raw image, gzip image, matching ELF, maps, partition and bootloader binaries (when available) and build metadata.
- `pre_populate_dynamic_templates.py` provides optional dynamic-template generation.
- Optional upload and inspection hooks remain in this folder.

Root npm manifests remain in place. Run `npm run build:webpages` or the individual npm scripts from project root.

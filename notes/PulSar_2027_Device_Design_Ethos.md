# PulSar 2027 — Unified Device Design Ethos

**Status:** Adopted design direction (January 2027)

Every maintained device definition and PlatformIO environment should have a deliberate purpose, one primary classification, a consistent configuration structure and a clear reason to remain in the project. This policy applies across lighting, HVAC, energy, sensors, displays, cellular and other PulSar modules.

## Device/build classifications

| Key | Classification | Purpose |
| --- | --- | --- |
| `dp_` | Deployed | Installed devices serving an operational purpose. |
| `tb_` | Testbed | Real or planned physical hardware for testing; may be inactive or enabled only when required. |
| `tm_` | Template | Reusable hardware/function configurations. |
| `dv_` | Development | Temporary active firmware-development builds, not necessarily permanent physical hardware. |
| `va_` | Validation | Compile or runtime verification of a chipset, board or module integration. |
| `se_` | Seasonal | Recurring seasonal installations; retain each year's configuration and history. |
| `re_` | Recovery | Minimal recovery or intermediate OTA firmware. |
| `pa_` | Phaseout | Likely removal candidates; inspect dependencies and hardware before deletion. |
| `ob_` | Obsolete | Identified redundant builds; retain until the subsequent bulk removal pass. |

Every buildable environment starts with exactly one category prefix. Replace displaced category words (e.g. `testbed__`, `template__`, `valid__`, `intermediate_flash__`), but retain location and functional identifiers. Use `va_`, `tb_`, and `dv_` in place of the long-form category prefixes `valid__`, `testbed__`, and `dev_`; do not repeat the category in a name. Shared chipset bases are non-buildable `[base_*]` sections, not category-prefixed `[env:*]` targets. Do not create geographic, testbed or deployment-group base environments. Runtime names, MQTT identities, mDNS upload targets and C++ device selectors are separate from the environment name.

These classifications describe the *purpose of a build*, not its MCU, room, hardware type or software module. A lighting controller, for example, can be deployed, a testbed, a template or a validation build. A physical testbed may implement a reusable template, but remains a testbed in the build inventory.

## Unified configuration and naming

- Give every active environment a single primary category and one authoritative device definition. Preserve stable device names where hardware is still in use; distinguish the PlatformIO environment, compile selector and runtime device identity.
- Inherit the appropriate shared chipset base directly from `build_ini/platformio_base.ini`. Do not duplicate base flags, library dependencies or board settings in device definitions unless the hardware requires an explicit override.
- `platformio.ini` owns project options and imports; `build_ini/platformio_base.ini` owns shared chipset, framework, compiler and library settings; the other INIs in `build_ini/` own actual build environments. `build_env_groups/` contains build selection groups, not device definitions. `zplatformio_override.ini` owns local build selection only. Legacy SDK settings remain in the same base file while maintained devices need them; change SDK versions only in a separately validated migration.
- Separate reusable firmware feature composition from device-specific hardware configuration: GPIOs, bus geometry, sensor addresses, channel counts, unique name, location and upload target.
- Organise source INIs and configuration headers by purpose and subsystem. Keep the established 2027 lighting testbed organisation; migrate other groups deliberately rather than creating parallel copies.
- Keep notes directly beside device definitions: hardware/board, purpose, meaningful history, noteworthy pin assignments and dependencies, and whether wiring or functionality is still provisional. Distinguish intended features from implemented ones.
- Maintain consistent naming for new template families and physical testbeds. Choose names by purpose and avoid ambiguous legacy labels; migrate identity and references together when renaming an existing device.
- Keep device-specific defaults and templates concise. Enable only the modules required for that build. Put reusable feature logic in shared modules, not copied into individual device blocks.
- Treat credentials and deployment-specific network settings as separate from reusable public templates; avoid adding secrets to tracked configuration.

## Build and change discipline

- Keep all PlatformIO hooks in `build_scripts/`, board definitions in `boards/`, flash layouts in `build_partitions/` and linker scripts in `build_ldscripts/`. Manually run development utilities belong in `development_tools/`, organised by purpose. Cdata generators belong in `build_scripts/webpages/`. Reusable lighting device collections, designer libraries and pixel maps belong in `lighting_library/`; human-readable design notes belong in `notes/`. Generated artifacts belong exclusively in local `output/` (firmware, backups, reports, captures and generated results). Do not commit local outputs or installed Node dependencies. Keep historical code in Git history instead of duplicate inactive folders.
- Update `platformio.ini` includes and `build_env_groups/build_all.ini` whenever environments are added, moved, renamed or removed. Update any relevant local build selectors and deployment scripts as well.
- Keep build groups suitable for compilation. Never use an entire compile inventory as a bulk upload group.
- Compile the affected environments and relevant shared-module validation builds. Report unverified builds explicitly; successful compilation is not proof of correct physical behaviour.
- For hardware changes, retain verified mappings where possible. Mark provisional GPIOs, polarity, upload ports and new hardware profiles until physically validated.
- For old devices, review their real current purpose before refactoring or deleting. Preserve useful hardware as a maintained testbed or deployed device; extract reusable logic as a template when appropriate. Remove truly obsolete definitions and references once dependencies have been checked.
- Seasonal builds are never superseded solely by a newer season. Preserve each year-specific INI environment and its corresponding firmware definition, even when physical hardware is reused in a later year. Add the new season alongside the old configuration; do not classify seasonal history as phaseout or obsolete simply because it is no longer current.
- Classify likely removal candidates as `pa_` and confirmed superseded builds as `ob_`; do not delete them during the classification pass. Remove them only during the subsequent reviewed cleanup. Use Git history and migration notes for historical reference.

## 2027 initial examples

- A four-PZEM, four-relay CAT6-connected power board is an energy testbed, not inherently a four-zone HVAC controller.
- A purchased single-relay ESP32 running a real heater is a long-term physical HVAC testbed.
- The planned HVAC X1, X2 and X4 families are reusable templates; their physical testbeds and deployments are distinct build identities.
- Lighting testbeds should use their actual bus and hardware configurations while sharing the animation engine and effects implementation.

## Local Wi-Fi build settings

The older development, remote and seasonal INIs select Wi-Fi profiles through ordinary compiler definitions, resolved by `code/0_ConfigUser/G1_mUserConfig_Secret.h`. This is PulSar's existing private, Git-ignored user configuration header. It contains the original per-network credential pairs; no Windows environment variables or VS Code settings are needed. Keep the same private header alongside each checkout, as with the existing PulSar secret configuration.

| Private C++ macro prefix (append `_SSID` and `_PASSWORD`) | First environment using profile |
| --- | --- |
| `PULSAR_WIFI_PROFILE_01` | `dv_32` |
| `PULSAR_WIFI_PROFILE_02` | `se_co26__light01__halloween` |
| `PULSAR_WIFI_PROFILE_03` | `tb_nitc_server_reset_board_testboard` |
| `PULSAR_WIFI_PROFILE_04` | `dp_nitc_server__room_sensor` |
| `PULSAR_WIFI_PROFILE_05` | `dp_nitc_server__room_sensor` |
| `PULSAR_WIFI_PROFILE_06` | `dp_nitc_serverroom__acvent_sensor` |
| `PULSAR_WIFI_PROFILE_07` | `dp_nitc_serverroom__acvent_sensor` |
| `PULSAR_WIFI_PROFILE_08` | `dp_nitc_office__elite4dexmu_01` |

Private SoftAP password macro aliases:

- `PULSAR_SOFTAP_PROFILE_01_PASSWORD` — first used by `tb_co26_bedroom__hub75e_esp32s3_n16r8_01`.
- `PULSAR_SOFTAP_PROFILE_02_PASSWORD` — first used by `tb_xmas26__redboard_validating_shared`.

## Definition of done for a device cleanup

- [ ] Purpose and primary classification are explicit.
- [ ] Hardware identity, pinout and status are documented next to the definition.
- [ ] Shared chipset base and reusable features are used where practical.
- [ ] INI environment, compile selector, runtime name and build inventory agree.
- [ ] Stale references, duplicated definitions and unused options are removed.
- [ ] Affected builds are verified, or remaining verification is clearly recorded.

This is a gradual migration policy for the existing project, not a requirement to rename or rewrite every device at once. The aim is a smaller, current, understandable and maintainable firmware inventory.

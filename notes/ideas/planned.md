# PulSar — Planned

Confirmed long-term requirements, deliberately deferred until a focused engineering pass. Newest dated entries go at the top beneath this introduction. Keep historical entries when plans change; record the new decision and link to implementation/validation in [updates.md](updates.md). Exploratory concepts belong in [possible.md](possible.md).

## 2027-01-01 — Standby development and staged deployment

**Status:** Deferred until the Christmas lights are taken down. This is a long-term, multi-layer feature development project, not part of the current cleanup.

- First build a dedicated office desk lighting testbed with a motion sensor. Use motion to wake the light from standby, then test inactivity, awake timers, transitions, repeat movement and restoration of normal operation in everyday use.
- Once the behaviour is proven, roll it out to the landing glass light.
- Subsequently extend to the hallway glass light, blue light and other suitable devices as needed. Preserve the existing deployed behaviour until each device is validated.
- Keep the existing standby implementations and experiments intact for that focused work package. Do not attempt their consolidation or enable new standby functionality during the current cleanup.
- Current priority: simplify existing code, remove obsolete or redundant paths, improve naming and ownership, and preserve established behaviour. Avoid introducing new feature layers or broad redesigns at this stage.

## 2027-01-01 — Deferred lighting engineering work packages

**Status:** Required in the longer term; deliberately excluded from the initial lighting default-profile cleanup. No deadlines or final architectures agreed yet.

### 1. Standby and motion-aware operation

The existing standby work is large and needs its own review, rather than being pulled into the define remap.

- Review overlapping Standby.cpp, Standby_New.cpp and historical copy implementations; determine which behaviour to retain. Avoid simultaneously enabling incompatible old/new standby modes.
- Consolidate to one supported subsystem after testing the newer implementation; rationalise ENABLE_FEATURE_LIGHTING__STANDBY_MODE / STANDBY_NEW and the eventual stable enable.
- Review PIR/motion sources, awake timers, idle/standby presets or playlists, scheduled/day/night behaviour, state restoration, transitions and repeated activity.
- Preserve the useful existing experiments (including awake/quiet presets, configurable AwakeSecs and standby JSON) until their replacement is proven.
- Validate resume of the prior normal preset/playlist and normal brightness. Decide standby priorities relative to manual control and temporary hardware tests.

### 2. Persistence, filesystem and end-user configuration

The current save/load system is a partial mix of historical WLED ideas and PulSar's own experiments; it has not yet been implemented as a coherent production system. Do not treat the current code as a finished persistence layer.

**Long-term user experience:** flash an ADVANCED firmware image, give the device to a nontechnical user (e.g. a family member), let the device create its own Wi-Fi hotspot, allow the user to connect and configure it through its WebUI, and retain these changes on the device filesystem across restarts/power cycles, as with a configurable standalone WLED device. No code changes, rebuilding, editing INIs or host OS environment variables required for the end user.

Separate ownership of:
- Hardware/device configuration (bus geometry, pins, pixel count, mapping and safe limits).
- User/network configuration (Wi-Fi provisioning, AP/setup behaviour, general preferences).
- Lighting runtime/startup state (brightness, segments, selected effect/preset, restore policy).
- Content (presets, playlists, palettes, LED maps, standby and other feature files).

Proposed approach for the later review:
- Flash templates seed first boot or explicit factory reset; persisted user settings take precedence on later normal boots. Define selective reset and firmware-upgrade migration rules.
- Version and validate stored data; use safe/atomic writes where supported, manage flash wear, handle missing/corrupt data and interrupted saves. Do not persist transient installation overrides.
- Review Save_Module(), the test structures and overlapping serializers, ENABLE_FEATURE_LIGHTING__SETTINGS__SAVE_MODULE_DATA, and decide one authoritative read/write contract. Do not assume current names or code are production-ready.
- Provide appropriate local setup AP security, Wi-Fi credentials, recovery access and sensible offline behaviour. Keep credential ownership with networking/device-local configuration, not in unrelated Windows settings.
- Preserve deployed configurations and explicit template restore behaviour; verify first boot, reboot, power loss, update, invalid files and recovery.
- Review current preset loading flags, apparently unused PRESETS__LOAD_FROM_FILE / AUTOMATION_PRESETS declarations and preset file metadata currently tied to playlist guards. Evaluate named preset/playlist lookup (psn and name-scanning features) and a shared catalogue rather than fractured flags and fixed ID-range assumptions. The prior 1..250 scan does not cover intended larger IDs. Preserve existing user IDs, including 500+ presets, 3000+ playlists and development tester ranges as applicable; do not renumber content.
- Keep normal JSON commands, file-backed content, WebUI and device/MQTT APIs consistent; migrate carefully, without destructive rewriting of existing files.

### 3. Brightness and colour pipeline

Treat this as its own major work package. It touches effects, rendering, transitions, opacity, power and hardware output; do not attempt a blanket define substitution.

- Establish exactly where brightness, segment opacity, transitions and compositing are applied. Avoid unintended double-scaling and verify manual per-bus opacity.
- Review the PHASEIN_ANIM_BRIGHTNESS_REQUIRED_AS_TRUE migration/fallback (including malformed/ambiguous preprocessor fallback noted in review).
- Define a single documented colour path covering effect colours, palettes, segment compositing/opacity, segment/global brightness, gamma, RGBW/RGBWW/RGBCCT/CCT/auto-white, current limits and bus-specific output transforms. The ordering must be verified against intended semantics and hardware, not assumed.
- Validate 0/1/low/100% brightness, smooth transitions, colour consistency, multiple segments, overlapping segments, manual control, analog PWM, serial pixels and HUB75. Preserve the visual results of existing presets where intended; measure performance and memory costs.

### 4. Bus implementation and hardware abstraction

- Keep BusConfig the authoritative source for bus GPIOs/geometry/configuration. Continue removing workarounds where pin arrays carry unrelated panel geometry.
- Review the HUB75 path, latch blanking/clock phase/driver timings, scan configuration, colour depth and memory/performance on P2 and P2.5 panels separately. The P2 flickering remains unresolved; do not describe unverified timing changes as fixes. Preserve the two distinct controller wiring designs.
- Review existing analog PWM methods (including ENABLE_DEVFEATURE_LIGHTING__BUSPWM_2025_METHOD), raw buffers, double-buffering, DMA/IRAM optimisation and colour-channel handling. Separate hardware config, allocation policy and driver-specific implementation.
- Validate actual ESP8266/ESP32/C3/S3 hardware and 1/2/4/8/16-output controller combinations as relevant. Avoid one-off device flags when a proven bus capability can express the requirement.

### 5. Palette ownership and lifecycle

- Consolidate overlapping palette representations, packed/mirrored copies, filesystem/flash/dynamic palettes and live palette editing.
- Review async locking, detached FreeRTOS work and critical-region flags; define clear ownership and safe refresh/swap semantics.
- Preserve effect, transition, preview/VirtualView and WebUI access without unnecessary duplication or blocking the animation loop.
- Benchmark memory use and rendering overhead before removing alternative implementations.

### 6. Animation engine versus WebUI responsibilities

- Review initialisation and core feature ownership currently mixed into WebUI.cpp: presets, LED maps, effects, segment/gamma/standby and WebSocket support.
- Move core runtime initialisation to appropriate engine/module owners; WebUI renders/configures existing functionality rather than being required for it to exist.
- Review the negative phaseout Wi-Fi-settings flag (ENABLE_DEVFEATURE_LIGHTING__PHASEOUT_WIFI_SETTINGS_IN_LIGHTING); networking should own Wi-Fi configuration after the migration is validated.
- Ultimately support a coherent headless lighting build with the same core logic. Review unnecessary feature dependencies and remove deprecated implementations only after replacement is proven.

### 7. Solar, audio and particle engine architecture

Immediate profile work selects the fast solar backend and independently enables effects; deeper interface refactors are deferred.

- Solar: common typed interface for azimuth/elevation, event times, bounds and optional day table. Keep fast estimate as the normal Advanced backend; accurate calculation is special opt-in. Compare accuracy/performance; ensure effects only require capabilities provided by the chosen backend, including 1D and 2D.
- Audio: separate typed data interface from the effect code and any historical usermod/simulator paths. Consider microphone, network or simulated providers as appropriate; selecting effects must not imply physical microphone hardware.
- Particles: keep engine independent from audio provider; only register/compile audio-specific effects when the appropriate capability is present. Measure memory and performance, especially on ESP32-S3 with PSRAM.

### 8. Regression validation strategy

As each work package is addressed, create a small regression plan using existing testbeds and validation configurations before expanding scope. Keep deployed devices and historical seasonal configurations stable. Use build matrices, actual hardware tests, runtime metrics and testbed playlists; record successes, limitations and unresolved regressions. Avoid combining multiple major changes into one firmware iteration.

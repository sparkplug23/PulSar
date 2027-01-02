# PulSar — Updates

Agreed development work and completed updates. Newest dated entries go immediately below this introduction; do not overwrite historical entries. Record implementation/validation separately from agreement. See [planned.md](planned.md) for deferred requirements and [possible.md](possible.md) for exploratory ideas.

## 2027-01-01 — Installation webpage: physical output tests

**Status:** Initial installation mode implemented for ESP32 lighting targets. Host rendering tests and embedded page generation validated; PlatformIO and physical device validation pending.

- Opt-in `FIRMWARE_DEFAULT__LIGHTING_CONFIG__INSTALLATION` enables `/lights/installation`, with independently selected tests, live output selection and relative opacity, 10/60-second timings, bounded brightness, repeat and stop/restore. Tests run from the animator loop, not the browser.
- Physical rendering avoids segment mapping and does not edit presets, playlists or configured bus lengths. Normal lighting commands and playlist servicing are paused during the sequence. Existing brightness limits and bus ABL remain in the path.
- Initial length selection is explicitly limited to allocated bus lengths; a smaller selection blacks the remainder. The existing 16×500 front-tree bus-controls test environment is enabled for dismantling. Runtime physical capacity growth/transactional bus reallocation remains unimplemented and is not advertised by the page.
- `npm run build:lights` generates the standalone gzip asset. `npm run build:installation` regenerates only this asset. The install route and asset are compiled only with the opt-in.
- Enabled on ConeH 1D, HUB75 icicles and Xmas26 bus-controls test environments. No production device definitions or GPIO assignments changed.

## 2027-01-01 — Lighting configuration migration and formatting

**Status:** Source migration complete; 53 host preprocessor tests passed, including nesting checks. Full PlatformIO builds pending.

- Indented every conditional lighting policy block to match its actual nesting (two spaces per level), retaining the conventional unindented include guard.
- Migrated all remaining retired effect-pack aliases directly in device definitions and INIs. The complete effect pack remains independent of the ADVANCED profile, avoiding incidental WebUI or solar changes on older hardware. Removed the compatibility translations from firmware defaults.
- Replaced direct solar-effect selections with explicit SOLAR_FAST or SOLAR_ACCURATE capability choices; existing accurate solar devices remain accurate. Provider requirements are validated instead of silently applying a legacy fallback.
- No GPIO, bus, device-name or effect-ID changes.

## 2027-01-01 — Lighting profile cleanup follow-up

**Status:** Legacy profile/solar define cleanup implemented; 48 host preprocessor checks passed. Full PlatformIO testbed builds remain pending.

- Restored BASIC selection, effect level, WebUI and exclusivity checks after an accidental BASIC-to-DEFAULT replacement. BASIC, DEFAULT and ADVANCED remain the three profiles.
- Removed BETA selections (DEFAULT was already present at each active use) and the old no-op solar palette flag from firmware defaults, device definitions and INIs, including comments. No compatibility adapter remains for either retired flag. Existing explicit fast/accurate solar choices are unchanged.
- Validation covered the three profiles across independent matrix, audio and particle options, UI overrides, headless and non-lighting configurations, profile conflicts, filesystem and solar choices. Full builds for `tb_cm_lgt__esp32s3_coneH_1D` and `tb_lgt__hub75__icicles` have not yet been run in this environment.

## 2027-01-01 — Lighting profile implementation (items 1–2)

**Status:** Implemented; 45 host preprocessor cases and all nine particle audio-call guards passed. Full PlatformIO/device testing pending.

- BASIC starts with minimum general effects and MINIMAL WebUI, DEFAULT with standard general effects and NORMAL WebUI, ADVANCED with complete general effects, advanced UI, fast solar and VirtualView where UI is available. Preset/playlist/filesystem support remains a shared animator requirement even in BASIC until the separate engine/persistence refactor.
- Removed the BETA development overlay and the empty preset-save serializer branch. Temporary compatibility translations keep historical definitions using BETA and the ALL effect shortcut building without exposing these as profiles. Old SOLAR_PALETTES was a no-op; select SOLAR_FAST explicitly or ADVANCED instead. Historical device definitions and their credentials/configuration are unchanged.
- Independent options: `FIRMWARE_DEFAULT__LIGHTING_CONFIG__2D`, `...__SOUND_REACTIVE`, `...__PARTICLES`, `...__SOLAR_FAST`, `...__SOLAR_ACCURATE`. Matrix and particles do not imply audio. Five audio-only particle effects are conditional at declaration, implementation and registration; four hybrids retain non-audio modes. IDs unchanged.
- Solar palettes now consume fast estimate data. 2D solar paths require both matrix capability and the fast day-table interface. Accurate maths is opt-in. Specialised effects remain explicit choices. No bus-driver or GPIO changes.
- User-selected local build targets: `tb_cm_lgt__esp32s3_coneH_1D` (Advanced, 1D, no audio/particles) and `tb_lgt__hub75__icicles` (Advanced, 2D, audio and particles explicit as before). To validate matrix/particles without audio, remove only SOUND_REACTIVE from the latter.
- Broader DEVFEATURE promotions, installation, diagnostics, standby, brightness and persistence remain separate work.

## 2027-01-01 — Lighting V1 configuration and installation tooling

**Status:** Agreed direction; implementation pending. This entry documents decisions, not completed firmware changes.

### Scope and design ethos

- Pause the large PlatformIO environment cleanup. Return focus to lighting, beginning with `code/2_CoreSystem/00_FirmwareDefaults/03_Lighting/mFirmwareDefaults_Lighting.h`.
- Make one focused, testable change at a time. Reduce fractured dependencies, overlapping implementations and unnecessary development flags. Preserve device identities, MQTT commands, effect/preset IDs, existing working device configurations and seasonal history.
- Use existing classified testbeds (`tb_`) and validation builds (`va_`) where appropriate. Do not reorganise the INIs again as part of this work.

### 1. Firmware profiles and dependency resolution

Three profiles: BASIC (minimal engine/basic effects, low memory), DEFAULT (normal effects, standard WebUI, presets/playlists and their filesystem dependencies), ADVANCED (most established general effects, advanced WebUI, VirtualView, fast-estimate solar). Proposed primary names:

- `FIRMWARE_DEFAULT__LIGHTING_CONFIG__BASIC`
- `FIRMWARE_DEFAULT__LIGHTING_CONFIG__DEFAULT`
- `FIRMWARE_DEFAULT__LIGHTING_CONFIG__ADVANCED`

Remove EVERYTHING entirely. Remove BETA until PulSar V1 is complete; future genuine beta features may use maturity metadata or a future beta concept. Do not let either profile survive as an undocumented fourth tier.

Select one profile, apply its defaults, apply explicit optional features/overrides, derive dependencies, then validate the final configuration exactly once. Guard lighting policy from non-lighting targets. No feature enables after validation. Keep the selection readable and centralised rather than spread across device definitions and implementation files.

WebUI policy: DEFAULT normal, ADVANCED advanced; BASIC's exact headless/minimal default remains to be decided. Honour explicit UI NONE/MINIMAL/NORMAL/ADVANCED overrides where supported; resolve required networking/WebServer capabilities before final checks.

Review findings to address during this narrow refactor:
- Effect-level fallbacks were applied before BASIC selection; DEFAULT selected an advanced UI and could conflict with explicit NONE.
- Webserver dependencies were evaluated too early (including the previous "Lighting WebUI requires USE_MODULE_NETWORK_WEBSERVER" error); playlist requirements were also derived after filesystem validation.
- EVERYTHING was documented without a coherent implementation. BETA bundled development flags; its AUTOGENERATE_ID_LIST path appeared to bypass normal save serialization through an empty branch. Remove profile-related broken branches carefully, without undertaking the full persistence redesign.
- Bare lighting policy could leak effect enables into non-lighting builds; MINIMAL UI and solar selection were not consistently wired. Align comments with actual behaviour.
- Migrate legacy profile references deliberately, retaining compatibility only as needed during the transition; do not change effect IDs or runtime device names.

### 2. Independent optional capabilities

- Keep 2D, audio-reactive and particle effects as separate opt-ins rather than linking them by accident. Proposed: 2D remains independently selectable even under ADVANCED.
- Audio enables applicable 1D and/or 2D effects only when the corresponding geometry/engine is already present. 2D alone must never select audio.
- Particle-only builds must not select the full audio subsystem. Include audio-dependent particle effects only when the audio provider is available. Review the particle effects calling getAudioData; separate the immediate compile-time dependency correction from the deeper engine/audio-interface redesign in planned.md.
- ADVANCED enables fast-estimate solar calculations and applicable solar effects/palettes. Accurate, computationally expensive solar maths is a separate explicit opt-in.
- Other custom effect packs stay opt-in. List existing options as commented-out choices under ADVANCED for discoverability: hardware-specific effect packs, external module control, segment clocks, Christmas-specific controls, border/wallpaper effects, notifications, specialised snow/ice and other customs. Do not assume all are ready for promotion.
- Optional feature defines should describe capabilities, not the maturity of an implementation.

### 3. Promote established DEVFEATURE functionality

- Segment MatchBus: treat bus-matching as a supported segment/geometry function; inspect duplicate parse paths currently guarded by ENABLE_DEVFEATURE_LIGHTS__SEGMENT_MATCHBUS. Consolidate without changing public JSON semantics.
- Preserve manual bus control, segment opacity, useful grouping/mapping and per-bus identification. The broader brightness pipeline remains deferred; verify the existing opacity behaviour, not a new compositor in this pass.
- VirtualView is a valuable established tool. Move away from its debug-style enable in the animator header to a stable feature, proposed ENABLE_FEATURE_LIGHTING__WEBUI__VIRTUAL_VIEW; enable by ADVANCED and optionally elsewhere.
- Review established effect metadata/display and notification shortcuts individually before promoting. Do not blanket-rename all DEVFEATURE flags. True experimental hooks remain appropriately gated.
- Preset/name/metadata/persistence improvements that require a redesign belong in planned.md, not this promotion pass.

### 4. Universal lightweight hardware checks

All lighting firmware should contain a small, nonblocking hardware-test backend; any build with the LEDs & Hardware WebUI exposes two buttons:

- **Identify Buses**: distinguish each configured output, e.g. by unique colours, for 5–10 seconds.
- **Test Sequence**: rainbow followed by a pixel sweep, around 5–10 seconds per step (brief, roughly 10–20 seconds overall).

Implement shared rendering primitives directly, without requiring uploaded presets, reserved effect IDs, 2D, audio or the specialist hardware effect pack. The existing EffectAnim__Hardware__Show_Bus can reuse the same bus-identification primitive rather than duplicating its logic. Other primitives can include rainbow, sweep, grouping, channel tests and pixel markers. Keep backend available to headless lighting builds; only show UI controls when UI exists.

Use temporary runtime state/override with an explicit timeout and stop/cancel. Restore prior lighting state, brightness and active playlist on completion; define pause/resume semantics, avoid unintended settings saves, and observe current limits. The full general-purpose override system is a possible extension, not a prerequisite to these checks.

### 5. Optional installation and commissioning webpage

The later design supersedes the earlier idea of shipping a special set of commissioning presets.

**Route:** `/lights/installation`

Proposed opt-in profile extra: `FIRMWARE_DEFAULT__LIGHTING_CONFIG__INSTALLATION`, deriving a stable feature such as ENABLE_FEATURE_LIGHTING__WEBUI__INSTALLATION. Independent of ADVANCED, with suitable WebUI dependency. Use the existing npm/cdata embedded-webpage build pipeline; omit this page's assets and handlers when disabled. No additional preset file or reserved IDs needed.

- **Bus length dropdown:** Follow template (original configured lengths), 200, 500; other useful options such as 250/300/1000 may be added. Temporarily extend applicable physical pixel bus allocations for unknown string lengths. This is the live successor to the temporary bus-max firmware used in Christmas 2026 for 200/250/500 pixel strings.
- **Timing:** Fast = 10 seconds per test; slow = 60 seconds per test.
- **Test selection checkboxes:** choose only desired tests. Include bus identification, primary colour/channel tests, rainbow, sweep, grouped colour blocks/markers at 5/10/25/50/100 pixels, candles, first/last pixel and alternating outputs as useful. Proposed optional grouping 250.
- Start/stop and optionally repeat sequences. Show progress, maintain a safe configurable brightness, allow manual per-bus selection/opacity without making it a permanent preset.
- Browser sends selected configuration to firmware; firmware schedules the test independent of browser polling/connection. Reuse the lightweight test backend, adding commissioning-specific tests only when enabled.
- Validate temporary BusConfig changes against bus type, memory, total address space and output constraints; recalculate starts, segment ranges/buffers coherently. Do not change GPIO mapping, persist temporary lengths or overwrite presets. Restore original template/live configuration and previous runtime state on exit/failure; transactional restart/reallocation with suitable recovery. Do not assume all bus types support arbitrary length overrides.
- No changes to installation or power wiring safety limits merely because virtual length is increased.

### 6. Diagnostics as explicit feature classes

Implemented feature classes (additional measurements remain future work):

- `ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_REALTIME`: opt-in low-overhead latest effects-service and framebuffer composition/bus-call timings, FPS and cumulative service overruns, reported via `debug/performance` every five seconds. No added blocking logs or per-pixel tracing. Bus submission time is driver-call duration, not wire-transmission duration.
- `ENABLE_FEATURE_LIGHTING__DIAGNOSTICS_INSTRUMENTED`: explicit bench-only opt-in; includes realtime diagnostics, current/outgoing effect dispatch timing per segment, one-second serial summary and MQTT reporting. Neither diagnostics tier is implied by ADVANCED. Additional captures, heap/PSRAM and validation experiments remain future work.
- Establish overhead and performance baselines on real devices. Feature readiness is distinct from diagnostics.

### Suggested implementation order and checks

1. Profile selection/remapping and dependency resolution (no unrelated engine changes).
2. Independent 2D/audio/particle compile capabilities, fast solar selection and established feature promotions, in small verified edits.
3. Universal hardware-check primitives and the two standard buttons.
4. Optional installation page, temporary bus-length handling and selected test sequences.
5. Realtime/instrumented diagnostics split and future measurement expansion.

Validate with existing suitable devices: BASIC ESP8266/low-memory targets; DEFAULT ESP32 DOIT; ADVANCED ESP32-S3 N16R8; 2D without audio; audio on 1D and 2D; particles without audio; UI override/headless and filesystem/playlist combinations; non-lighting build. Test physical outputs with appropriate testbeds, preserve deployment and seasonal configurations. No broad standby, persistence, brightness, palette or bus-driver rewrite in these edits; see planned.md.

Exact feature names, Basic UI policy and the default 2D selection are proposed implementation details, not yet finalised.

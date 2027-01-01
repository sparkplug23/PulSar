# PulSar 2027 — Unified Device Design Ethos

**Status:** Adopted design direction (January 2027)

Every maintained device definition and PlatformIO environment should have a deliberate purpose, one primary classification, a consistent configuration structure and a clear reason to remain in the project. This policy applies across lighting, HVAC, energy, sensors, displays, cellular and other PulSar modules.

## Device/build classifications

| Classification | Purpose | Keep criteria |
| --- | --- | --- |
| Deployed | Actively installed devices with a real operational purpose. | Known hardware, location, unique device identity and current configuration. |
| Testbeds | Maintained physical hardware for recurring development and real-world experimentation. | Defined test objective, hardware description and maintained firmware. |
| Templates | Reusable configurations for future devices or standard hardware/function families. | Hardware-independent where practical, parameterised and not tied to a deployment. |
| Validation | Builds that verify a chipset, a known board, or module/feature integration. | Explicit compile or runtime coverage objective. |
| Recovery | Minimal firmware for recovery and intermediate OTA upgrades. | Only the features needed to restore or update the target. Not normal operational firmware. |
| Obsolete | Devices or builds that no longer serve a current purpose. | Remove the active definition, INI entries and references after checking dependencies. Git history retains the old implementation. |

These classifications describe the *purpose of a build*, not its MCU, room, hardware type or software module. A lighting controller, for example, can be deployed, a testbed, a template or a validation build. A physical testbed may implement a reusable template, but remains a testbed in the build inventory.

## Unified configuration and naming

- Give every active environment a single primary category and one authoritative device definition. Preserve stable device names where hardware is still in use; distinguish the PlatformIO environment, compile selector and runtime device identity.
- Inherit the appropriate shared chipset base from `zplatformio_config/platformio_base.ini`. Do not duplicate base flags, library dependencies or board settings in device definitions unless the hardware requires an explicit override.
- Separate reusable firmware feature composition from device-specific hardware configuration: GPIOs, bus geometry, sensor addresses, channel counts, unique name, location and upload target.
- Organise source INIs and configuration headers by purpose and subsystem. Keep the established 2027 lighting testbed organisation; migrate other groups deliberately rather than creating parallel copies.
- Keep notes directly beside device definitions: hardware/board, purpose, meaningful history, noteworthy pin assignments and dependencies, and whether wiring or functionality is still provisional. Distinguish intended features from implemented ones.
- Maintain consistent naming for new template families and physical testbeds. Choose names by purpose and avoid ambiguous legacy labels; migrate identity and references together when renaming an existing device.
- Keep device-specific defaults and templates concise. Enable only the modules required for that build. Put reusable feature logic in shared modules, not copied into individual device blocks.
- Treat credentials and deployment-specific network settings as separate from reusable public templates; avoid adding secrets to tracked configuration.

## Build and change discipline

- Update `platformio.ini` includes and `build_env_groups/build_all.ini` whenever environments are added, moved, renamed or removed. Update any relevant local build selectors and deployment scripts as well.
- Keep build groups suitable for compilation. Never use an entire compile inventory as a bulk upload group.
- Compile the affected environments and relevant shared-module validation builds. Report unverified builds explicitly; successful compilation is not proof of correct physical behaviour.
- For hardware changes, retain verified mappings where possible. Mark provisional GPIOs, polarity, upload ports and new hardware profiles until physically validated.
- For old devices, review their real current purpose before refactoring or deleting. Preserve useful hardware as a maintained testbed or deployed device; extract reusable logic as a template when appropriate. Remove truly obsolete definitions and references once dependencies have been checked.
- Do not retain unused or broken configurations solely for historical reference. Use Git history, concise migration notes and meaningful commits instead.

## 2027 initial examples

- A four-PZEM, four-relay CAT6-connected power board is an energy testbed, not inherently a four-zone HVAC controller.
- A purchased single-relay ESP32 running a real heater is a long-term physical HVAC testbed.
- The planned HVAC X1, X2 and X4 families are reusable templates; their physical testbeds and deployments are distinct build identities.
- Lighting testbeds should use their actual bus and hardware configurations while sharing the animation engine and effects implementation.

## Definition of done for a device cleanup

- [ ] Purpose and primary classification are explicit.
- [ ] Hardware identity, pinout and status are documented next to the definition.
- [ ] Shared chipset base and reusable features are used where practical.
- [ ] INI environment, compile selector, runtime name and build inventory agree.
- [ ] Stale references, duplicated definitions and unused options are removed.
- [ ] Affected builds are verified, or remaining verification is clearly recorded.

This is a gradual migration policy for the existing project, not a requirement to rename or rewrite every device at once. The aim is a smaller, current, understandable and maintainable firmware inventory.

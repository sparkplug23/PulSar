# PulSar — Possible

Ideas worth retaining, not yet commitments. Add new dated entries at the top beneath this introduction. Promote an idea to [planned.md](planned.md) or [updates.md](updates.md) when explicitly agreed; retain the original history.

## 2027-01-01 — Lighting platform and development ideas

### General temporary lighting override system

The universal hardware test functions and optional installation page will need a small temporary runtime override. A future general system might reuse that concept for device identification, boot/OTA indications, status/notifications, warnings and quick diagnostics, independently of the regular effect/playlist catalogue.

Consider a priority/ownership model, cancellation/timeout, safe brightness, pause/resume and transparent restoration of the prior state. Do not build a universal subsystem merely to deliver the two initial hardware buttons; only generalise once actual use cases justify it.

### Further installation tooling

After the initial installation page is proven, consider richer per-bus live length/position editing, custom selectable sequences or commissioning workflows and optional export of verified hardware settings for use in the final device template. These would improve the process of installing unknown-length pixel strings and mapping large displays. Automatic persistence, export and any extra features are speculative; temporary tests must not silently overwrite the installed configuration.

### PulSar Development Studio (2027 direction)

Retain the earlier idea of a separate Python-based development GUI/repository that augments the firmware engineering workflow. Potential capabilities: select one or more devices, serial console/MQTT/WebSocket or HTTP diagnostics, realtime plots, compare device performance, capture device state and trace/crash logs for later analysis, and enable clearly gated bench instrumentation. Build on low-overhead realtime and explicit impactful diagnostic modes, rather than forcing debug code into every deployment.

### Post-V1 feature maturity

Once PulSar V1 is established, consider reintroducing a meaningful beta/experimental feature classification for genuinely new additions. Keep maturity separate from BASIC/DEFAULT/ADVANCED configuration levels. No BETA profile in the current pre-V1 cleanup.

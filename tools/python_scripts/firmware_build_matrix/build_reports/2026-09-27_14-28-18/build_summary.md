# PulSar Firmware Build Matrix

- Date: 2026-09-27T14:55:57
- Git branch: `development`
- Git commit: `d48f42ea05571616948fedbd1b156a0a1a9f07b1`
- Working tree dirty: `YES`
- PlatformIO: `PlatformIO Core, version 6.1.19`
- Targets file: `build_targets.c`
- Targets: `13`
- Passed: `4`
- Failed: `9`
- Total duration: `00:27:38.569`

## Results

| Environment | Result | Duration |
|---|---:|---:|
| `valid__esp8266__minimal__nodemcu_nofs1m` | SUCCESS | `00:03:18.032` |
| `valid__esp8266__minimal__nodemcu_nofs1m` | SUCCESS | `00:03:11.839` |
| `valid__esp8266__minimal__nodemcu_withfs1m` | FAILED | `00:02:34.695` |
| `valid__esp8266__minimal__nodemcu_withfs4m` | FAILED | `00:02:34.397` |
| `valid__esp32c3__minimal_supermini` | SUCCESS | `00:02:50.866` |
| `valid__esp32s3__minimal_seedxiaocam` | FAILED | `00:01:21.702` |
| `valid__esp32__minimal__devkit` | SUCCESS | `00:02:56.069` |
| `valid__esp32__camera_wroover_e` | FAILED | `00:03:06.323` |
| `valid__esp32__ethernet` | FAILED | `00:01:25.076` |
| `valid__esp32__lgt_basic` | FAILED | `00:01:04.424` |
| `valid__esp32__sensors_all` | FAILED | `00:01:04.538` |
| `valid__esp32__drivers_all` | FAILED | `00:01:04.037` |
| `valid__esp32__modules_all` | FAILED | `00:01:06.554` |

## Failures

### valid__esp8266__minimal__nodemcu_withfs1m

- Return code: `1`
- Duration: `00:02:34.695`

```text
==================== 1 failed, 0 succeeded in 00:02:33.870 ====================
```

### valid__esp8266__minimal__nodemcu_withfs4m

- Return code: `1`
- Duration: `00:02:34.397`

```text
==================== 1 failed, 0 succeeded in 00:02:33.443 ====================
```

### valid__esp32s3__minimal_seedxiaocam

- Return code: `1`
- Duration: `00:01:21.702`

```text
==================== 1 failed, 0 succeeded in 00:01:20.846 ====================
```

### valid__esp32__camera_wroover_e

- Return code: `1`
- Duration: `00:03:06.323`

```text
==================== 1 failed, 0 succeeded in 00:03:05.496 ====================
```

### valid__esp32__ethernet

- Return code: `1`
- Duration: `00:01:25.076`

```text
==================== 1 failed, 0 succeeded in 00:01:24.262 ====================
```

### valid__esp32__lgt_basic

- Return code: `1`
- Duration: `00:01:04.424`

```text
==================== 1 failed, 0 succeeded in 00:01:03.598 ====================
```

### valid__esp32__sensors_all

- Return code: `1`
- Duration: `00:01:04.538`

```text
==================== 1 failed, 0 succeeded in 00:01:03.724 ====================
```

### valid__esp32__drivers_all

- Return code: `1`
- Duration: `00:01:04.037`

```text
==================== 1 failed, 0 succeeded in 00:01:03.240 ====================
```

### valid__esp32__modules_all

- Return code: `1`
- Duration: `00:01:06.554`

```text
==================== 1 failed, 0 succeeded in 00:01:05.695 ====================
```


Full terminal output:

`build_full.log`

# Development tools

Manually run development utilities grouped by purpose: firmware compilation matrix/testing, diagnostics, lighting, network, hardware, sensor calibration, Nextion and Arduino examples. Build-integrated scripts belong in `build_scripts/` instead.

Generated build artifacts are in local `output/firmware/<environment>/`, reports in `output/reports/`, diagnostic captures in `output/captures/` and backups in `output/backups/`. To retain old local artifacts, move or copy each environment's existing saved_compiles folder into output/firmware, and move old backup_compiles items to output/backups (do not overwrite a newer matching ELF). Move existing crash_report.json files separately into output/captures/<environment>/ if you want to use the decoder's default report path. Historical outputs are not automatically moved or deleted by Git.

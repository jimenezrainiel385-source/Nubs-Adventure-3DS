# Project context

## Target and artifacts

Target: **Dan the Man Classic**, Android 1.14.16. Do not conflate with Dan the Man Plus or later releases.

Recorded original package name: `com.halfbrick.dantheman_1.14.16-11416002_2arch_7dpi_24lang_081012021db8ed13125233488c50e34a_apkm`. Recorded native library: `libmortargame.so`, ELF ARM64/AArch64, SHA-256 `e41ca58762889f8826236b833e4463dd361a451234bc7dd289a907e857c85140`. The package/library hash and file presence must be checked before using current files; do not edit the originals.

`Dan.xml.pack` is a resource archive under investigation. The suffix does not establish that it is XML. Readable strings seen include `ui_idle`, `cinematic_run`, `combat_basic_uppercut_start`, `weapon_rpg_shoot_still`, `nav_ladder`, and `special_level_up`; they suggest animation/resource-related content, not a proven schema.

## Recorded environment (verify before use)

Windows: PowerShell, Codex, Node.js 26.13.1, npm 11.20.0, REA CLI 7.2.0, Ghidra 12.2 at `C:\Users\jimen\Downloads\Dan the Man\INVS\ghidra_12.2_PUBLIC`, Temurin JDK 25.0.5.1, devkitPro at `C:\devkitPro`, Azahar.

Ubuntu/WSL2: user `jimen`, Node.js 24.22.1 via fnm, npm 11.19.1, REA CLI 7.2.0, OpenJDK 25.0.5.1, Ghidra 12.2 at `/home/jimen/Applications/ghidra_12.2_PUBLIC`; `GHIDRA_INSTALL_DIR` identifies Ghidra. Recorded work file: `/home/jimen/DAN_THE_MAN_RESEARCH/INPUT/libmortargame.so`.

devkitPro Linux: `DEVKITPRO=/opt/devkitpro`, `DEVKITARM=/opt/devkitpro/devkitARM`, arm-none-eabi GCC/G++ 16.1.0, `3dsxtool`. A basic 3DS template was reported to build and run in Azahar at 60 FPS (roughly 83 KB 3DSX, 770 KB ELF, 14 KB SMDH). This only validates a basic toolchain path, not game feasibility or real Old 3DS performance.

REA 7.2.0 is recorded on Windows and Ubuntu. Windows Ghidra was detected but its REA provider did not decompile this ELF; Ubuntu Ghidra 12.2 was recorded as recognizing ARM64 and recovering procedures. Validate present behavior rather than treating this as a guarantee.

## Boundaries

Do not install Hopper, IDA, JADX, Kuna, or Frida without a concrete demonstrated requirement. Preserve original APK/library and research data. The user has stated that Ubuntu/WSL2 and tools installed solely for this research should be removed at project end while pre-existing programs/files remain; this is a future cleanup request, not permission to clean anything now. Establish provenance, dependencies, and preserve data before any such removal; obtain authorization if there is risk to other software/data.

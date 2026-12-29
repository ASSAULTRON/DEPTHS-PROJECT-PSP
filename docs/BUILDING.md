# Building DEPTHS

## Requirements
- Working PSPSDK installation and PSP cross-compiler.
- PSPSDK environment variable pointing to the SDK.
- GNU Make.
- PPSSPP or a PSP for runtime testing.

## Build
From the repository root:
```sh
echo "$PSPSDK"
make clean
make
```
A successful build should produce EBOOT.PBP.

## Test in PPSSPP
1. Place EBOOT.PBP in a folder such as PSP/GAME/DEPTHS/.
2. Browse the homebrew list and launch DEPTHS.
3. Confirm the title screen appears and controller input responds.

## Troubleshooting
- If build.mak cannot be found, check PSPSDK.
- If the compiler is missing, verify the PSPSDK toolchain is on PATH.
- If PPSSPP does not list the game, verify folder structure and EBOOT.PBP filename.
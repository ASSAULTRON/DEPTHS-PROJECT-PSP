# DEPTHS — PSP Survival Project

DEPTHS is an independent PSP homebrew survival game inspired by the systemic, turn-based survival sandbox design of Cataclysm: Dark Days Ahead.

## Direction
- Faithful survival-sandbox gameplay adapted to PSP hardware.
- Hybrid presentation: readable 2D tiles and UI with selective depth, lighting, and animation.
- C99-style C with PSPSDK.
- Target display: 480×272.

## Project principles
1. Systems before spectacle: movement, turns, inventory, needs, crafting, combat, and world interaction.
2. UI inspection does not consume a turn; meaningful world actions do.
3. Keep simulation logic separate from PSP-specific rendering and input.
4. Use small, testable milestones and profile memory before expanding world size.

## Planned structure
- src/ — game source
- docs/ — architecture and roadmap
- build/ — build and testing notes
- Makefile — PSPSDK build definition

## First milestone
Boot a PSP application, initialize controller input, and show a DEPTHS title/status screen. Then build a small tile map and player movement.

## Build
Install PSPSDK, set the PSPSDK environment variable, then run `make` from the repository root. See docs/BUILDING.md.

## Notice
This is an independent fan project, not affiliated with or endorsed by the creators of Cataclysm: Dark Days Ahead. Third-party code and assets must retain their own licenses and notices. No project-wide license has been selected yet.
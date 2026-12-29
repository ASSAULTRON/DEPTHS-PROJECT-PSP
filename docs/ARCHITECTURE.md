# DEPTHS Architecture

## Runtime layers
1. Platform: PSP startup, controller polling, timing, filesystem, and platform services.
2. Presentation: tile map, sprites, menus, text, animation, and effects. Presentation does not own game rules.
3. Game: world state, player state, actions, turn progression, and simulation rules. Keep this portable C where practical.
4. Content: item, terrain, recipe, creature, and map-generation definitions. Move these into data files as formats stabilize.

## Initial world model
Start with a bounded 2D tile grid. Store terrain separately from entities so a creature, item, and player can occupy or interact with the same cell. Use integer coordinates and explicit map bounds.

## Turn model
A valid world action spends action time and advances simulation. UI navigation and inspection do not. Rendering is independent of turn progression.

## Development order
1. Grid coordinates and test map.
2. Player movement and collision.
3. Turn scheduler.
4. Visibility and field of view.
5. Items and inventory.
6. Player needs and status.
7. Creatures and simple AI.
8. Combat and damage.
9. Loot, crafting, and interaction.
10. Save/load and procedural map expansion.

## Hybrid presentation
Use crisp 2D tiles as the foundation. Add depth through layering, shadows, palette changes, and restrained effects. Keep a debug/text mode available. Profile before adding expensive effects.

## PSP constraints
- Target 480×272.
- Prefer predictable memory use and fixed-size structures in hot paths.
- Avoid per-frame heap allocation.
- Measure simulation and rendering separately.
- Test in PPSSPP, then validate on PSP hardware when available.

## Planned source layout
```
src/
  main.c
  game/
  platform/
  render/
  data/
docs/
build/
```

## Engineering rules
Use small modules, explicit limits, checked array bounds, and clear ownership. Keep PSP-specific calls out of portable simulation code.
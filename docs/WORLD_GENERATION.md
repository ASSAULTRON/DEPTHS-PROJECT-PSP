# First Procedural World Generator

## Current milestone

The first generator creates a compact 41 x 17 overworld using a supplied 32-bit seed.

Implemented terrain symbols:

- `. ` open field
- `T` forest
- `~` river
- `,` river bank
- `=` road
- `H` building plot
- `@` player

## Determinism

The generator uses a coordinate hash rather than the C library random-number generator. Terrain at a coordinate is derived from the world seed and that coordinate. Generation therefore does not depend on the order in which tiles are requested.

The same seed produces the same map. A different seed changes forest patches, river bends and road bends.

## Current limitations

This is a foundation, not yet CDDA-scale generation:

- The world is currently one small map, not an endless overmap.
- The town is a simple street-and-building-plot pattern.
- Building plots are not yet explorable interiors.
- Rivers and roads are simplified.
- There is no save/load or generated-area persistence yet.
- The seed is currently a compile-time constant in `src/main.c`.

## Next steps

1. Add a seed selection / new-world flow.
2. Split the world into deterministic chunks so the map can expand beyond one screen.
3. Generate connected overmap regions and multiple settlements.
4. Add local map generation for building interiors and special locations.
5. Persist player changes separately from deterministic base terrain.

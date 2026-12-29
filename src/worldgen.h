#ifndef DEPTHS_WORLDGEN_H
#define DEPTHS_WORLDGEN_H

#define WORLD_WIDTH 41
#define WORLD_HEIGHT 17

typedef struct {
    char tiles[WORLD_HEIGHT][WORLD_WIDTH + 1];
    unsigned int seed;
} WorldMap;

/* Generate the same map every time the same seed is supplied. */
void worldgen_generate(WorldMap *world, unsigned int seed);

#endif

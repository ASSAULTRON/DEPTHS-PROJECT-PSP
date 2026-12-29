#include "worldgen.h"

/*
 * Small deterministic coordinate hash.
 * It deliberately has no dependency on libc rand(), so generation is
 * reproducible across runs and independent of call order.
 */
static unsigned int hash2d(unsigned int seed, int x, int y)
{
    unsigned int h = seed;
    h ^= (unsigned int)x * 0x9E3779B1u;
    h ^= (unsigned int)y * 0x85EBCA77u;
    h ^= h >> 16;
    h *= 0x7FEB352Du;
    h ^= h >> 15;
    h *= 0x846CA68Bu;
    h ^= h >> 16;
    return h;
}

static int abs_int(int value)
{
    return value < 0 ? -value : value;
}

static int river_y(unsigned int seed, int x)
{
    int segment = x / 5;
    int bend = (int)(hash2d(seed ^ 0xA341316Cu, segment, 91) % 5u) - 2;
    return WORLD_HEIGHT / 2 + bend;
}

static int road_y(unsigned int seed, int x)
{
    int segment = x / 7;
    int bend = (int)(hash2d(seed ^ 0xC8013EA4u, segment, 17) % 3u) - 1;
    return WORLD_HEIGHT / 4 + bend;
}

static int is_forest(unsigned int seed, int x, int y)
{
    int cell_x = x / 4;
    int cell_y = y / 3;
    unsigned int patch = hash2d(seed ^ 0xAD90777Du, cell_x, cell_y);
    unsigned int detail = hash2d(seed ^ 0x7E95761Eu, x, y);

    /* Large patches establish geography; detail breaks up their edges. */
    if ((patch % 100u) < 43u && (detail % 100u) < 79u) return 1;
    if ((patch % 100u) < 25u && (detail % 100u) < 94u) return 1;
    return 0;
}

static int is_town_building(int x, int y)
{
    int local_x = x - (WORLD_WIDTH * 2 / 3 - 5);
    int local_y = y - (WORLD_HEIGHT / 2 - 3);

    if (local_x < 0 || local_x > 10 || local_y < 0 || local_y > 6)
        return 0;

    /* A compact street grid with building plots between the streets. */
    if (local_x == 0 || local_x == 5 || local_x == 10 ||
        local_y == 0 || local_y == 3 || local_y == 6)
        return 0;

    return 1;
}

void worldgen_generate(WorldMap *world, unsigned int seed)
{
    int x, y;

    if (!world) return;
    world->seed = seed;

    for (y = 0; y < WORLD_HEIGHT; ++y) {
        for (x = 0; x < WORLD_WIDTH; ++x) {
            char tile = is_forest(seed, x, y) ? 'T' : '.';
            int ry = river_y(seed, x);
            int road = road_y(seed, x);

            /* Water is laid down before roads and the settlement. */
            if (abs_int(y - ry) == 0) tile = '~';
            else if (abs_int(y - ry) == 1 &&
                     (hash2d(seed, x, y) % 3u == 0u)) tile = ',';

            if (y == road || (y == road - 1 &&
                (hash2d(seed ^ 0xB5297A4Du, x, y) % 5u == 0u)))
                tile = '=';

            if (is_town_building(x, y)) tile = 'H';

            /* Keep the town's central street open and connect it to the road. */
            if (x >= WORLD_WIDTH * 2 / 3 - 5 &&
                x <= WORLD_WIDTH * 2 / 3 + 5 &&
                (y == WORLD_HEIGHT / 2 - 3 ||
                 y == WORLD_HEIGHT / 2 ||
                 y == WORLD_HEIGHT / 2 + 3))
                tile = '=';

            world->tiles[y][x] = tile;
        }
        world->tiles[y][WORLD_WIDTH] = '\0';
    }

    /* A guaranteed crossing links the road to the far side of the river. */
    {
        int crossing_x = WORLD_WIDTH / 3;
        int ry = river_y(seed, crossing_x);
        int road = road_y(seed, crossing_x);
        int low = ry < road ? ry : road;
        int high = ry > road ? ry : road;
        for (y = low; y <= high; ++y)
            world->tiles[y][crossing_x] = '=';
    }
}

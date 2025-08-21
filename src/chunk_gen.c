#include "chunk.h"

char*** chunk_place_block(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        if (x >= 0 && x < width && y >= 0 &&
        y < height && z >= 0 && z < depth) {
            chunk[x][y][z] = block;
            return chunk;
        }
        return chunk;
}

int minim(int x, int y) {
    if (x < y) {
        return x;
    }
    return y;
}

int maxim(int x, int y) {
    if (x > y) {
        return x;
    }
    return y;
}

char*** chunk_fill_cuboid(
    char*** chunk, int width, int height, int depth,
    int x0, int y0, int z0, int x1, int y1, int z1, char block) {
        for (int i = minim(x0, x1); i <= maxim(x0, x1); i++) {
            for (int j = minim(y0, y1); j <= maxim(y0, y1); j++) {
                for (int k = minim(z0, z1);
                k <= maxim(z0, z1); k++) {
                    chunk_place_block(chunk, width,
                    height, depth, i, j, k, block);
                }
            }
        }
        return chunk;
}

char*** chunk_fill_sphere(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, double radius, char block) {
        for (int i = (int)(x - radius - 1); i <= (int) (x + radius + 1); i++) {
            for (int j = (int)(y - radius - 1);
            j <= (int) (y + radius + 1); j++) {
                for (int k = (int)(z - radius - 1);
                k <= (int) (z + radius + 1); k++)
                    if ((i - x) * (i - x) +
                    (j - y) * (j - y) + (k - z) * (k - z) <= radius * radius) {
                        chunk_place_block(chunk, width,
                        height, depth, i, j, k, block);
                    }
            }
        }
        return chunk;
}

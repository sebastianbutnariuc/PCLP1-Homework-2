#include "chunk.h"
#include <stdio.h>
#include <stdlib.h>

int verificare(int x, int y, int z, int width, int height, int depth) {
    if (x >= 0 && x < width && y >= 0 &&
        y < height && z >= 0 && z < depth) {
            return 1;
        }
        return 0;
}

char*** chunk_shell(
    char*** chunk, int width, int height, int depth,
    char target_block, char shell_block) {
        char*** adjuncta = 0;
        adjuncta = malloc(width * sizeof(char**));
        if (!adjuncta) {
            return 0;
        }
        for (int i = 0; i < width; i++) {
            adjuncta[i] = malloc(height * sizeof(char*));
            if (!adjuncta[i]) {
                for (int j = 0; j < i; j++) {
                    free(adjuncta[j]);
                }
                free(adjuncta);
                return 0;
            }
            for (int j = 0; j < height; j++) {
                adjuncta[i][j] = malloc(depth * sizeof(char));
                if (!adjuncta[i][j]) {
                    for (int k = 0; k < j; k++) {
                        free(adjuncta[i][k]);
                    }
                    free(adjuncta[i]);
                    for (int l = 0; l < i; l++) {
                        for (int k = 0; k < height; k++) {
                            free(adjuncta[l][k]);
                        }
                        free(adjuncta[l]);
                    }
                    free(adjuncta);
                    return 0;
                }
                for (int k = 0; k < depth; k++) {
                    if (chunk[i][j][k] == target_block) {
                        adjuncta[i][j][k] = 1;
                    } else {
                        adjuncta[i][j][k] = 0;
                    }
                }
            }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                for (int k = 0; k < depth; k++) {
                    if (adjuncta[i][j][k] == 1) {
                        for (int ii = -1; ii <= 1; ii++) {
                            for (int jj = -1; jj <= 1; jj++) {
                                for (int kk = -1; kk <= 1; kk++) {
                                    if (ii == 0) {
                                        if (verificare(i + ii,
                                        j + jj, k + kk, width,
                                        height, depth) &&
                                        adjuncta[i + ii][j + jj][k + kk] != 1) {
                                            chunk_place_block(chunk,
                                            width, height,
                                            depth, i + ii, j + jj,
                                            k + kk, shell_block);
                                    }
                                    } else if (jj == 0) {
                                        if (verificare(i + ii,
                                        j + jj, k + kk, width,
                                        height, depth) &&
                                        adjuncta[i + ii][j + jj][k + kk] != 1) {
                                            chunk_place_block(chunk,
                                            width, height, depth,
                                            i + ii, j + jj,
                                            k + kk, shell_block);
                                    }
                                    } else if (kk == 0) {
                                        if (verificare(i + ii,
                                        j + jj, k + kk, width, height,
                                        depth) &&
                                        adjuncta[i + ii][j + jj][k + kk] != 1) {
                                            chunk_place_block(chunk, width,
                                            height, depth, i + ii, j + jj,
                                            k + kk, shell_block);
                                    }
                                    }
                                }
                            }
                        }
                    }
                }
                }
        }
        for (int i = 0; i < width; i++) {
            for (int j = 0; j < height; j++) {
                free(adjuncta[i][j]);
            }
            free(adjuncta[i]);
        }
        free(adjuncta);
        return chunk;
}

void rezolvare(char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block, char target_block) {
        if (x < 0 || x >= width || z < 0 || z >= depth) {
            return;
        }
        if (chunk[x][y][z] == block || chunk[x][y][z] != target_block) {
            return;
        }

        chunk[x][y][z] = block;

        rezolvare(chunk, width,
        height, depth, x + 1, y, z, block, target_block);
        rezolvare(chunk, width,
        height, depth, x - 1, y, z, block, target_block);
        rezolvare(chunk, width,
        height, depth, x, y, z + 1, block, target_block);
        rezolvare(chunk, width,
        height, depth, x, y, z - 1, block, target_block);
}

char*** chunk_fill_xz(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        char target_block = chunk[x][y][z];
        rezolvare(chunk, width, height, depth, x, y, z, block, target_block);
        return chunk;
}

void fill_3d(char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block, char target_block) {
        if (x < 0 || x >= width || z < 0 || z >= depth || y < 0 ||
        y >= height) {
            return;
        }
        if (chunk[x][y][z] == block || chunk[x][y][z] != target_block) {
            return;
        }

        chunk[x][y][z] = block;

        fill_3d(chunk, width,
        height, depth, x + 1, y, z, block, target_block);
        fill_3d(chunk, width,
        height, depth, x - 1, y, z, block, target_block);
        fill_3d(chunk, width,
        height, depth, x, y, z + 1, block, target_block);
        fill_3d(chunk, width,
        height, depth, x, y, z - 1, block, target_block);
        fill_3d(chunk, width,
        height, depth, x, y + 1, z, block, target_block);
        fill_3d(chunk, width,
        height, depth, x, y - 1, z, block, target_block);
}

char*** chunk_fill(
    char*** chunk, int width, int height, int depth,
    int x, int y, int z, char block) {
        char target_block = chunk[x][y][z];
        fill_3d(chunk, width, height, depth, x, y, z, block, target_block);
        return chunk;
}

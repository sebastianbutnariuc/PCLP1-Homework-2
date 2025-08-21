#include "chunk.h"
#include <stdlib.h>
#include <limits.h>

char ***chunk_rotate_y(
    char ***chunk, int width, int height, int depth) {
    int width_nou = depth, depth_nou = width, height_nou = height;
    char ***chunk_nou = 0;
    chunk_nou = malloc(width_nou * sizeof(char **));
    if (!chunk_nou) {
        return 0;
    }
    for (int i = 0; i < width_nou; i++) {
        chunk_nou[i] = malloc(height * sizeof(char *));
        if (!chunk_nou[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk_nou[j]);
            }
            free(chunk_nou);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk_nou[i][j] = malloc(depth_nou * sizeof(char));
            if (!chunk_nou[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk_nou[i][k]);
                }
                free(chunk_nou[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk_nou[l][k]);
                    }
                    free(chunk_nou[l]);
                }
                free(chunk_nou);
                return 0;
            }
            for (int k = 0; k < depth_nou; k++) {
                chunk_nou[i][j][k] = 0;
            }
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                chunk_nou[width_nou - k - 1][j][i] = chunk[i][j][k];
            }
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk[i][j]);
        }
        free(chunk[i]);
    }
    free(chunk);
    return chunk_nou;
}

void fill_3d_special(char ***chunk, int width, int height, int depth,
                     int x, int y, int z, char block) {
    if (x < 0 || x >= width || z < 0 || z >= depth || y < 0 ||
        y >= height) {
        return;
    }
    if (chunk[x][y][z] == block || chunk[x][y][z] == 0) {
        return;
    }

    chunk[x][y][z] = block;

    fill_3d_special(chunk, width,
                    height, depth, x + 1, y, z, block);
    fill_3d_special(chunk, width,
                    height, depth, x - 1, y, z, block);
    fill_3d_special(chunk, width,
                    height, depth, x, y, z + 1, block);
    fill_3d_special(chunk, width,
                    height, depth, x, y, z - 1, block);
    fill_3d_special(chunk, width,
                    height, depth, x, y + 1, z, block);
    fill_3d_special(chunk, width,
                    height, depth, x, y - 1, z, block);
}

void parcurgere(char ***chunk_nou, char ***chunk, int width,
                int height, int depth, char *nr_corpuri) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk_nou[i][j][k]
                < 4 && chunk_nou[i][j][k] > 0 && *nr_corpuri < CHAR_MAX) {
                    fill_3d_special(chunk_nou, width,
                                    height, depth, i, j, k, *nr_corpuri);
                    (*nr_corpuri)++;
                }
            }
        }
    }
}

int verificare_cadere(char ***chunk, int width,
                      int height, int depth, char corps) {
    // returneza 1 daca poate cadea
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk[i][j][k] == corps) {
                    if (j == 0) {
                        return 0;
                    } else if (chunk[i][j - 1][k] == corps ||
                             chunk[i][j - 1][k] == 0) {
                        continue;
                    } else {
                        return 0;
                    }
                }
            }
        }
    }
    return 1;
}

void fill_3d_plus(char ***chunk, int width, int height, int depth,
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

void parcurgere_2(char ***chunk_nou, char ***chunk, int width,
                  int height, int depth, char *nr_corpuri) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk_nou[i][j][k] < 4 &&
                chunk_nou[i][j][k] != 0 && *nr_corpuri < CHAR_MAX) {
                    fill_3d_plus(chunk_nou, width,
                    height, depth, i, j, k, *nr_corpuri, chunk[i][j][k]);
                    if (!verificare_cadere(chunk_nou, width, height,
                                           depth, *nr_corpuri)) {
                        fill_3d_plus(chunk_nou, width,
                        height, depth, i, j, k, chunk[i][j][k], *nr_corpuri);
                    } else {
                        (*nr_corpuri)++;
                    }
                }
            }
        }
    }
}

int verificare_posibilitate(char ***chunk, int width,
                            int height, int depth) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk[i][j][k] != 0 && chunk[i][j][k] != CHAR_MAX) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

void make_corps_unreachable(char ***chunk, int width,
                            int height, int depth, char corps) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk[i][j][k] == corps) {
                    chunk[i][j][k] = CHAR_MAX;
                }
            }
        }
    }
}

void cazi(char ***chunk, char ***chunk_adjunct,
          int width, int height, int depth, char corps) {
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                if (chunk_adjunct[i][j][k] == corps) {
                    char aux = chunk_adjunct[i][j][k];
                    chunk_adjunct[i][j][k] = chunk_adjunct[i][j - 1][k];
                    chunk_adjunct[i][j - 1][k] = aux;
                    aux = chunk[i][j][k];
                    chunk[i][j][k] = chunk[i][j - 1][k];
                    chunk[i][j - 1][k] = aux;
                }
            }
        }
    }
}

void eliminare_spatiu(char ***chunk, int width, int *height, int depth) {
    int i = 0, j = 0, k = 0, nr = 0;
    for (j = *height - 1; j >= 0; j--) {
        for (i = 0; i < width; i++) {
            for (k = 0; k < depth; k++) {
                if (chunk[i][j][k] != 0) {
                    break;
                }
            }
            if (k == depth) {
                continue;
            } else {
                break;
            }
        }
        if (i == width) {
            nr++;
        } else {
            break;
        }
    }
    (*height) -= nr;
}

char ***chunk_apply_gravity(
    char ***chunk, int width, int height, int depth, int *new_height) {
    char corps = 4;

    char ***chunk1 = malloc(width * sizeof(char **));
    if (!chunk1) {
        return 0;
    }
    for (int i = 0; i < width; i++) {
        chunk1[i] = malloc(height * sizeof(char *));
        if (!chunk1[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk1[j]);
            }
            free(chunk1);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk1[i][j] = malloc(depth * sizeof(char));
            if (!chunk1[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk1[i][k]);
                }
                free(chunk1[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk1[l][k]);
                    }
                    free(chunk1[l]);
                }
                free(chunk1);
                return 0;
            }
            for (int k = 0; k < depth; k++) {
                chunk1[i][j][k] = chunk[i][j][k];
            }
        }
    }
    parcurgere_2(chunk1, chunk,
                 width, height, depth, &corps);

    for (char i = 4; i < corps; i++) {
        while (verificare_cadere(chunk1,
                                 width, height, depth, i)) {
            cazi(chunk, chunk1, width, height, depth, i);
        }
    }
    corps = 4;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk1[i][j]);
        }
        free(chunk1[i]);
    }
    free(chunk1);
    chunk1 = 0;

    char ***chunk2 = malloc(width * sizeof(char **));
    if (!chunk2) {
        return 0;
    }
    for (int i = 0; i < width; i++) {
        chunk2[i] = malloc(height * sizeof(char *));
        if (!chunk2[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk2[j]);
            }
            free(chunk2);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk2[i][j] = malloc(depth * sizeof(char));
            if (!chunk2[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk2[i][k]);
                }
                free(chunk2[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk2[l][k]);
                    }
                    free(chunk2[l]);
                }
                free(chunk2);
                return 0;
            }
            for (int k = 0; k < depth; k++) {
                chunk2[i][j][k] = chunk[i][j][k];
            }
        }
    }

    parcurgere(chunk2, chunk, width, height, depth, &corps);
    for (char i = 4; i < corps; i++) {
        while (verificare_cadere(chunk2,
                                 width, height, depth, i)) {
            cazi(chunk, chunk2, width, height, depth, i);
        }
    }
    corps = 4;
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk2[i][j]);
        }
        free(chunk2[i]);
    }
    free(chunk2);

    char ***chunk3 = malloc(width * sizeof(char **));
    if (!chunk3) {
        return 0;
    }
    for (int i = 0; i < width; i++) {
        chunk3[i] = malloc(height * sizeof(char *));
        if (!chunk3[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk3[j]);
            }
            free(chunk3);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk3[i][j] = malloc(depth * sizeof(char));
            if (!chunk3[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk3[i][k]);
                }
                free(chunk3[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk3[l][k]);
                    }
                    free(chunk3[l]);
                }
                free(chunk3);
                return 0;
            }
            for (int k = 0; k < depth; k++) {
                chunk3[i][j][k] = chunk[i][j][k];
            }
        }
    }
    parcurgere_2(chunk3, chunk,
                 width, height, depth, &corps);

    for (char i = 4; i < corps; i++) {
        while (verificare_cadere(chunk3,
                                 width, height, depth, i)) {
            cazi(chunk, chunk3, width, height, depth, i);
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk3[i][j]);
        }
        free(chunk3[i]);
    }
    free(chunk3);
    corps = 4;

    char ***chunk4 = malloc(width * sizeof(char **));
    if (!chunk4) {
        return 0;
    }
    for (int i = 0; i < width; i++) {
        chunk4[i] = malloc(height * sizeof(char *));
        if (!chunk4[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk4[j]);
            }
            free(chunk4);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk4[i][j] = malloc(depth * sizeof(char));
            if (!chunk4[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk4[i][k]);
                }
                free(chunk4[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk4[l][k]);
                    }
                    free(chunk4[l]);
                }
                free(chunk4);
                return 0;
            }
            for (int k = 0; k < depth; k++) {
                chunk4[i][j][k] = chunk[i][j][k];
            }
        }
    }
    parcurgere_2(chunk4, chunk,
                 width, height, depth, &corps);

    for (char i = 4; i < corps; i++) {
        while (verificare_cadere(chunk4,
                                 width, height, depth, i)) {
            cazi(chunk, chunk4, width, height, depth, i);
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk4[i][j]);
        }
        free(chunk4[i]);
    }
    free(chunk4);
    corps = 4;
    char ***chunk5 = malloc(width * sizeof(char **));
    if (!chunk5) {
        return 0;
    }
    for (int i = 0; i < width; i++) {
        chunk5[i] = malloc(height * sizeof(char *));
        if (!chunk5[i]) {
            for (int j = 0; j < i; j++) {
                free(chunk5[j]);
            }
            free(chunk5);
            return 0;
        }
        for (int j = 0; j < height; j++) {
            chunk5[i][j] = malloc(depth * sizeof(char));
            if (!chunk5[i][j]) {
                for (int k = 0; k < j; k++) {
                    free(chunk5[i][k]);
                }
                free(chunk5[i]);
                for (int l = 0; l < i; l++) {
                    for (int k = 0; k < height; k++) {
                        free(chunk5[l][k]);
                    }
                    free(chunk5[l]);
                }
                free(chunk5);
                return 0;
            }
            for (int k = 0; k < depth; k++) {
                chunk5[i][j][k] = chunk[i][j][k];
            }
        }
    }
    parcurgere_2(chunk5, chunk,
                 width, height, depth, &corps);
    for (char i = 4; i < corps; i++) {
        while (verificare_cadere(chunk5,
                                 width, height, depth, i)) {
            cazi(chunk, chunk5, width, height, depth, i);
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk5[i][j]);
        }
        free(chunk5[i]);
    }
    free(chunk5);
    *new_height = height;
    eliminare_spatiu(chunk, width, new_height, depth);
    char*** chunk_final = malloc(width * sizeof(char**));
    for (int i = 0; i < width; i++) {
        chunk_final[i] = malloc(*new_height * sizeof(char*));
        for (int j = 0; j < *new_height; j++) {
            chunk_final[i][j] = malloc(depth * sizeof(char));
            for (int k = 0; k < depth; k++) {
                chunk_final[i][j][k] = chunk[i][j][k];
            }
        }
    }
    for (int i = 0; i < width; i++) {
        for (int j = 0; j < height; j++) {
            free(chunk[i][j]);
        }
        free(chunk[i]);
    }
    free(chunk);
    return chunk_final;
}

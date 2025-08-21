#include "chunk.h"
#include <stdlib.h>
#define MAX_BLOCKS 4096
#define BIG_ORDER 256
#define MAX_BYTE 255
#define BLOCK_POSITION 6
#define CODE 1
#define CODE_POSITION 5
#define LITTLE_MAX 32
#define MAX_ON_FIRST 15

unsigned char* chunk_encode(
    char*** chunk, int width, int height, int depth,
    int* length) {
        *length = 1;
        unsigned short currNmbBlocks = 0;
        char current_block = chunk[0][0][0];
        unsigned char* chunk_code = 0;
        chunk_code = malloc ((*length) * sizeof(unsigned char));
        if (!chunk_code) {
            return 0;
        }
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth ; k++) {
                for (int i = 0; i < width; i++) {
                    if (chunk[i][j][k] == current_block
                    && currNmbBlocks < MAX_BLOCKS) {
                        currNmbBlocks++;
                    } else if (currNmbBlocks < LITTLE_MAX) {
                        chunk_code[*length - 1] =
                        (unsigned char)(current_block << BLOCK_POSITION)
                        + currNmbBlocks;
                        current_block = chunk[i][j][k];
                        currNmbBlocks = 1;
                        (*length)++;
                        chunk_code = realloc(chunk_code,
                        (*length) * sizeof(unsigned char));
                        if (!chunk_code) {
                            free(chunk_code);
                            return 0;
                        }
                    } else if (currNmbBlocks < MAX_BLOCKS) {
                        (*length)++;
                        chunk_code = realloc(chunk_code, (*length)
                        * sizeof(unsigned char));
                        if (!chunk_code) {
                            free(chunk_code);
                            return 0;
                        }
                        chunk_code[*length - 2] = currNmbBlocks / BIG_ORDER +
                        (unsigned char)(current_block << BLOCK_POSITION)
                        + (CODE << CODE_POSITION);
                        chunk_code[*length - 1] = currNmbBlocks -
                        BIG_ORDER * (currNmbBlocks / BIG_ORDER);
                        current_block = chunk[i][j][k];
                        currNmbBlocks = 1;
                        (*length)++;
                        chunk_code = realloc(chunk_code,
                        (*length) * sizeof(unsigned char));
                        if (!chunk_code) {
                            free(chunk_code);
                            return 0;
                        }
                    } else {
                        (*length)++;
                        chunk_code = realloc(chunk_code,
                        (*length) * sizeof(unsigned char));
                        if (!chunk_code) {
                            free(chunk_code);
                            return 0;
                        }
                        chunk_code[*length - 2] = MAX_ON_FIRST +
                        (unsigned char)(current_block << BLOCK_POSITION)
                        + (CODE << CODE_POSITION);
                        chunk_code[*length - 1] = MAX_BYTE;
                        currNmbBlocks = 2;
                        (*length)++;
                        chunk_code = realloc(chunk_code,
                        (*length) * sizeof(unsigned char));
                        if (!chunk_code) {
                            free(chunk_code);
                            return 0;
                        }
                    }
                }
            }
        }
        if (currNmbBlocks < LITTLE_MAX) {
            chunk_code[*length - 1] =
            (unsigned char)(current_block << BLOCK_POSITION)
            + currNmbBlocks;
            (*length)++;
        } else if (currNmbBlocks < MAX_BLOCKS) {
            (*length)++;
            chunk_code = realloc(chunk_code, (*length)
            * sizeof(unsigned char));
            if (!chunk_code) {
                free(chunk_code);
                return 0;
            }
            chunk_code[*length - 2] = currNmbBlocks / BIG_ORDER +
            (unsigned char)(current_block << BLOCK_POSITION)
            + (CODE << CODE_POSITION);
            chunk_code[*length - 1] = currNmbBlocks -
            BIG_ORDER * (currNmbBlocks / BIG_ORDER);
            (*length)++;
        } else {
            (*length)++;
            chunk_code = realloc(chunk_code,
            (*length) * sizeof(unsigned char));
            if (!chunk_code) {
                free(chunk_code);
                return 0;
            }
            chunk_code[*length - 2] = MAX_ON_FIRST +
            (unsigned char)(current_block << BLOCK_POSITION)
            + (CODE << CODE_POSITION);
            chunk_code[*length - 1] = MAX_BYTE;
            (*length)++;
            chunk_code = realloc(chunk_code,
            (*length) * sizeof(unsigned char));
            if (!chunk_code) {
                free(chunk_code);
                return 0;
            }
            chunk_code[*length - 1] = MAX_BLOCKS - currNmbBlocks;
            (*length)++;
        }
        (*length)--;
        chunk_code = realloc(chunk_code,
        (*length) * sizeof(unsigned char));
        if (!chunk_code) {
            free(chunk_code);
            return 0;
        }
        return chunk_code;
}

void free_chunk(char*** chunk, int width, int height) {
    if (!chunk) return;
    for (int i = 0; i < width; i++) {
        if (!chunk[i]) continue;
        for (int j = 0; j < height; j++) {
            free(chunk[i][j]);
        }
        free(chunk[i]);
    }
    free(chunk);
}

char*** chunk_decode(
    unsigned char* code, int width, int height, int depth) {
        int indice = 0;
        char* p = malloc(width * depth * height * sizeof(char));
        if (!p) {
            return 0;
        }
        for (int i = 0; indice < width * depth * height; i++) {
            if ((code[i] & LITTLE_MAX) == 0) {
                for (int j = 0; j < (code[i] & (LITTLE_MAX - 1)); j++) {
                    p[indice++] = (char)(code[i] >> BLOCK_POSITION);
                }
            } else {
                char block = (char)(code[i] >> BLOCK_POSITION);
                for (int j = 0; j < (code[i] & MAX_ON_FIRST) * BIG_ORDER; j++) {
                    p[indice++] = block;
                }
                i++;
                for (int j = 0; j < code[i]; j++) {
                    p[indice++] = block;
                }
            }
        }

        indice = 0;
        char*** chunk = malloc(width * sizeof(char**));
        if (!chunk) {
            free(p);
            return 0;
        }
        for (int i = 0; i < width; i++) {
            chunk[i] = malloc(height * sizeof(char*));
            if (!chunk[i]) {
                free_chunk(chunk, i, height);;
                free(p);
                return 0;
            }
            for (int j = 0; j < height; j++) {
                chunk[i][j] = malloc(depth * sizeof(char));
                if (!chunk[i][j]) {
                    free_chunk(chunk, i + 1, height);
                    free(p);
                    return 0;
                }
            }
        }
        for (int j = 0; j < height; j++) {
            for (int k = 0; k < depth; k++) {
                for (int i = 0; i < width; i++) {
                    chunk[i][j][k] = p[indice++];
                }
            }
        }
        free(p);
        p = 0;

        return chunk;
}

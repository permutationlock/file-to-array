/*
 * Copyright (c) 2025 Daniel Aven Bross
 * 
 * Permission is hereby granted, free of charge, to any person obtaining a copy of
 * this software and associated documentation files (the "Software"), to deal in
 * the Software without restriction, including without limitation the rights to
 * use, copy, modify, merge, publish, distribute, sublicense, and/or sell copies of
 * the Software, and to permit persons to whom the Software is furnished to do so.
 * 
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS
 * FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR
 * COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER
 * IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
 * CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
 */

#include <assert.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, const char **argv) {
    if (argc != 2) {
        printf("USAGE: file-to-array filename\n");
        return 0;
    }

    const char *fname = argv[1];

    FILE *file = fopen(fname, "rb");
    if (file == NULL) {
        fprintf(stderr, "'fopen' failed to open '%s'\n", fname);
        return 1;
    }

    int error = fseek(file, 0L, SEEK_END);
    if (error != 0) {
        fprintf(stderr, "'fseek' failed to seek to end of file\n");
        return 1;
    }

    long len = ftell(file);
    if (len <= 0) {
        fprintf(stderr, "'ftell' failed to get file size\n");
        return 1;
    }

    rewind(file);

    size_t buffer_len = ((size_t)(len - 1) / sizeof(uint32_t)) + 1;
    uint32_t *buffer = malloc(buffer_len * sizeof(uint32_t));
    if (buffer == NULL) {
        fprintf(stderr, "'malloc' failed to allocate %lu bytes\n", (unsigned long)buffer_len);
        return 1;
    }
    memset(buffer, 0, buffer_len);

    size_t bytes_read = fread((char *)buffer, 1, (size_t)len, file);
    if (bytes_read != (size_t)len) {
        fprintf(stderr, "'fread' failed to read file\n");
        return 1;
    }

    printf("size_t file_bytes = %ld;\n", len);
    printf("uint32_t file_contents[%ld] = {\n   ", buffer_len);

    size_t col = 0;
    for (size_t i = 0; i < bytes_read / sizeof(uint32_t); i += 1) {
        if (col == 6) {
            printf("\n   ");
            col = 0;
        }
        uint32_t chunk = buffer[i];
        printf(" 0x%08x,", chunk);
        col += 1;
    }
    printf("\n};\n");

    free(buffer);

    return 0;
}

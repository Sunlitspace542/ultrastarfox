#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

// Compile with -O2 for speed under DOS

#define OFFSET_UNIT 32L
#define COPY_BUFFER_SIZE 4096

static int parseOffset(const char *text, long *offset) {
    char *end;
    long value;

    errno = 0;
    value = strtol(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0' ||
        value < 0 || value > LONG_MAX / OFFSET_UNIT) {
        return 0;
    }

    *offset = value * OFFSET_UNIT;
    return 1;
}

static int copyData(FILE *source, FILE *destination, long dataSize) {
    unsigned char buffer[COPY_BUFFER_SIZE];

    while (dataSize > 0) {
        size_t bytesToCopy = dataSize > COPY_BUFFER_SIZE
            ? COPY_BUFFER_SIZE
            : (size_t)dataSize;
        size_t bytesRead = fread(buffer, 1, bytesToCopy, source);

        if (bytesRead != bytesToCopy) {
            fprintf(stderr, "Error reading input file\n");
            return 0;
        }
        if (fwrite(buffer, 1, bytesRead, destination) != bytesRead) {
            fprintf(stderr, "Error writing allcols.col\n");
            return 0;
        }

        dataSize -= (long)bytesRead;
    }

    return 1;
}

int main(int argc, char *argv[]) {
    FILE *sourceFile;
    FILE *destinationFile;
    long startOffset;
    long endOffset;
    long sourceSize;
    int success;

    if (argc != 4) {
        fprintf(stderr, "Usage: %s <file_name> <start_offset> <end_offset>\n", argv[0]);
        return EXIT_FAILURE;
    }

    if (!parseOffset(argv[2], &startOffset) || !parseOffset(argv[3], &endOffset) ||
        endOffset < startOffset) {
        fprintf(stderr, "Invalid offset range\n");
        return EXIT_FAILURE;
    }

    sourceFile = fopen(argv[1], "rb");
    if (sourceFile == NULL) {
        fprintf(stderr, "Error opening file: %s\n", argv[1]);
        return EXIT_FAILURE;
    }

    if (fseek(sourceFile, 0L, SEEK_END) != 0 ||
        (sourceSize = ftell(sourceFile)) < 0 ||
        endOffset > sourceSize ||
        fseek(sourceFile, startOffset, SEEK_SET) != 0) {
        fprintf(stderr, "Invalid range or error seeking in file: %s\n", argv[1]);
        fclose(sourceFile);
        return EXIT_FAILURE;
    }

    destinationFile = fopen("allcols.col", "r+b");
    if (destinationFile == NULL) {
        fprintf(stderr, "Error opening output file: allcols.col\n");
        fclose(sourceFile);
        return EXIT_FAILURE;
    }

    if (fseek(destinationFile, 0L, SEEK_END) != 0) {
        fprintf(stderr, "Error seeking in output file: allcols.col\n");
        fclose(sourceFile);
        fclose(destinationFile);
        return EXIT_FAILURE;
    }

    success = copyData(sourceFile, destinationFile, endOffset - startOffset);

    if (fclose(sourceFile) != 0) {
        fprintf(stderr, "Error closing input file: %s\n", argv[1]);
        success = 0;
    }
    if (fclose(destinationFile) != 0) {
        fprintf(stderr, "Error closing output file: allcols.col\n");
        success = 0;
    }
    if (!success) {
        return EXIT_FAILURE;
    }

    printf("%s stripped successfully.\n", argv[1]);
    return EXIT_SUCCESS;
}

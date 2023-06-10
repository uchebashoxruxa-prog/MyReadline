#include <fcntl.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>

int READLINE_READ_SIZE = 10;
char* storage = NULL;
int storage_index = 0;
int storage_size = 0;

void init_my_readline() {
    if (storage) {
        free(storage);
        storage = NULL;
    }
    storage_index = 0;
    storage_size = 0;
}

int read_chunk(int fd) {
    if (storage) {
        free(storage);
        storage = NULL;
    }
    storage = malloc(READLINE_READ_SIZE);
    int bytes_read = read(fd, storage, READLINE_READ_SIZE);
    storage_index = 0;
    storage_size = bytes_read;
    return bytes_read;
}

char* my_readline(int fd) {
    if (storage_index >= storage_size) {
        int bytes_read = read_chunk(fd);
        if (bytes_read <= 0) {
            return NULL;  // End-of-file or error
        }
    }

    int newline_index = -1;
    for (int i = storage_index; i < storage_size; i++) {
        if (storage[i] == '\n') {
            newline_index = i;
            break;
        }
    }

    int line_length = (newline_index >= 0) ? (newline_index - storage_index) : (storage_size - storage_index);
    char* line = malloc(line_length + 1);
    memcpy(line, storage + storage_index, line_length);
    line[line_length] = '\0';

    storage_index += line_length + 1;

    if (newline_index >= 0) {
        return line;  // Line with newline character
    } else {
        char* next_line = my_readline(fd);
        if (next_line == NULL) {
            free(storage);
            storage = NULL;
            storage_index = 0;
            storage_size = 0;
        }
        char* combined_line = malloc(line_length + 1 + strlen(next_line) + 1);
        strcpy(combined_line, line);
        strcat(combined_line, next_line);
        free(line);
        free(next_line);
        return combined_line;  // Combined line without newline character
    }
}

int main(int ac, char **av) {
    char *str = NULL;

    int fd = open("./file.txt", O_RDONLY);
    while ((str = my_readline(fd)) != NULL) {
        printf("%s\n", str);
        free(str);
    }
    close(fd);

    return 0;
}

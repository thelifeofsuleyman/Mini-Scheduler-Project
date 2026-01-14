#include "workload.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define CHUNK 16

// Check if a line is empty or a comment
static int skip_line(const char *s) {
    while (*s && isspace((unsigned char)*s)) ++s;
    return (*s == '\0' || *s == '#');
}

int load_workload(const char *path, WorkloadItem **items_out) {
    FILE *file = fopen(path, "r");
    if (!file) { perror(path); return -1; }

    size_t capacity = CHUNK, total = 0;
    WorkloadItem *list = malloc(capacity * sizeof *list);
    if (!list) { fclose(file); return -1; }

    char buffer[256];
    while (fgets(buffer, sizeof buffer, file)) {
        if (skip_line(buffer)) continue;
        WorkloadItem item;
        char temp_cmd[64];

        int fields = sscanf(buffer, "%d %d %d %d %d %63s %d",
                            &item.pid, &item.ppid, &item.ts, &item.tf,
                            &item.idle, temp_cmd, &item.prio);
        if (fields != 7) {
            fprintf(stderr, "Bad line (need 7 fields): %s", buffer);
            free(list); fclose(file); return -1;
        }

        strncpy(item.cmd, temp_cmd, sizeof item.cmd);
        item.cmd[sizeof item.cmd - 1] = '\0';
        item.duration = item.tf - item.ts;

        if (total == capacity) {
            capacity += CHUNK;
            list = realloc(list, capacity * sizeof *list);
            if (!list) { fclose(file); return -1; }
        }
        list[total++] = item;
    }

    fclose(file);
    *items_out = list;
    return (int)total;
}

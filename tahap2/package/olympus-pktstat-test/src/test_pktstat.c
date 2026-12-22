#include <stdio.h>
#include <stdlib.h>

int main(void) {
    FILE *fp = fopen("/proc/olympus_stats", "r");
    if (!fp) {
        perror("Gagal membuka /proc/olympus_stats (pastikan modul sudah di-insmod)");
        return 1;
    }

    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }

    fclose(fp);
    return 0;
}

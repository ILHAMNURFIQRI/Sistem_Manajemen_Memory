#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int start;
    int size;
    int free;              // 1 = free, 0 = used
    char process[20];
} Block;

Block memory[MAX];
int blockCount = 1;

void initMemory(int size) {
    memory[0].start = 0;
    memory[0].size = size;
    memory[0].free = 1;
    strcpy(memory[0].process, "-");
}

// Merge free blocks
void mergeBlocks() {
    for (int i = 0; i < blockCount - 1; i++) {
        if (memory[i].free && memory[i + 1].free) {
            memory[i].size += memory[i + 1].size;

            for (int j = i + 1; j < blockCount - 1; j++) {
                memory[j] = memory[j + 1];
            }
            blockCount--;
            i--;
        }
    }
}

// Split block for allocation
void splitBlock(int index, char name[], int size) {
    Block old = memory[index];

    memory[index].size = size;
    memory[index].free = 0;
    strcpy(memory[index].process, name);

    if (old.size > size) {
        for (int i = blockCount; i > index + 1; i--) {
            memory[i] = memory[i - 1];
        }
        memory[index + 1].start = old.start + size;
        memory[index + 1].size = old.size - size;
        memory[index + 1].free = 1;
        strcpy(memory[index + 1].process, "-");

        blockCount++;
    }
}

// First Fit
void allocateFirstFit(char name[], int size) {
    for (int i = 0; i < blockCount; i++) {
        if (memory[i].free && memory[i].size >= size) {
            splitBlock(i, name, size);
            printf("Proses dialokasikan (First Fit)\n");
            return;
        }
    }
    printf("Memori tidak cukup!\n");
}

// Best Fit
void allocateBestFit(char name[], int size) {
    int best = -1;

    for (int i = 0; i < blockCount; i++) {
        if (memory[i].free && memory[i].size >= size) {
            if (best == -1 || memory[i].size < memory[best].size) {
                best = i;
            }
        }
    }

    if (best != -1) {
        splitBlock(best, name, size);
        printf("Proses dialokasikan (Best Fit)\n");
    } else {
        printf("Memori tidak cukup!\n");
    }
}

// Worst Fit
void allocateWorstFit(char name[], int size) {
    int worst = -1;

    for (int i = 0; i < blockCount; i++) {
        if (memory[i].free && memory[i].size >= size) {
            if (worst == -1 || memory[i].size > memory[worst].size) {
                worst = i;
            }
        }
    }

    if (worst != -1) {
        splitBlock(worst, name, size);
        printf("Proses dialokasikan (Worst Fit)\n");
    } else {
        printf("Memori tidak cukup!\n");
    }
}

void deallocate() {
    char name[20];
    printf("Nama proses yang ingin dihapus: ");
    scanf("%s", name);

    for (int i = 0; i < blockCount; i++) {
        if (!memory[i].free && strcmp(memory[i].process, name) == 0) {
            memory[i].free = 1;
            strcpy(memory[i].process, "-");
            mergeBlocks();
            printf("Proses berhasil dihapus.\n");
            return;
        }
    }
    printf("Proses tidak ditemukan!\n");
}

void printMemory() {
    printf("\n=== KONDISI MEMORI ===\n");
    for (int i = 0; i < blockCount; i++) {
        printf("[%s | start=%d | size=%d | %s]\n",
               memory[i].process,
               memory[i].start,
               memory[i].size,
               memory[i].free ? "FREE" : "USED");
    }
}

int main() {
    int memSize;
    printf("Masukkan ukuran memori: ");
    scanf("%d", &memSize);

    initMemory(memSize);

    while (1) {
        int menu;
        printf("\n===== MENU =====\n");
        printf("1. Alokasi Proses\n");
        printf("2. Dealokasi Proses\n");
        printf("3. Tampilkan Memori\n");
        printf("4. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &menu);

        if (menu == 1) {
            char name[20];
            int size, method;

            printf("Nama proses: ");
            scanf("%s", name);

            printf("Ukuran proses: ");
            scanf("%d", &size);

            printf("Metode:\n");
            printf("1. First Fit\n");
            printf("2. Best Fit\n");
            printf("3. Worst Fit\n");
            printf("Pilih: ");
            scanf("%d", &method);

            if (method == 1) allocateFirstFit(name, size);
            else if (method == 2) allocateBestFit(name, size);
            else if (method == 3) allocateWorstFit(name, size);
            else printf("Metode tidak valid!\n");

        } else if (menu == 2) {
            deallocate();
        } else if (menu == 3) {
            printMemory();
        } else if (menu == 4) {
            break;
        } else {
            printf("Pilihan tidak valid!\n");
        }
    }

    return 0;
}
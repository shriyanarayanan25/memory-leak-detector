#include "memleak.h"

// Global variables
static leakMem *ptr_start = NULL;
static leakMem *ptr_next = NULL;

void *MyMalloc(size_t nSize, cchar *file, unsigned int lineNumber) {
    void *ptr = malloc(nSize);
    if (ptr) {
        SubAddMemInfo(ptr, nSize, file, lineNumber);
    }
    return ptr;
}

void *MyCalloc(size_t elements, size_t nSize, cchar *file, unsigned int lineNumber) {
    void *ptr = calloc(elements, nSize);
    if (ptr) {
        size_t totalSize = elements * nSize;
        SubAddMemInfo(ptr, totalSize, file, lineNumber);
    }
    return ptr;
}

void MyFree(void *mem_ref) {
    if (!mem_ref) return;

    leakMem *leak_info = ptr_start, *prev = NULL;
    while (leak_info) {
        if (leak_info->memData.addr == mem_ref) {
            if (prev) {
                prev->nxt = leak_info->nxt;
            } else {
                ptr_start = leak_info->nxt;
            }
            free(leak_info);
            break;
        }
        prev = leak_info;
        leak_info = leak_info->nxt;
    }
    free(mem_ref);
}

void SubAdd(infoMem alloc_info) {
    leakMem *new_node = (leakMem *)malloc(sizeof(leakMem));
    if (new_node) {
        new_node->memData = alloc_info;
        new_node->nxt = NULL;

        if (ptr_start == NULL) {
            ptr_start = new_node;
            ptr_next = ptr_start;
        } else {
            ptr_next->nxt = new_node;
            ptr_next = new_node;
        }
    }
}

void SubAddMemInfo(void *mem_ref, size_t nSize, cchar *file, unsigned int lineNumber) {
    infoMem alloc_info = {mem_ref, nSize, "", lineNumber};
    strncpy(alloc_info.fileName, file, MAX_FILENAME_LENGTH - 1);
    alloc_info.fileName[MAX_FILENAME_LENGTH - 1] = '\0'; // Ensure null termination
    SubAdd(alloc_info);
}

void WriteMemLeak(void) {
    FILE *fp = fopen("LeakInfo.txt", "w");
    if (fp) {
        fprintf(fp, "Memory Leak Report\n");
        fprintf(fp, "==================\n");
        leakMem *leak_info = ptr_start;
        while (leak_info) {
            fprintf(fp, "Leak detected -- File: %s, Line: %u, Address: %p, Size: %zu bytes\n",
                    leak_info->memData.fileName, leak_info->memData.lineNumber,
                    leak_info->memData.addr, leak_info->memData.nSize);
            leak_info = leak_info->nxt;
        }
        fclose(fp);
    }

    // Clean up the list after reporting
    while (ptr_start) {
        leakMem *temp = ptr_start;
        ptr_start = ptr_start->nxt;
        free(temp);
    }
}
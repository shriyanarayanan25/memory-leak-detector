#ifndef MEMLEAK_H
#define MEMLEAK_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_FILENAME_LENGTH 256

typedef const char cchar;

typedef struct {
    void *addr;
    size_t nSize;
    char fileName[MAX_FILENAME_LENGTH];
    unsigned int lineNumber;
} infoMem;

typedef struct leakMem {
    infoMem memData;
    struct leakMem *nxt;
} leakMem;

// Function Declarations
void SubAdd(infoMem alloc_info);
void SubAddMemInfo(void *mem_ref, size_t nSize, cchar *file, unsigned int lineNumber);
void *MyMalloc(size_t nSize, cchar *file, unsigned int lineNumber);
void *MyCalloc(size_t elements, size_t nSize, cchar *file, unsigned int lineNumber);
void MyFree(void *mem_ref);
void WriteMemLeak(void);

// Macros for Debugging Memory Allocations
#define MALLOC(size) MyMalloc(size, __FILE__, __LINE__)
#define CALLOC(elements, size) MyCalloc(elements, size, __FILE__, __LINE__)
#define FREE(mem_ref) MyFree(mem_ref)

#endif // MEMLEAK_H

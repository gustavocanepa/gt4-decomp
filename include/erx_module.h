#ifndef ERX_MODULE_H
#define ERX_MODULE_H

/* Provisional ERX module layout, checked against the neighbouring unload routine. */
typedef struct Module Module;
typedef int (*ModuleEntry)(int, int, char **, Module *);
struct Module {
    char unknown0[10];
    unsigned short flags;
    char unknownC[16];
    ModuleEntry entry;
    void *gp;
    char *base;
    unsigned int textSize, dataSize, bssSize;
    char *exports;
    int exportSize;
    char *imports;
    int importSize;
};

#endif

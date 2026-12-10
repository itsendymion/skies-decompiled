#ifndef SKIESREBUILT_MUSYX_OSCACHE_H
#define SKIESREBUILT_MUSYX_OSCACHE_H

/* Minimal project-authored declarations used by the MusyX runtime source. */
void DCInvalidateRange(void* address, unsigned long size);
void DCFlushRange(void* address, unsigned long size);
void DCFlushRangeNoSync(void* address, unsigned long size);
void DCStoreRangeNoSync(void* address, unsigned long size);

#endif

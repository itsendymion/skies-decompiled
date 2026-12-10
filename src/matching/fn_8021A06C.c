#include "audio_heap_hooks.h"

extern int heap_current_index;
extern void *heap_allocate_zeroed(int heap, unsigned int size);

void *audio_system_allocate_hook(unsigned int size) {
    return heap_allocate_zeroed(heap_current_index, size);
}

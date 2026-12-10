#include "audio_heap_hooks.h"

extern int heap_current_index;
extern void heap_free(int heap, void *allocation);

void audio_system_free_hook(void *allocation) {
    heap_free(heap_current_index, allocation);
}

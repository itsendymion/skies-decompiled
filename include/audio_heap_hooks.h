#ifndef AUDIO_HEAP_HOOKS_H
#define AUDIO_HEAP_HOOKS_H

typedef struct AudioHeapHooks {
    void *(*allocate)(unsigned int size);
    void (*release)(void *allocation);
} AudioHeapHooks;

extern AudioHeapHooks lbl_80347DBC;

void *audio_system_allocate_hook(unsigned int size);
void audio_system_free_hook(void *allocation);
void fn_802843E8(AudioHeapHooks *hooks);

#endif

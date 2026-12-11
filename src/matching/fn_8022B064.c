typedef int s32;
typedef unsigned char u8;

typedef struct StorageFadePhase2WaitInDescriptor {
    u8 pad0[0x1C];
    s32 state;
} StorageFadePhase2WaitInDescriptor;

extern s32 screen_fading;

/* Storage fade phase 2: once the fade-in has finished, return to phase 0
 * (idle, input accepted). */
void storage_fade_phase2_wait_in(StorageFadePhase2WaitInDescriptor* descriptor) {
    if (screen_fading == 0) { /* fade in progress flag */
        descriptor->state = 0;
    }
}

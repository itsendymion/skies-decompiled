typedef int s32;
typedef unsigned char u8;

typedef struct StorageFadePhase4WaitOutDescriptor {
    u8 pad0[0x1C];
    s32 state;
} StorageFadePhase4WaitOutDescriptor;

extern s32 screen_fading;

/* Storage fade phase 4: once no fade is running, enter phase 5 (done). */
void storage_fade_phase4_wait_out(StorageFadePhase4WaitOutDescriptor* descriptor) {
    if (screen_fading == 0) { /* fade in progress flag */
        descriptor->state = 5;
    }
}

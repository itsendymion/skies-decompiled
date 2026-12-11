typedef int s32;
typedef float f32;
typedef unsigned char u8;

typedef struct StorageFadePhase1StartInDescriptor {
    u8 pad0[0x1C];
    s32 state;
} StorageFadePhase1StartInDescriptor;

extern const f32 lbl_8034C6C0;

extern void fade_start_from_black(f32 value);

void storage_fade_phase1_start_in(StorageFadePhase1StartInDescriptor* descriptor) {
    fade_start_from_black(lbl_8034C6C0);
    descriptor->state = 2;
}

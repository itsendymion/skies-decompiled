typedef int s32;
typedef float f32;
typedef unsigned char u8;

typedef struct StorageFadePhase3StartOutDescriptor {
    u8 pad0[0x1C];
    s32 state;
} StorageFadePhase3StartOutDescriptor;

extern const f32 lbl_8034C6BC;

extern void fade_start_to_black(f32 value);

void storage_fade_phase3_start_out(StorageFadePhase3StartOutDescriptor* descriptor) {
    fade_start_to_black(lbl_8034C6BC);
    descriptor->state = 4;
}

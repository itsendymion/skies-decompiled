typedef int s32;
typedef float f32;
typedef unsigned char u8;

typedef struct Fn8022B07CDescriptor {
    u8 pad0[0x1C];
    s32 state;
} Fn8022B07CDescriptor;

extern const f32 lbl_8034C6C0;

extern void fade_start_from_black(f32 value);

void storage_fade_phase1_start_in(Fn8022B07CDescriptor* descriptor) {
    fade_start_from_black(lbl_8034C6C0);
    descriptor->state = 2;
}

typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800BF0CCPayload {
    u32 words_00[9];
    f32 field_24;
    f32 field_28;
    u32 words_2c[21];
} Fn800BF0CCPayload;

typedef struct Fn800BF0CCSource {
    u32 field_00;
    f32 field_04;
    f32 field_08;
    char pad_0c[0x7c];
    Fn800BF0CCPayload payload_88;
} Fn800BF0CCSource;

extern s32 game_rand(void);
extern f32 lbl_80348F78;

void ship_particle_state_copy_jittered(Fn800BF0CCSource *source, Fn800BF0CCPayload *destination) {
    *destination = source->payload_88;
    destination->field_24 +=
        source->field_04 * (lbl_80348F78 * (f32)game_rand());
    destination->field_28 +=
        source->field_08 * (lbl_80348F78 * (f32)game_rand());
}

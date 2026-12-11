typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipParticleStateCopyJitteredPayload {
    u32 words_00[9];
    f32 field_24;
    f32 field_28;
    u32 words_2c[21];
} ShipParticleStateCopyJitteredPayload;

typedef struct ShipParticleStateCopyJitteredSource {
    u32 field_00;
    f32 field_04;
    f32 field_08;
    char pad_0c[0x7c];
    ShipParticleStateCopyJitteredPayload payload_88;
} ShipParticleStateCopyJitteredSource;

extern s32 game_rand(void);
extern f32 lbl_80348F78;

void ship_particle_state_copy_jittered(ShipParticleStateCopyJitteredSource *source, ShipParticleStateCopyJitteredPayload *destination) {
    *destination = source->payload_88;
    destination->field_24 +=
        source->field_04 * (lbl_80348F78 * (f32)game_rand());
    destination->field_28 +=
        source->field_08 * (lbl_80348F78 * (f32)game_rand());
}

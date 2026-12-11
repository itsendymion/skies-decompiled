typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct SpawnedParticleRandomizeConfig {
    f32 field_00;
    f32 field_04;
    f32 field_08;
    f32 field_0C;
    f32 field_10;
} SpawnedParticleRandomizeConfig;

typedef struct SpawnedParticleRandomizeObject {
    u8 pad_000[0x264];
    SpawnedParticleRandomizeConfig *config_264;
} SpawnedParticleRandomizeObject;

typedef struct SpawnedParticleRandomizeOutput {
    u8 pad_00[0x38];
    f32 field_38;
    u8 pad_3C[0x04];
    f32 field_40;
    s32 field_44;
    s32 field_48;
    u8 pad_4C[0x04];
    f32 field_50;
    f32 field_54;
    f32 field_58;
    u8 pad_5C[0x64];
    s32 field_C0;
    s32 field_C4;
} SpawnedParticleRandomizeOutput;

extern const f32 lbl_80349270;
extern const f32 lbl_80349274;
extern const f32 lbl_80349298;
extern const f32 lbl_8034929C;
extern const f32 lbl_803492A0;

extern s32 game_rand(void);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

void spawned_particle_randomize(SpawnedParticleRandomizeObject *object, SpawnedParticleRandomizeOutput *output) {
    SpawnedParticleRandomizeConfig *config = object->config_264;
    s32 angle = (s32)(lbl_80349274 *
                      (lbl_80349270 * (f32)game_rand()));
    f32 radius;
    f32 signed_range;

    radius = config->field_00 * (lbl_80349270 * (f32)game_rand());
    output->field_38 += radius * angle_cosine_16bit(angle);
    output->field_40 += radius * angle_sine_16bit(angle);

    output->field_50 = output->field_54 = output->field_58 =
        config->field_04 +
        config->field_08 * (lbl_80349270 * (f32)game_rand());

    if (lbl_80349298 < lbl_80349270 * (f32)game_rand()) {
        signed_range = -config->field_0C;
    } else {
        signed_range = config->field_0C;
    }
    output->field_C0 = (s32)(lbl_8034929C *
                             (signed_range *
                              (lbl_80349270 * (f32)game_rand())));

    if (lbl_80349298 < lbl_80349270 * (f32)game_rand()) {
        signed_range = -config->field_10;
    } else {
        signed_range = config->field_10;
    }
    output->field_C4 = (s32)(lbl_8034929C *
                             (signed_range *
                              (lbl_80349270 * (f32)game_rand())));

    output->field_44 = (s32)(lbl_8034929C *
                             (lbl_803492A0 *
                              (lbl_80349270 * (f32)game_rand())));
    output->field_48 = (s32)(lbl_8034929C *
                             (lbl_803492A0 *
                              (lbl_80349270 * (f32)game_rand())));
}

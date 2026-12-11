typedef float f32;
typedef unsigned int u32;

typedef struct ParticleBurstStateCopyJitteredState {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    unsigned char pad_0c[0x24 - 0x0c];
    f32 field_24;
    f32 field_28;
    f32 field_2c;
    f32 field_30;
    u32 field_34;
    u32 field_38;
    unsigned char pad_3c[0x44 - 0x3c];
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u32 field_50;
    f32 field_54;
    u32 field_58;
    u32 field_5c;
    u32 field_60;
    u32 field_64;
    u32 field_68;
    u32 field_6c;
    u32 field_70;
    f32 field_74;
    f32 field_78;
} ParticleBurstStateCopyJitteredState;

extern int game_rand(void);
extern float lbl_80348E14;

void particle_burst_state_copy_jittered(ParticleBurstStateCopyJitteredState *src, ParticleBurstStateCopyJitteredState *dst) {
    dst->field_24 = src->field_24;
    dst->field_28 = src->field_28;
    dst->field_2c = src->field_2c;
    dst->field_30 = src->field_30;
    dst->field_34 = src->field_34;
    dst->field_38 = src->field_38;
    dst->field_44 = src->field_44;
    dst->field_48 = src->field_48;
    dst->field_4c = src->field_4c;
    dst->field_50 = src->field_50;
    dst->field_54 = src->field_54;
    dst->field_58 = src->field_58;
    dst->field_64 = src->field_64;
    dst->field_60 = src->field_60;
    dst->field_5c = src->field_5c;
    dst->field_70 = src->field_70;
    dst->field_74 = src->field_74;
    dst->field_78 = src->field_78;
    dst->field_04 = src->field_04;
    dst->field_08 = src->field_08;
    dst->field_00 = src->field_00;
    dst->field_68 = 0;
    dst->field_6c = src->field_6c;

    dst->field_24 += dst->field_28 * (lbl_80348E14 * game_rand());
    dst->field_2c += dst->field_30 * (lbl_80348E14 * game_rand());
}

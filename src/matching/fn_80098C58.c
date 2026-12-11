typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct {
    s32 enabled_00;
    f32 velocity_04;
    f32 speed_08;
    f32 limit_0C;
} EffectSpringsRandomiseSpring;

typedef struct {
    s32 enabled_00;
    f32 velocity_scale_04;
    f32 velocity_base_08;
    f32 bias_0C;
    f32 limit_10;
    f32 speed_scale_14;
    f32 speed_base_18;
    u8 pad_1C[0x04];
} EffectSpringsRandomiseConfig;

typedef struct {
    s16 active_00;
    u8 pad_02[0x0A];
    EffectSpringsRandomiseSpring springs_0C[8];
    u8 pad_8C[0x28];
} EffectSpringsRandomiseRecord;

extern const f32 lbl_80348BEC;

extern s32 game_rand(void);


void effect_springs_randomise(EffectSpringsRandomiseRecord *records, s32 count, EffectSpringsRandomiseConfig *configs)
{
    s32 i;
    s32 j;
    EffectSpringsRandomiseSpring *spring;
    EffectSpringsRandomiseConfig *table;
    EffectSpringsRandomiseConfig *config;

    table = configs;
    for (i = 0; i < count; i++, records++) {
        records->active_00 = 1;
        spring = records->springs_0C;
        config = table;
        j = 0;
        do {
            if (config->enabled_00 != 0) {
                spring->enabled_00 = 1;
                spring->velocity_04 += config->velocity_scale_04 * (lbl_80348BEC * (f32)game_rand()) + config->velocity_base_08;
                if (config->bias_0C) {
                    if (spring->velocity_04 > 0.0f) {
                        spring->velocity_04 += config->bias_0C;
                    }
                    if (spring->velocity_04 < 0.0f) {
                        spring->velocity_04 -= config->bias_0C;
                    }
                }
                spring->speed_08 += config->speed_scale_14 * (lbl_80348BEC * (f32)game_rand()) + config->speed_base_18;
                spring->limit_0C = config->limit_10;
            }
            j++;
            spring++;
            config++;
        } while (j < 8);
    }
}

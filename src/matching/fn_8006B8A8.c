typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleEffectChannelsApplyControl {
    s8 field_00;
    char pad_01[3];
    s32 field_04;
    s16 field_08;
    char pad_0A[2];
    f32 field_0C;
    f32 field_10;
    f32 field_14;
    char pad_18[0x18];
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    f32 field_40;
    f32 field_44;
    f32 field_48;
    f32 field_4C;
} BattleEffectChannelsApplyControl;

extern const f32 lbl_803489B8;
extern const f32 lbl_803489BC;
extern const f32 lbl_803489E0;
extern const f32 lbl_803489E4;

void battle_draw_axis_marker(void *dest, s32 value, unsigned long count);
void battle_vector_copy(f32 *src, f32 *dst);
void light_bank1_set_range(s32 index, f32 arg1, f32 arg2);
void light_bank1_set_point(s32 index, f32 x, f32 y, f32 z);
void light_bank1_set_directional(s32 index, f32 x, f32 y, f32 z);
void light_bank1_set_colour(s32 index, f32 r, f32 g, f32 b);
void light_bank1_set_ambient(f32 r, f32 g, f32 b);
void light_bank1_switch(s32 index, s32 enabled);
void light_bank2_set_directional(s32 index, f32 x, f32 y, f32 z);
void light_bank2_set_colour(s32 index, f32 r, f32 g, f32 b);
void light_bank2_set_ambient(f32 r, f32 g, f32 b);
void light_bank2_switch(s32 index, s32 enabled);

#define CLAMP_MIN_MAX3(a, b, c) \
    do { \
        limit = lbl_803489B8; \
        if ((a) < limit) { \
            (a) = limit; \
        } \
        limit = lbl_803489B8; \
        if ((b) < limit) { \
            (b) = limit; \
        } \
        limit = lbl_803489B8; \
        if ((c) < limit) { \
            (c) = limit; \
        } \
        limit = lbl_803489BC; \
        if ((a) > limit) { \
            (a) = limit; \
        } \
        limit = lbl_803489BC; \
        if ((b) > limit) { \
            (b) = limit; \
        } \
        limit = lbl_803489BC; \
        if ((c) > limit) { \
            (c) = limit; \
        } \
    } while (0)

void battle_effect_channels_apply(BattleEffectChannelsApplyControl *control) {
    f32 x;
    f32 y;
    f32 z;
    f32 pos_x;
    f32 pos_y;
    f32 pos_z;
    f32 limit;
    f32 scaled;
    f32 vec[3];
    s32 index;

    switch (control->field_00) {
    case 4:
        if (control->field_04 & 0x40000000) {
            light_bank1_switch(control->field_08 + 1, 1);
            light_bank2_switch(control->field_08 + 1, 1);
            if (control->field_08 == 0) {
                if (control->field_04 & 0x20000000) {
                    battle_vector_copy(&control->field_0C, vec);
                    vec[1] += lbl_803489E0;
                    battle_draw_axis_marker(vec, 0, 4);
                    limit = lbl_803489B8;
                    vec[2] = limit;
                    vec[0] = limit;
                    vec[1] = lbl_803489E0;
                    battle_draw_axis_marker(vec, 0, 4);
                }

                pos_x = control->field_0C;
                pos_y = control->field_10;
                pos_z = control->field_14;
                light_bank1_set_directional(1, pos_x, pos_y, pos_z);

                x = control->field_30;
                z = control->field_38;
                y = control->field_34;
                CLAMP_MIN_MAX3(x, y, z);
                light_bank1_set_colour(1, x, y, z);

                x = control->field_3C;
                z = control->field_44;
                y = control->field_40;
                CLAMP_MIN_MAX3(x, y, z);
                light_bank1_set_ambient(x, y, z);

                light_bank2_set_directional(1, pos_x, pos_y, pos_z);

                x = control->field_30;
                z = control->field_38;
                y = control->field_34;
                CLAMP_MIN_MAX3(x, y, z);
                light_bank2_set_colour(1, x, y, z);

                x = control->field_3C;
                z = control->field_44;
                y = control->field_40;
                CLAMP_MIN_MAX3(x, y, z);
                light_bank2_set_ambient(x, y, z);
            } else {
                if (control->field_04 & 0x20000000) {
                    battle_draw_axis_marker(&control->field_0C, 0, 4);
                }

                index = control->field_08 + 1;
                light_bank1_set_point(index, control->field_0C, control->field_10, control->field_14);
                scaled = control->field_4C;
                scaled = lbl_803489E4 * scaled;
                light_bank1_set_range(control->field_08 + 1, control->field_48, scaled);

                x = control->field_30;
                index = control->field_08 + 1;
                z = control->field_38;
                y = control->field_34;
                CLAMP_MIN_MAX3(x, y, z);
                light_bank1_set_colour(index, x, y, z);
            }
        } else {
            light_bank1_switch(control->field_08 + 1, 0);
            light_bank2_switch(control->field_08 + 1, 0);
        }
        break;
    case 3:
        x = control->field_3C;
        z = control->field_44;
        y = control->field_40;
        CLAMP_MIN_MAX3(x, y, z);
        light_bank1_set_ambient(x, y, z);

        x = control->field_3C;
        z = control->field_44;
        y = control->field_40;
        CLAMP_MIN_MAX3(x, y, z);
        light_bank2_set_ambient(x, y, z);
        break;
    }
}

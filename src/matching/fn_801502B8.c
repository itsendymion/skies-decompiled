typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct ShipBlendThreeAnglesAngles {
    s32 x;
    s32 y;
    s32 z;
} ShipBlendThreeAnglesAngles;

typedef struct ShipBlendThreeAnglesFrame {
    f32 x_00;
    f32 y_04;
    f32 z_08;
    ShipBlendThreeAnglesAngles angles_0C;
    f32 field_18;
    f32 pad_1C[3];
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    f32 field_34;
    f32 field_38;
    f32 field_3C;
    ShipBlendThreeAnglesAngles angles_40;
} ShipBlendThreeAnglesFrame;

typedef struct ShipBlendThreeAnglesAnim {
    s32 from_00;
    s32 to_04;
    s32 total_08;
    s32 elapsed_0C;
    s32 pad_10;
    ShipBlendThreeAnglesFrame *frames_14[0x80];
    ShipBlendThreeAnglesFrame current_214;
} ShipBlendThreeAnglesAnim;

extern void *memcpy(void *destination, const void *source, u32 length);

/* Blends three 16-bit angles: out = wrap(base) + wrap(from - origin) * weight, where wrap
   maps an angle into [-0x8000, 0x7FFF]. */
static inline void fn_801502B8_blend(ShipBlendThreeAnglesAngles *out, ShipBlendThreeAnglesAngles *base, ShipBlendThreeAnglesAngles *from, ShipBlendThreeAnglesAngles *origin, f32 weight)
{
    s32 base_a;
    s32 base_b;
    s32 base_c;
    s32 diff_a;
    s32 diff_c;
    s32 diff_b;
    s32 delta_a;
    s32 delta_b;
    s32 delta_c;
    base_a = (u16)base->x;
    if (base_a >= 0x8000) {
        base_a = -(0x10000 - base_a);
    }
    base_b = (u16)base->y;
    if (base_b >= 0x8000) {
        base_b = -(0x10000 - base_b);
    }
    base_c = (u16)base->z;
    if (base_c >= 0x8000) {
        base_c = -(0x10000 - base_c);
    }
    diff_b = from->y - origin->y;
    diff_a = from->x - origin->x;
    diff_c = from->z - origin->z;
    delta_a = (u16)diff_a;
    if (delta_a >= 0x8000) {
        delta_a = -(0x10000 - delta_a);
    }
    delta_b = (u16)diff_b;
    if (delta_b >= 0x8000) {
        delta_b = -(0x10000 - delta_b);
    }
    delta_c = (u16)diff_c;
    if (delta_c >= 0x8000) {
        delta_c = -(0x10000 - delta_c);
    }
    out->x = base_a + (s32)((f32)delta_a * weight);
    out->y = base_b + (s32)((f32)delta_b * weight);
    out->z = base_c + (s32)((f32)delta_c * weight);
}

void ship_blend_three_angles(ShipBlendThreeAnglesAnim *anim)
{
    ShipBlendThreeAnglesFrame *current;
    ShipBlendThreeAnglesFrame *from;
    ShipBlendThreeAnglesFrame *to;
    f32 t;
    f32 eased;
    f32 weight;

    current = &anim->current_214;
    from = anim->frames_14[anim->from_00];
    to = anim->frames_14[anim->to_04];
    if (anim->elapsed_0C == 0) {
        memcpy(current, from, 0x4C);
    } else {
        t = (f32)anim->elapsed_0C / (f32)anim->total_08;
        if (t < 0.5) {
            eased = 2.0f * t;
            eased = eased * eased;
            eased = eased / 2.0f;
        } else {
            eased = (f32)(2.0 * (1.0 - t));
            eased = eased * eased;
            eased = (f32)((1.0 - eased) / 2.0 + 0.5);
        }
        weight = (f32)(1.0 - eased);
        current->x_00 = weight * (from->x_00 - to->x_00) + to->x_00;
        current->y_04 = weight * (from->y_04 - to->y_04) + to->y_04;
        current->z_08 = weight * (from->z_08 - to->z_08) + to->z_08;
        current->field_34 = weight * (from->field_34 - to->field_34) + to->field_34;
        current->field_38 = weight * (from->field_38 - to->field_38) + to->field_38;
        current->field_3C = weight * (from->field_3C - to->field_3C) + to->field_3C;
        current->field_28 = weight * (from->field_28 - to->field_28) + to->field_28;
        current->field_2C = weight * (from->field_2C - to->field_2C) + to->field_2C;
        current->field_30 = weight * (from->field_30 - to->field_30) + to->field_30;
        current->field_18 = weight * (from->field_18 - to->field_18) + to->field_18;
        fn_801502B8_blend(&current->angles_0C, &to->angles_0C, &from->angles_0C, &to->angles_0C, weight);
        /* Retail bug: the second set measures its delta from the first set's target angles. */
        fn_801502B8_blend(&current->angles_40, &to->angles_40, &from->angles_40, &to->angles_0C, weight);
    }
}

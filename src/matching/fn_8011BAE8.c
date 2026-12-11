typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct LightLocusBuildParamsInput {
    u8 pad_00[0x24];
    u32 resource_24;
    u32 resource_28;
    f32 vec_2C[3];
    u32 flag_38;
    u32 flag_3C;
    u32 flag_40;
    s32 value_44;
    s32 value_48;
    s32 value_4C;
    s32 value_50;
    s32 value_54;
    s32 value_58;
    s32 value_5C;
    s32 value_60;
    s32 value_64;
    s32 value_68;
    s32 value_6C;
    s32 value_70;
    u32 flag_74;
    f32 value_78;
    u32 flag_7C;
} LightLocusBuildParamsInput;

typedef struct LightLocusBuildParamsHolder {
    u8 pad_00[0x10];
    LightLocusBuildParamsInput *input_10;
} LightLocusBuildParamsHolder;

typedef struct LightLocusBuildParamsOwner {
    u8 pad_000[0x17A];
    u16 value_17A;
    u8 pad_17C[0x1C8 - 0x17C];
    LightLocusBuildParamsHolder *holder_1C8;
    u8 pad_1CC[0x1DC - 0x1CC];
    s32 value_1DC;
} LightLocusBuildParamsOwner;

typedef struct LightLocusBuildParamsOutput {
    u32 flags_00;
    u16 value_04;
    u16 value_06;
    u16 value_08;
    u16 value_0A;
    u8 value_0C;
    u8 value_0D;
    u8 value_0E;
    u8 value_0F;
    u8 value_10;
    u8 value_11;
    u8 value_12;
    u8 value_13;
    f32 value_14;
} LightLocusBuildParamsOutput;

extern const f32 lbl_80349F70;

extern void *actor_find_by_id(u16 value);
extern void pose_link_start(void *resource, u32 value0, u32 value1,
                       f32 *vector, f32 *converted);

void light_locus_build_params(LightLocusBuildParamsOwner *owner, LightLocusBuildParamsOutput *out) {
    s16 addend;
    f32 scale;
    f32 vector[3];
    f32 converted[3];
    LightLocusBuildParamsInput *input;
    void *resource;

    addend = owner->value_1DC;
    out->flags_00 = 0;
    if (owner->holder_1C8->input_10->flag_38 != 0)
        out->flags_00 |= 1;
    if (owner->holder_1C8->input_10->flag_3C != 0)
        out->flags_00 |= 2;
    if (owner->holder_1C8->input_10->flag_40 != 0)
        out->flags_00 |= 0x10;
    if (owner->holder_1C8->input_10->flag_74 != 0)
        out->flags_00 |= 0x20;
    if (owner->holder_1C8->input_10->flag_7C != 0)
        out->flags_00 |= 0x40;
    out->flags_00 |= 0x100;

    out->value_04 = owner->holder_1C8->input_10->value_4C;
    out->value_06 = owner->holder_1C8->input_10->value_50;
    if (out->value_06 == 0)
        out->value_06 = 1;
    out->value_08 = owner->holder_1C8->input_10->value_44;
    scale = lbl_80349F70;
    out->value_0A = owner->holder_1C8->input_10->value_48;
    out->value_0C = owner->holder_1C8->input_10->value_60;
    out->value_0D = owner->holder_1C8->input_10->value_54;
    out->value_0E = owner->holder_1C8->input_10->value_58;
    out->value_0F = owner->holder_1C8->input_10->value_5C;
    out->value_10 = owner->holder_1C8->input_10->value_70;
    out->value_11 = owner->holder_1C8->input_10->value_64;
    out->value_12 = owner->holder_1C8->input_10->value_68;
    out->value_13 = owner->holder_1C8->input_10->value_6C;
    out->value_14 = owner->holder_1C8->input_10->value_78;

    input = owner->holder_1C8->input_10;
    vector[0] = input->vec_2C[0];
    vector[1] = input->vec_2C[1];
    vector[2] = input->vec_2C[2];
    converted[0] = scale * (f32)(s32)input->flag_38;
    converted[1] = scale * (f32)(s32)input->flag_3C;
    converted[2] = scale * (f32)(s32)input->flag_40;

    resource = actor_find_by_id((u16)(owner->value_17A + addend));
    pose_link_start(resource, input->resource_24, input->resource_28,
                vector, converted);
}

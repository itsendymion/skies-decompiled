typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct SmokeEmitterSetupVec3 {
    f32 x;
    f32 y;
    f32 z;
} SmokeEmitterSetupVec3;

typedef struct SmokeEmitterSetupInput {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    f32 z_34;
    u32 value_38;
    u32 value_3C;
    u32 value_40;
    u32 mode_44;
    f32 scale_48;
    u32 count_4C;
    s32 spread_mode_50;
    f32 value_54;
    f32 x_58;
    f32 y_5C;
    f32 z_60;
    f32 w_64;
    f32 pitch_68;
    f32 yaw_6C;
    u32 value_70;
    u32 value_74;
    u32 value_78;
    u32 value_7C;
    u32 value_80;
    u32 value_84;
    f32 value_88;
    u32 value_8C;
    u32 delay_90;
} SmokeEmitterSetupInput;

typedef struct SmokeEmitterSetupMid {
    u8 pad_00[0x10];
    SmokeEmitterSetupInput *input_10;
} SmokeEmitterSetupMid;

typedef struct SmokeEmitterSetupEntry {
    u8 pad_00[0x10];
    s32 value_10;
    u8 pad_14[4];
} SmokeEmitterSetupEntry;

typedef struct SmokeEmitterSetupOwner {
    u8 pad_000[0xB4];
    f32 x_B4;
    f32 y_B8;
    f32 z_BC;
    u32 value_C0;
    u32 value_C4;
    u32 value_C8;
    u8 pad_0CC[0x34];
    void *texture_100;
    u8 pad_104[0x68];
    u16 field_16C;
    u8 pad_16E[0x5A];
    SmokeEmitterSetupMid *mid_1C8;
    u8 pad_1CC[0x2E];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x0E];
    u32 value_20C;
    u8 pad_210[0x1C];
    u16 count_22C;
    u16 value_22E;
    u16 value_230;
    u16 counter_232;
    u8 pad_234[2];
    u16 count_236;
    u8 pad_238[0x14];
    SmokeEmitterSetupVec3 position_24C;
    f32 value_258;
    SmokeEmitterSetupEntry *entries_25C;
    u8 pad_260[4];
    void *field_264;
} SmokeEmitterSetupOwner;

typedef struct SmokeEmitterSetupRecord {
    u16 *counter_00;
    SmokeEmitterSetupVec3 *position_04;
    u32 *values_08;
    u8 pad_0C[0x18];
    f32 x_24;
    f32 y_28;
    f32 z_2C;
    f32 w_30;
    u8 pad_34[8];
    s32 pitch_3C;
    s32 yaw_40;
    u32 value_44;
    u32 value_48;
    s32 value_4C;
    u32 value_50;
    f32 value_54;
    u32 value_58;
    void *resource_5C;
    void *entry_60;
    void *entry_64;
    s32 field_68;
    s32 index_6C;
    s32 field_70;
    f32 value_74;
    f32 value_78;
} SmokeEmitterSetupRecord;

extern SmokeEmitterSetupVec3 smoke_emitter_setup_base;

extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void *effect_param_pairs_count(SmokeEmitterSetupOwner *owner, s32 type);
extern void *effect_parameter_address(SmokeEmitterSetupOwner *owner, s32 type);
extern s32 pair_table_second_word(void *entry, s32 field, void *other);
extern int game_rand(void);
extern void point_on_horizontal_circle(SmokeEmitterSetupEntry *out, SmokeEmitterSetupVec3 *base, f32 scale, s32 angle);
extern double fn_8026216C(double value);
extern void *slot_list_allocate(s32 count);

void smoke_emitter_setup(SmokeEmitterSetupOwner *owner, SmokeEmitterSetupRecord *record)
{
    f32 scale = owner->mid_1C8->input_10->scale_48;
    SmokeEmitterSetupEntry *entry;
    s32 mode;
    s32 i;
    s32 angle;
    s32 slots;
    f32 spread;

    owner->count_22C = owner->mid_1C8->input_10->count_4C;
    if (owner->count_22C != 0) {
        owner->entries_25C = arena_allocate_counted_list0(1, owner->count_22C * 0x18);
    }
    entry = owner->entries_25C;
    mode = owner->mid_1C8->input_10->spread_mode_50;
    owner->value_258 = owner->mid_1C8->input_10->value_54;
    owner->value_22E = owner->mid_1C8->input_10->value_80;
    owner->value_230 = owner->mid_1C8->input_10->value_84;
    if (owner->value_22E == 0) {
        owner->value_22E = 1;
    }
    owner->delay_1FC = owner->mid_1C8->input_10->delay_90 != 0 ? owner->mid_1C8->input_10->delay_90 : -1;
    record->x_24 = owner->mid_1C8->input_10->x_58;
    record->y_28 = owner->mid_1C8->input_10->y_5C;
    record->z_2C = owner->mid_1C8->input_10->z_60;
    record->w_30 = owner->mid_1C8->input_10->w_64;
    record->pitch_3C = (s32)(182.04445f * owner->mid_1C8->input_10->pitch_68);
    record->yaw_40 = (s32)(182.04445f * owner->mid_1C8->input_10->yaw_6C);
    record->value_44 = owner->mid_1C8->input_10->value_70;
    record->value_48 = owner->mid_1C8->input_10->value_74;
    record->value_4C = owner->mid_1C8->input_10->value_78;
    record->value_50 = owner->mid_1C8->input_10->value_7C;
    record->value_54 = owner->mid_1C8->input_10->value_88;
    if (record->value_54 == 0.0f) {
        record->value_54 = 1.0f;
    }
    record->value_58 = owner->mid_1C8->input_10->value_8C;
    record->entry_64 = effect_parameter_address(owner, 0x24);
    record->entry_60 = effect_param_pairs_count(owner, 0x24);
    record->resource_5C = owner->texture_100;
    record->field_70 = 0;
    record->field_68 = 0;
    record->index_6C = pair_table_second_word(record->entry_64, record->field_70, record->entry_60);
    record->value_74 = 16.0f;
    record->value_78 = 16.0f;
    record->position_04 = &owner->position_24C;
    record->values_08 = &owner->value_20C;
    owner->counter_232 = 0;
    record->counter_00 = &owner->counter_232;
    owner->active_1FB = 0;
    owner->pending_1FA = 0;
    for (i = 0, angle = 0; i < owner->count_22C; entry++, i++) {
        SmokeEmitterSetupVec3 base = smoke_emitter_setup_base;
        if (i == 0) {
            entry->value_10 = 0;
        } else {
            entry->value_10 = (s32)((f32)owner->value_230 * (0.000030517578f * (f32)game_rand()));
        }
        if (mode == 1) {
            point_on_horizontal_circle(entry, &base, scale, (s32)(360.0f * (0.000030517578f * (f32)game_rand())));
        } else {
            point_on_horizontal_circle(entry, &base, scale, angle);
            angle += 0x168 / owner->count_22C;
        }
    }
    if (owner->mid_1C8->input_10->mode_44 == 1) {
        owner->x_B4 = owner->mid_1C8->input_10->x_2C;
        owner->y_B8 = owner->mid_1C8->input_10->y_30;
        owner->z_BC = owner->mid_1C8->input_10->z_34;
        owner->value_C0 = owner->mid_1C8->input_10->value_38;
        owner->value_C4 = owner->mid_1C8->input_10->value_3C;
        owner->value_C8 = owner->mid_1C8->input_10->value_40;
        owner->field_16C = 1;
    } else {
        owner->x_B4 = owner->y_B8 = owner->z_BC = 0.0f;
        owner->value_C0 = owner->value_C4 = owner->value_C8 = 0;
        owner->field_16C = 0;
    }
    spread = (f32)fn_8026216C((f32)record->value_4C / (f32)(s32)owner->value_22E) + 1.0f;
    slots = (s32)(f32)fn_8026216C(spread * (f32)owner->count_22C);
    owner->field_264 = slot_list_allocate(slots);
    owner->count_236 = slots;
}

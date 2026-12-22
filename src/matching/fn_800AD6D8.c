typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct ParticleBurstEmitterSetupInput {
    u8 pad_00[0x24];
    f32 scale_24;
    u32 count_28;
    s32 mode_2C;
    f32 value_30;
    f32 x_34;
    f32 y_38;
    f32 z_3C;
    f32 w_40;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u32 value_50;
    u32 value_54;
    u32 value_58;
    u32 value_5C;
    u32 value_60;
    f32 value_64;
    u32 value_68;
    u32 value_6C;
} ParticleBurstEmitterSetupInput;

typedef struct ParticleBurstEmitterSetupMid {
    u8 pad_00[0x10];
    ParticleBurstEmitterSetupInput *input_10;
} ParticleBurstEmitterSetupMid;

typedef struct ParticleBurstEmitterSetupEntry {
    u8 pad_00[0x10];
    s32 value_10;
    u8 pad_14[4];
} ParticleBurstEmitterSetupEntry;

typedef struct ParticleBurstEmitterSetupOwner {
    u8 pad_000[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    u8 pad_050[0x1C8 - 0x50];
    ParticleBurstEmitterSetupMid *mid_1C8;
    u8 pad_1CC[0x1FA - 0x1CC];
    s8 pending_1FA;
    s8 active_1FB;
    s16 delay_1FC;
    u8 pad_1FE[0x20C - 0x1FE];
    u32 value_20C;
    u32 value_210;
    u32 value_214;
    u8 pad_218[0x22C - 0x218];
    u16 count_22C;
    u16 value_22E;
    u16 value_230;
    u16 counter_232;
    u8 pad_234[0x24C - 0x234];
    Vec3f position_24C;
    f32 value_258;
    ParticleBurstEmitterSetupEntry *entries_25C;
} ParticleBurstEmitterSetupOwner;

typedef struct ParticleBurstEmitterSetupRecord {
    u16 *counter_00;
    Vec3f *position_04;
    u32 *values_08;
    u8 pad_0C[0x18];
    f32 x_24;
    f32 y_28;
    f32 z_2C;
    f32 w_30;
    u32 value_34;
    u32 value_38;
    u8 pad_3C[8];
    u32 value_44;
    u32 value_48;
    u32 value_4C;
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
} ParticleBurstEmitterSetupRecord;

extern Vec3f particle_vector_constants;

extern void *arena_allocate_counted_list0(s32 heap, s32 size);
extern void *object_texture_list(ParticleBurstEmitterSetupOwner *owner);
extern void *effect_param_pairs_count(ParticleBurstEmitterSetupOwner *owner, s32 type);
extern void *effect_parameter_address(ParticleBurstEmitterSetupOwner *owner, s32 type);
extern s32 pair_table_second_word(void *entry, s32 field, void *other);
extern int game_rand(void);
extern void point_on_horizontal_circle(ParticleBurstEmitterSetupEntry *out, Vec3f *base, f32 scale, s32 angle);

void particle_burst_emitter_setup(ParticleBurstEmitterSetupOwner *owner, ParticleBurstEmitterSetupRecord *record) {
    f32 scale = owner->mid_1C8->input_10->scale_24;
    ParticleBurstEmitterSetupEntry *entries;
    s32 mode;
    s32 i;
    s32 angle;

    owner->count_22C = owner->mid_1C8->input_10->count_28;
    if (owner->count_22C != 0) {
        owner->entries_25C = arena_allocate_counted_list0(1, owner->count_22C * 0x18);
    }
    entries = owner->entries_25C;
    mode = owner->mid_1C8->input_10->mode_2C;
    owner->value_258 = owner->mid_1C8->input_10->value_30;
    owner->value_22E = owner->mid_1C8->input_10->value_5C;
    owner->value_230 = owner->mid_1C8->input_10->value_60;
    if (owner->value_22E == 0) {
        owner->value_22E = 1;
    }
    owner->delay_1FC = owner->mid_1C8->input_10->value_6C != 0 ? owner->mid_1C8->input_10->value_6C : -1;
    record->x_24 = owner->mid_1C8->input_10->x_34;
    record->y_28 = owner->mid_1C8->input_10->y_38;
    record->z_2C = owner->mid_1C8->input_10->z_3C;
    record->w_30 = owner->mid_1C8->input_10->w_40;
    record->value_34 = owner->mid_1C8->input_10->value_44;
    record->value_38 = owner->mid_1C8->input_10->value_48;
    record->value_44 = owner->mid_1C8->input_10->value_4C;
    record->value_48 = owner->mid_1C8->input_10->value_50;
    record->value_4C = owner->mid_1C8->input_10->value_54;
    record->value_50 = owner->mid_1C8->input_10->value_58;
    record->value_54 = owner->mid_1C8->input_10->value_64;
    record->value_58 = owner->mid_1C8->input_10->value_68;
    record->entry_64 = effect_parameter_address(owner, 0x1B);
    record->entry_60 = effect_param_pairs_count(owner, 0x1B);
    record->resource_5C = object_texture_list(owner);
    record->field_70 = 0;
    record->field_68 = 0;
    record->index_6C = pair_table_second_word(record->entry_64, record->field_70, record->entry_60);
    record->value_74 = 16.0f;
    record->value_78 = 16.0f;
    owner->position_24C.x = owner->x_38;
    owner->position_24C.y = owner->y_3C;
    owner->position_24C.z = owner->z_40;
    record->position_04 = &owner->position_24C;
    owner->value_20C = owner->value_44;
    owner->value_210 = owner->value_48;
    owner->value_214 = owner->value_4C;
    record->values_08 = &owner->value_20C;
    owner->counter_232 = 0;
    record->counter_00 = &owner->counter_232;
    owner->active_1FB = 0;
    owner->pending_1FA = 0;
    for (i = 0, angle = 0; i < owner->count_22C; i++) {
        Vec3f base = particle_vector_constants;
        entries[i].value_10 = (s32)((f32)owner->value_230 * (3.0517578125e-05f * (f32)game_rand()));
        if (mode == 1) {
            point_on_horizontal_circle(&entries[i], &base, scale, (s32)(360.0f * (3.0517578125e-05f * (f32)game_rand())));
        } else {
            point_on_horizontal_circle(&entries[i], &base, scale, angle);
            angle += 0x168 / owner->count_22C;
        }
    }
}

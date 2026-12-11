typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef void (*Fn801493ECCallback)(void);

typedef struct ShipActorCreateScriptStateCallbackPair {
    Fn801493ECCallback primary;
    Fn801493ECCallback secondary;
} ShipActorCreateScriptStateCallbackPair;

typedef struct ShipActorCreateScriptStateModel {
    u8 pad_00[0x14];
    u32 x_14;
    u32 y_18;
    u32 z_1C;
} ShipActorCreateScriptStateModel;

typedef struct ShipActorCreateScriptStateResource {
    u8 pad_00[0x2C];
    ShipActorCreateScriptStateModel *model_2C;
} ShipActorCreateScriptStateResource;

typedef struct ShipActorCreateScriptStateData {
    u32 flags_00;
    void *owner_04;
    u32 word_08;
    s16 half_0C;
    s16 half_0E;
    s32 kind_10;
    s16 half_14;
    s16 half_16;
    s16 half_18;
    u8 pad_1A[4];
    s16 half_1E;
    u8 pad_20[0x28];
    u32 x_48;
    u32 y_4C;
    u32 z_50;
    u8 pad_54[0x18];
    u32 word_6C;
    u32 word_70;
    u32 word_74;
    u8 bytes_78[0xC];
    ShipActorCreateScriptStateResource *resource_84;
    ShipActorCreateScriptStateResource *resource_88;
    ShipActorCreateScriptStateResource *resource_8C;
    u32 word_90;
    u32 word_94;
    u8 pad_98[0x40];
    u32 word_D8;
    u8 pad_DC[4];
    u32 word_E0;
    u8 pad_E4[0x40];
    u32 word_124;
    u8 pad_128[4];
    u32 word_12C;
    u8 pad_130[0x40];
    u32 word_170;
    u8 pad_174[4];
    u32 word_178;
    u32 word_17C;
    u32 word_180;
    u8 pad_184[0x18];
    f32 scale_19C;
    u8 pad_1A0[4];
    u8 block_1A4[0xBC];
    Fn801493ECCallback callbacks_260[48];
} ShipActorCreateScriptStateData;

typedef struct ShipActorCreateScriptStateRoute {
    u8 pad_00[0x2A];
    u16 id_2A;
} ShipActorCreateScriptStateRoute;

typedef struct ShipActorCreateScriptStateSource {
    u8 pad_00[0x20];
    void *resource_20;
    char name_24[1];
} ShipActorCreateScriptStateSource;

typedef struct ShipActorCreateScriptStateOwner {
    u8 pad_000[0xE4];
    void *value_E4;
    u8 pad_0E8[0x92];
    u16 id_17A;
    u8 pad_17C[0x3C];
    ShipActorCreateScriptStateRoute *route_1B8;
    u8 pad_1BC[0xC];
    ShipActorCreateScriptStateSource *source_1C8;
    u8 pad_1CC[0xC];
    ShipActorCreateScriptStateData *data_1D8;
} ShipActorCreateScriptStateOwner;

typedef struct ShipActorCreateScriptStateTask {
    u8 pad_00[0x24];
    ShipActorCreateScriptStateOwner *owner_24;
} ShipActorCreateScriptStateTask;

extern const ShipActorCreateScriptStateCallbackPair actor_message_table[47];

extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern s32 fn_8025EF88(const char *left, const char *right);
extern void texture_cache_register_list(void *resource);
extern s32 gate_id_block(u16 id);
extern u16 gate_id_hundreds(u16 id);
extern u16 route_id_tens_digit(u16 id);
extern s32 route_gate_id_valid(u16 id);
extern void *model_chunk_skip_known_header(void *value);
extern ShipActorCreateScriptStateResource *ninja_tree_find_material_key(void *value, u32 mask);
extern void *words_clear_block(void *destination, s32 size);

s32 ship_actor_create_script_state(ShipActorCreateScriptStateTask *task)
{
    ShipActorCreateScriptStateOwner *owner;
    ShipActorCreateScriptStateData *data;
    u16 id;
    s16 value;
    s32 i;

    owner = task->owner_24;
    if (owner->data_1D8 != 0) {
        debug_print_compiled_out("ERROR:sb_geff_scptTskInit twice call!! #%d (%s)", owner->id_17A, owner->source_1C8->name_24);
    }
    if (owner->data_1D8 == 0) {
        owner->data_1D8 = arena_allocate_counted_list0(1, 800);
        if (owner->data_1D8 == 0) {
            return 0;
        }
    }
    data = owner->data_1D8;
    data->owner_04 = task;
    for (i = 0; i < 47; i++) {
        data->callbacks_260[i] = actor_message_table[i].primary;
    }
    data->callbacks_260[47] = 0;
    data->word_08 = 0;
    data->word_90 = 0;
    data->half_18 = -1;
    data->flags_00 &= ~0x100U;
    data->flags_00 &= ~0x8U;
    data->flags_00 &= ~0x2U;
    data->flags_00 &= ~0x80U;
    data->word_178 = 0;
    data->word_180 = 0;
    data->word_17C = 0;
    if (owner->source_1C8 != 0) {
        if ((owner->id_17A >= 3000 && owner->id_17A <= 3999) || (owner->id_17A >= 0xC3B4 && owner->id_17A <= 50999) || fn_8025EF88("man", owner->source_1C8->name_24) == 0) {
            data->flags_00 |= 0x80;
            data->scale_19C = 1.0f;
        }
    }
    data->half_1E = -1;
    data->word_6C = 0;
    data->word_70 = 1;
    data->word_74 = 0;
    if (owner->source_1C8->resource_20 != 0) {
        texture_cache_register_list(owner->source_1C8->resource_20);
    }
    if (owner->route_1B8 != 0) {
        id = owner->route_1B8->id_2A;
        if (id == 0xFFFF) {
            id = owner->id_17A;
        }
    } else {
        id = owner->id_17A;
    }
    data->kind_10 = gate_id_block(id);
    data->half_14 = gate_id_hundreds(id);
    data->half_16 = route_id_tens_digit(id);
    data->half_0E = 0;
    if (route_gate_id_valid(id) != 0) {
        data->flags_00 |= 0x40;
    } else {
        data->flags_00 &= ~0x40U;
    }
    if ((data->flags_00 & 0x40) != 0) {
        value = 0;
        if (data->kind_10 == 1) {
            value = 3;
        }
        data->half_0E = value;
    }
    data->flags_00 |= 0x10;
    data->resource_84 = ninja_tree_find_material_key(model_chunk_skip_known_header(owner->value_E4), 0xFF0000);
    data->resource_88 = ninja_tree_find_material_key(model_chunk_skip_known_header(owner->value_E4), 0xFF00);
    data->resource_8C = ninja_tree_find_material_key(model_chunk_skip_known_header(owner->value_E4), 0xFF);
    data->word_E0 = 0;
    data->word_12C = 0;
    data->word_94 = 0;
    data->word_124 = 0;
    data->word_170 = 0;
    data->word_D8 = 0;
    data->half_0C = 0;
    words_clear_block(data->block_1A4, 0xBC);
    if (data->resource_84 != 0 && data->resource_84->model_2C != 0) {
        data->x_48 = data->resource_84->model_2C->x_14;
        data->y_4C = data->resource_84->model_2C->y_18;
        data->z_50 = data->resource_84->model_2C->z_1C;
    }
    return 1;
}

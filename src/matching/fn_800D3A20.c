typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct RouteTable RouteTable;
typedef struct RouteEntry RouteEntry;
typedef struct RouteGroup RouteGroup;
typedef struct RouteObject RouteObject;

struct RouteEntry {
    s32 kind;
    u8 pad_04[0x20];
    s32 value_24;
    s32 value_28;
    s32 value_2C;
    s32 value_30;
};

struct RouteTable {
    s32 pad_00;
    s32 count_04;
};

struct RouteGroup {
    u8 pad_00[0x04];
    u32 entry_04;
    u8 pad_08[0x08];
    RouteEntry *entry_10;
    u8 pad_14[0x10];
};

struct RouteObject {
    u8 pad_000[0xB4];
    f32 x_B4;
    f32 y_B8;
    f32 z_BC;
    u8 pad_0C0[0x28];
    RouteTable *path_E8;
    u8 pad_0EC[0x70];
    f32 field_15C;
    u8 pad_160[0x0C];
    s16 field_16C;
    u8 pad_16E[0x12];
    s32 field_180;
    u8 pad_184[0x44];
    RouteGroup *group_1C8;
    u8 pad_1CC[0x40];
    s32 field_20C;
    s32 field_210;
    u8 pad_214[0x38];
    f32 phase_24C;
    f32 phase_250;
    f32 phase_254;
    f32 phase_258;
    u8 pad_25C[0xA4];
};

extern int object_textures_register(RouteObject *route);
extern void actor_switch_motion(s32 index, RouteObject *route, f32 value);
extern int arena_stage_block_was_allocated(void);
extern void *stage_block_find_or_allocate(u32 entry_id, u32 size);
extern const f32 lbl_8034943C;
extern const f32 lbl_80349450;

void path_follower_setup(RouteObject *route) {
    RouteEntry *entry;
    RouteTable *table;
    s32 value;
    void *record;
    f32 phase;

    object_textures_register(route);
    route->z_BC = 0.0f;
    route->y_B8 = 0.0f;
    route->x_B4 = 0.0f;
    route->field_15C = 0;
    route->field_16C = 1;

    entry = route->group_1C8->entry_10;
    value = entry->kind > 8 ? entry->value_24 : 0;
    phase = (f32)value / lbl_80349450;
    route->phase_24C = phase;
    actor_switch_motion(0, route, lbl_8034943C);

    value = entry->kind > 9 ? entry->value_28 : 0;
    if (0.0f > phase) {
        value = -value;
    }
    route->phase_250 = (f32)value / lbl_80349450;

    value = entry->kind > 10 ? entry->value_2C : 0;
    route->phase_254 = (f32)value / lbl_80349450;

    value = entry->kind > 11 ? entry->value_30 : 0;
    route->field_20C = value;
    route->field_180 = value;

    table = (RouteTable *)route->path_E8;
    if (table != 0) {
        value = table->count_04 - 1;
        route->phase_258 = (f32)value;
        route->field_210 = value << 3;
    }

    record = stage_block_find_or_allocate((u16)route->group_1C8->entry_04, 12);
    if (arena_stage_block_was_allocated() == 0) {
        route->phase_254 = *(f32 *)record;
        route->field_180 = *(s32 *)((u8 *)record + 4);
        route->field_15C = *(f32 *)((u8 *)record + 8);
    }
}

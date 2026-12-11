typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorCreateWorkSlotParams {
    s32 count_00;
    s32 values_04[15];
} ShipSelectorCreateWorkSlotParams;

typedef struct ShipSelectorCreateWorkSlotSource {
    u8 pad_00[0x10];
    ShipSelectorCreateWorkSlotParams *params_10;
} ShipSelectorCreateWorkSlotSource;

typedef struct ShipSelectorCreateWorkSlotRoute {
    u8 pad_000[0x100];
    void *model_100;
    u8 pad_104[0x76];
    u16 id_17A;
    u8 pad_17C[0x4C];
    ShipSelectorCreateWorkSlotSource *source_1C8;
    u8 pad_1CC[0x18];
    void *model_1E4;
    struct ShipSelectorCreateWorkSlotLeader *leader_1E8;
    u8 pad_1EC[0x50];
    struct ShipSelectorCreateWorkSlotSlot *slot_23C;
    struct ShipSelectorCreateWorkSlotSlot *anchor_240;
    u8 pad_244[0x2C];
} ShipSelectorCreateWorkSlotRoute;

typedef struct ShipSelectorCreateWorkSlotSpec {
    u8 pad_00[4];
    s8 kind_04;
} ShipSelectorCreateWorkSlotSpec;

typedef struct ShipSelectorCreateWorkSlotLeaderRoute {
    u8 pad_000[0x23C];
    ShipSelectorCreateWorkSlotSpec **spec_23C;
} ShipSelectorCreateWorkSlotLeaderRoute;

typedef struct ShipSelectorCreateWorkSlotLeader {
    u8 pad_00[0x24];
    ShipSelectorCreateWorkSlotLeaderRoute *route_24;
} ShipSelectorCreateWorkSlotLeader;

typedef struct ShipSelectorCreateWorkSlotObject {
    s32 value_00;
    s8 kind_04;
    s8 active_05;
    u8 pad_06[0x14];
    u16 enabled_1A;
    u8 pad_1C[4];
    s16 mode_20;
    u8 pad_22[2];
    u32 flags_24;
    u32 saved_28;
} ShipSelectorCreateWorkSlotObject;

typedef struct ShipSelectorCreateWorkSlotMotion {
    s32 value_00;
    f32 value_04;
    f32 value_08;
    f32 value_0C;
    f32 value_10;
} ShipSelectorCreateWorkSlotMotion;

typedef struct ShipSelectorCreateWorkSlotSlot {
    ShipSelectorCreateWorkSlotObject *object_00;
    void *transform_04;
    ShipSelectorCreateWorkSlotMotion *motion_08;
    void *effect_0C;
} ShipSelectorCreateWorkSlotSlot;

typedef struct ShipSelectorCreateWorkSlotTable {
    u8 pad_000[0x2D4];
    s8 mode_2D4;
} ShipSelectorCreateWorkSlotTable;

extern ShipSelectorCreateWorkSlotTable party_derived_stats;

extern void *memset(void *destination, int value, u32 size);
extern void *arena_allocate_tracked(u32 size);
extern ShipSelectorCreateWorkSlotLeader *field_record_spawned_object(u32 key);
extern void debug_print_compiled_out(const char *format, ...);
extern void ship_object_copy_transform_state(ShipSelectorCreateWorkSlotRoute *route, ShipSelectorCreateWorkSlotObject *object);
extern void ship_selector_resource_record_init(ShipSelectorCreateWorkSlotRoute *route, ShipSelectorCreateWorkSlotObject *object);
extern void ship_gun_display_init(void *effect);
extern void ship_display_worker_preset(void *effect, void *model, u32 kind, u32 size);

ShipSelectorCreateWorkSlotSlot *ship_selector_create_work_slot(ShipSelectorCreateWorkSlotRoute *route)
{
    ShipSelectorCreateWorkSlotSlot *slot;
    s32 key;
    ShipSelectorCreateWorkSlotParams *params;
    s32 count;
    ShipSelectorCreateWorkSlotObject *object;
    ShipSelectorCreateWorkSlotMotion *motion;
    /* Matching-only storage: retail keeps a 0x270-byte Route-sized local whose
     * leader_1E8 slot holds the looked-up leader (stack +0x1F0; the same layout
     * sits at +0x2A4 in ship_selector_update).  Reaching it through a pointer keeps the
     * slot in memory as retail does; no other field is read or written. */
    ShipSelectorCreateWorkSlotRoute scratch;
    ShipSelectorCreateWorkSlotRoute *work;
    void *effect;
    void *transform;
    s8 kind;
    f32 a;
    f32 b;
    f32 c;
    f32 d;

    work = &scratch;
    slot = arena_allocate_tracked(0x10);
    memset(slot, 0, 0x10);

    params = route->source_1C8->params_10;
    count = params->count_00;
    key = count > 14 ? params->values_04[14] : 0;
    if (key & 0xFF00) {
        work->leader_1E8 = field_record_spawned_object(count > 14 ? params->values_04[14] : 0);
        if (work->leader_1E8 == 0) {
            debug_print_compiled_out("Leader Ship Is Nothing %d", route->id_17A);
        }
        switch ((*work->leader_1E8->route_24->spec_23C)->kind_04) {
        case 0x20:
            kind = 0x33;
            break;
        case 0x1C:
            kind = 0x32;
            break;
        }
    } else {
        kind = key & 0xFF;
    }

    object = arena_allocate_tracked(0x144);
    memset(object, 0, 0x144);
    object->value_00 = 1;
    object->kind_04 = kind;
    object->enabled_1A = 1;
    object->mode_20 = party_derived_stats.mode_2D4;
    slot->object_00 = object;
    object = slot->object_00;
    object->active_05 = 0;
    ship_object_copy_transform_state(route, object);
    ship_selector_resource_record_init(route, object);
    object->saved_28 = object->flags_24;

    transform = arena_allocate_tracked(0xA80);
    memset(transform, 0, 0xA80);
    slot->transform_04 = transform;

    if (slot->object_00->flags_24 & 0x20) {
        switch (kind) {
        case 0x1D:
        case 0x20:
        case 0x33:
            a = 25.0f;
            b = 2.0f;
            c = 0.96f;
            d = 50.0f;
            break;
        case 0x1A:
            a = 32.0f;
            b = 6.0f;
            c = 0.96f;
            d = 40.0f;
            break;
        default:
            a = 32.0f;
            b = 12.0f;
            c = 0.96f;
            d = 30.0f;
            break;
        }
        motion = arena_allocate_tracked(0x11C);
        memset(motion, 0, 0x11C);
        motion->value_00 = 0;
        motion->value_10 = a;
        motion->value_08 = b;
        motion->value_0C = c;
        motion->value_04 = d;
        slot->motion_08 = motion;
    } else {
        slot->motion_08 = 0;
    }

    if (slot->object_00->flags_24 & 0x10) {
        effect = arena_allocate_tracked(0x70);
        memset(effect, 0, 0x70);
        ship_gun_display_init(effect);
        ship_display_worker_preset(effect, route->model_1E4, 0xB5A4, 0x2904);
        slot->effect_0C = effect;
    } else {
        slot->effect_0C = 0;
    }
    return slot;
}

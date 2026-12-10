typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f { f32 x; f32 y; f32 z; } Vec3f;
typedef struct Vec3s32 { s32 x; s32 y; s32 z; } Vec3s32;

typedef struct RouteResource {
    u8 pad_00[0x18];
    Vec3f *position_18;
    Vec3f *scale_1C;
    Vec3s32 *rotation_20;
    u8 pad_2C[0x08];
} RouteResource;

typedef struct RouteInfo {
    u8 pad_00[0x10];
    struct RouteSelector *selector_10;
    u8 pad_14[0x30];
    f32 field_44;
    f32 field_48;
    f32 field_4C;
    f32 field_50;
    f32 field_54;
    f32 field_58;
} RouteInfo;

typedef struct RouteSelector {
    s32 type;
    u8 pad_04[0x20];
    u32 value_24;
} RouteSelector;

typedef struct RouteObject {
    u8 pad_000[0x38];
    f32 field_038;
    f32 field_03C;
    f32 field_040;
    s32 field_044;
    s32 field_048;
    s32 field_04C;
    u8 pad_050[0xB4];
    f32 field_104;
    f32 field_108;
    f32 field_10C;
    u8 pad_110[0xAC];
    RouteResource *resource_1BC;
    u8 pad_1C0[0x08];
    RouteInfo *info_1C8;
} RouteObject;

typedef struct ParserState {
    u8 pad_00[0x1C];
    u8 *cursor_1C;
} ParserState;

extern f32 lbl_8034C248;
extern f32 lbl_8034C28C;
extern f32 script_eval_expression(u8 **cursor);
extern RouteObject *actor_find_by_id(u16 identifier);
extern RouteObject *actor_script_target(RouteObject *object);
extern void collision_list_update_world(RouteResource *resource);

/* Script opcode 0x98 (script_opcode_table handler): for each listed actor id, reset the
 * actor and its selector-linked partner to the pose stored in info_1C8 and
 * reapply the transform resource. */
s32 script_cmd_reset_actor_poses(u32 flags, ParserState *state)
{
    u16 masked_flags = flags;
    u8 *cursor;
    u8 *values;
    u32 count;
    u32 i;
    s32 value;
    s32 secondary_value;
    u16 identifier;
    RouteObject *object;
    f32 scale;
    f32 sentinel;

    if ((flags & 1) != 0) {
        cursor = state->cursor_1C;
        i = 0;
        sentinel = lbl_8034C248;
        /* 65536 / 360: degrees to 16-bit angle units. */
        scale = lbl_8034C28C;
        values = (cursor += 4);
        cursor += 4;
        count = *(u32 *)values;

        for (; i < count; i++) {
            if (sentinel == *(f32 *)cursor) {
                cursor += 4;
                value = 0x7FFFFFFF;
            } else {
                value = (s32)script_eval_expression(&cursor);
            }

            identifier = (u16)value;
            /* Lookup results are not null-checked (retail). */
            object = actor_script_target(actor_find_by_id(identifier));
            object->field_038 = object->info_1C8->field_44;
            object->field_03C = object->info_1C8->field_48;
            object->field_040 = object->info_1C8->field_4C;
            object->field_044 = (s32)(scale * object->info_1C8->field_50);
            object->field_048 = (s32)(scale * object->info_1C8->field_54);
            object->field_04C = (s32)(scale * object->info_1C8->field_58);
            object->field_104 = object->field_038;
            object->field_108 = object->field_03C;
            object->field_10C = object->field_040;
            object->resource_1BC->position_18->x = object->field_038;
            object->resource_1BC->position_18->y = object->field_03C;
            object->resource_1BC->position_18->z = object->field_040;
            object->resource_1BC->rotation_20->x = object->field_044;
            object->resource_1BC->rotation_20->y = object->field_048;
            object->resource_1BC->rotation_20->z = object->field_04C;
            collision_list_update_world(object->resource_1BC);

            /* Partner id: selector value for types above 8, otherwise id 0. */
            if (object->info_1C8->selector_10->type > 8) {
                secondary_value = object->info_1C8->selector_10->value_24;
            } else {
                secondary_value = 0;
            }
            identifier = (u16)secondary_value;
            object = actor_script_target(actor_find_by_id(identifier));
            object->field_038 = object->info_1C8->field_44;
            object->field_03C = object->info_1C8->field_48;
            object->field_040 = object->info_1C8->field_4C;
            object->field_044 = (s32)(scale * object->info_1C8->field_50);
            object->field_048 = (s32)(scale * object->info_1C8->field_54);
            object->field_04C = (s32)(scale * object->info_1C8->field_58);
            object->field_104 = object->field_038;
            object->field_108 = object->field_03C;
            object->field_10C = object->field_040;
            object->resource_1BC->position_18->x = object->field_038;
            object->resource_1BC->position_18->y = object->field_03C;
            object->resource_1BC->position_18->z = object->field_040;
            object->resource_1BC->rotation_20->x = object->field_044;
            object->resource_1BC->rotation_20->y = object->field_048;
            object->resource_1BC->rotation_20->z = object->field_04C;
            collision_list_update_world(object->resource_1BC);
        }
        state->cursor_1C = cursor;
    }

    /* One-shot command: the parse call returns 0, so no record is inserted. */
    if ((masked_flags & 8) != 0) {
        return 1;
    }
    return 0;
}

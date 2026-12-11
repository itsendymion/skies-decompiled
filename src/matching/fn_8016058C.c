typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct ScriptPathSnapGroundRecord {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    u8 pad_0C[0x1C];
    s32 selector_28;
    u8 pad_2C[4];
} ScriptPathSnapGroundRecord;

typedef struct ScriptPathSnapGroundResource {
    u8 pad_00[0x24];
    s16 field_24;
    s16 field_26;
    u16 field_28;
    u16 field_2A;
    s16 field_2C;
    s16 field_2E;
    u16 field_30;
} ScriptPathSnapGroundResource;

typedef struct ScriptPathSnapGroundState {
    u8 pad_00[0x38];
    f32 value_38;
    f32 value_3C;
    f32 value_40;
    u8 pad_44[0x174];
    ScriptPathSnapGroundResource *resource_1B8;
} ScriptPathSnapGroundState;

typedef struct ScriptPathSnapGroundQuery {
    f32 value_00;
    f32 value_04;
    f32 value_08;
    f32 result_0C;
    s16 valid_10;
} ScriptPathSnapGroundQuery;

__declspec(section ".sdata2") extern const f32 lbl_8034AA9C;

extern void ground_probe_state_init(s32 first, u16 second, ScriptPathSnapGroundResource *resource);
extern int ground_floor_named_mesh(f32 *context, ScriptPathSnapGroundResource *resource,
                       s32 limit, u16 selector);
extern int ground_heights_below(u32 selector, ScriptPathSnapGroundQuery *query, s32 count);

void script_path_snap_ground(s32 count, ScriptPathSnapGroundRecord *records,
                 ScriptPathSnapGroundState *state) {
    ScriptPathSnapGroundRecord *record;
    ScriptPathSnapGroundState *owner;
    s32 index;
    u16 resource_value;
    s32 has_resource;
    s32 resource_selector;
    u16 saved_field;
    f32 fallback_value;
    f32 context[3];
    ScriptPathSnapGroundQuery query;

    has_resource = 0;
    index = 0;
    record = records;
    owner = state;
    for (; index < count; record++, index++) {
        if (record->selector_28 == 0x7FFFFFFF) {
            if (index == 0) {
                if (owner->resource_1B8 != 0) {
                    record->selector_28 = owner->resource_1B8->field_2E;
                } else {
                    record->selector_28 = 0;
                }
            } else {
                record->selector_28 = (record - 1)->selector_28;
            }
        }

        if (lbl_8034AA9C != record->value_04) {
            continue;
        }

        switch (record->selector_28) {
        case -1:
            goto selector_fallback;
        default:
            goto active_selector;
        }

selector_fallback:
        if (index == 0) {
            fallback_value = owner->value_3C;
        } else {
            fallback_value = (record - 1)->value_04;
        }
        record->value_04 = fallback_value;
        continue;

active_selector:
        if (owner->resource_1B8 != 0) {
            resource_value = owner->resource_1B8->field_2A;
            has_resource = 1;
            resource_selector = owner->resource_1B8->field_28;
        } else {
            resource_selector = 0xFFFF;
        }

        context[0] = record->value_00;
        context[1] = owner->value_3C;
        context[2] = record->value_08;

        if (owner->resource_1B8 != 0) {
            saved_field = owner->resource_1B8->field_30;
            ground_probe_state_init(0xFFFF, (u16)record->selector_28,
                         owner->resource_1B8);
            if (ground_floor_named_mesh(context, owner->resource_1B8, 0xFFFF,
                            (u16)record->selector_28) == 0) {
                context[1] = owner->value_3C;
            }
            owner->resource_1B8->field_30 = saved_field;
        } else {
            query.value_00 = record->value_00;
            query.value_04 = owner->value_3C;
            query.value_08 = record->value_08;
            if (ground_heights_below(0xFFFF, &query, 1) != 0) {
                if (query.valid_10 != 0) {
                    context[1] = query.result_0C;
                } else {
                    context[1] = owner->value_3C;
                }
            }
        }

        record->value_04 = context[1];
        context[0] = owner->value_38;
        context[2] = owner->value_40;
        if ((resource_selector != 0xFFFF || has_resource != 0) &&
            owner->resource_1B8 != 0) {
            ground_floor_named_mesh(context, owner->resource_1B8, 0xFFFF,
                        resource_value);
        } else {
            owner->value_3C = context[1];
        }
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipMapCursorStateStepBasis {
    f32 values[9];
} ShipMapCursorStateStepBasis;

typedef struct ShipMapCursorStateStepLink {
    u8 pad_00[4];
    u32 count_04;
} ShipMapCursorStateStepLink;

typedef struct ShipMapCursorStateStepObject {
    u8 pad_00[0x38];
    f32 position_38[3];
    u8 pad_44[0xA4];
    ShipMapCursorStateStepLink *link_E8;
    u8 pad_EC[0xA0];
    f32 limit_18C;
    f32 scale_190;
} ShipMapCursorStateStepObject;

typedef struct ShipMapCursorStateStepRecord {
    u8 pad_00[4];
    s8 kind_04;
    s8 active_05;
    u8 pad_06[0x11];
    s8 moved_17;
    u8 pad_18[0xC];
    u32 flags_24;
    u8 pad_28[0xA];
    s16 mode_32;
    u8 pad_34[4];
    f32 position_38[3];
    u8 pad_44[0xE8];
    f32 rate_12C;
    f32 offset_130;
    u8 pad_134[4];
    s32 pending_138;
} ShipMapCursorStateStepRecord;

typedef struct ShipMapCursorStateStepState {
    u8 pad_00[0xC0];
    u8 moved_C0;
} ShipMapCursorStateStepState;

extern ShipMapCursorStateStepState script_byte_variables;

extern void ship_lane_table_sample(ShipMapCursorStateStepBasis *out, s32 mode, f32 angle);
extern void ship_object_copy_transform_state(ShipMapCursorStateStepObject *object, ShipMapCursorStateStepRecord *record);

static inline s32 fn_801253E8_sync(ShipMapCursorStateStepObject *object, ShipMapCursorStateStepRecord *record)
{
    s16 i;
    s32 changed;
    f32 delta;

    changed = 0;
    for (i = 0; i < 3; i++) {
        delta = object->position_38[i] - record->position_38[i];
        if ((delta <= -1.0f) | (delta >= 1.0f)) {
            changed = 1;
            record->position_38[i] = object->position_38[i];
        }
    }
    return changed;
}

void ship_map_cursor_state_step(ShipMapCursorStateStepObject *object, ShipMapCursorStateStepRecord *record)
{
    ShipMapCursorStateStepBasis current;
    ShipMapCursorStateStepBasis next;
    s8 previous;
    s32 mode;
    s32 ready;

    switch (record->kind_04) {
    case 0x24:
        if (record->moved_17 == 2) {
            if (object->link_E8 == 0) {
                ready = 0;
            } else if (object->limit_18C > (f32)object->link_E8->count_04 - record->rate_12C * object->scale_190 - record->offset_130) {
                ready = 1;
            } else {
                ready = 0;
            }
            if (ready == 1 && record->active_05 == 2) {
                record->moved_17 = 0;
                script_byte_variables.moved_C0 = record->moved_17;
            }
        } else {
            ship_lane_table_sample(&current, 1, 0.0f);
            ship_lane_table_sample(&next, 1, 1.0f);
            if (next.values[1] - current.values[1] >= 0.1f) {
                record->pending_138 = 1;
            } else if (record->pending_138 == 1) {
                record->pending_138 = 0;
                record->moved_17 = 2;
                script_byte_variables.moved_C0 = record->moved_17;
            }
        }
        break;
    case 0x1B:
        previous = script_byte_variables.moved_C0;
        if (record->mode_32 != 0) {
            if (fn_801253E8_sync(object, record) == 1) {
                record->moved_17 = 1;
            }
            script_byte_variables.moved_C0 = record->moved_17;
        }
        if (previous == 2) {
            ship_object_copy_transform_state(object, record);
            record->moved_17 = 0;
            record->mode_32 = 1;
            script_byte_variables.moved_C0 = record->moved_17;
        }
        break;
    case 0x19:
        previous = script_byte_variables.moved_C0;
        if (record->mode_32 != 0) {
            if (fn_801253E8_sync(object, record) == 1) {
                record->moved_17 = 3;
                script_byte_variables.moved_C0 = record->moved_17;
            }
        } else if (previous == 2) {
            ship_object_copy_transform_state(object, record);
            record->moved_17 = 2;
            record->flags_24 |= 0x40;
            record->mode_32 = 1;
            script_byte_variables.moved_C0 = record->moved_17;
        }
        break;
    case 0x1A:
        mode = script_byte_variables.moved_C0;
        if (mode == 2) {
            record->moved_17 = 2;
            record->flags_24 &= ~0x8U;
        }
        break;
    case 0x1D:
        mode = script_byte_variables.moved_C0;
        if (mode == 1) {
            record->moved_17 = 1;
        } else {
            record->moved_17 = 0;
        }
        break;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct ShipRecordSyncPositionBasis {
    f32 values[9];
} ShipRecordSyncPositionBasis;

typedef struct ShipRecordSyncPositionObject {
    u8 pad_00[0x38];
    f32 position_38[3];
} ShipRecordSyncPositionObject;

typedef struct ShipRecordSyncPositionRecord {
    u8 pad_00[5];
    s8 active_05;
    u8 pad_06[4];
    s16 mode_0A;
    u8 pad_0C[0x0B];
    s8 moved_17;
    u8 pad_18[8];
    s16 index_20;
    u8 pad_22[0x16];
    f32 position_38[3];
    u8 pad_44[0xDC];
    f32 angle_120;
} ShipRecordSyncPositionRecord;

typedef struct ShipRecordSyncPositionState {
    u8 pad_00[0xC0];
    s8 moved_C0;
} ShipRecordSyncPositionState;

extern ShipRecordSyncPositionState script_byte_variables;
extern s32 ship_route_entry_index;

extern void ship_lane_table_sample(ShipRecordSyncPositionBasis *out, s32 mode, f32 angle);
extern void ship_object_copy_transform_state(ShipRecordSyncPositionObject *object, ShipRecordSyncPositionRecord *record);

static inline s32 fn_80125820_differs(const ShipRecordSyncPositionBasis *current, const ShipRecordSyncPositionBasis *next)
{
    s16 i;
    f32 delta;

    for (i = 0; i < 3; i++) {
        delta = current->values[i] - next->values[i];
        if ((delta <= -0.01f) | (delta >= 0.01f)) {
            return 1;
        }
    }
    return 0;
}

static inline s32 fn_80125820_sync(ShipRecordSyncPositionObject *object, ShipRecordSyncPositionRecord *record)
{
    s16 i;
    s32 changed;
    f32 delta;

    changed = 0;
    for (i = 0; i < 3; i++) {
        delta = object->position_38[i] - record->position_38[i];
        if ((delta <= -0.01f) | (delta >= 0.01f)) {
            changed = 1;
            record->position_38[i] = object->position_38[i];
        }
    }
    return changed;
}

void ship_record_sync_position(ShipRecordSyncPositionObject *object, ShipRecordSyncPositionRecord *record)
{
    ShipRecordSyncPositionBasis next;
    ShipRecordSyncPositionBasis current;

    if (record->mode_0A != 0) {
        return;
    }
    if (record->moved_17 == 0 && record->active_05 == 0) {
        if (fn_80125820_sync(object, record) != 0) {
            record->moved_17 = 1;
            script_byte_variables.moved_C0 = record->moved_17;
        }
    }
    if (record->moved_17 == 1 && record->active_05 == 1) {
        f32 angle = 1.0f + record->angle_120;

        ship_lane_table_sample(&current, 1, record->angle_120);
        ship_lane_table_sample(&next, 1, angle);
        if (fn_80125820_differs(&current, &next) == 0 &&
            ship_route_entry_index == record->index_20 - 1) {
            ship_object_copy_transform_state(object, record);
            record->moved_17 = 0;
            script_byte_variables.moved_C0 = record->moved_17;
        }
    }
}

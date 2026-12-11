typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipSelectorUpdateWorkRecordRecord {
    u8 pad_00[4];
    s8 mode_04;
    u8 field_05;
    s8 field_06;
    u8 field_07;
    u8 pad_08[0x0F];
    s8 active_17; /* base selection (ship_animation_transition_handoff base_17) */
    u8 pad_18[2];
    s16 field_1A; /* transition-running flag (changing_1A) */
    u8 pad_1C[4];
    s16 field_20;
    u8 pad_22[0x10];
    s16 field_32;
    u8 pad_34[0x1C];
    s32 field_50; /* sample cached */
    float value_54;
    float value_58;
    float value_5C;
    s32 value_60;
    s32 value_64;
    s32 value_68;
} ShipSelectorUpdateWorkRecordRecord;

typedef struct ShipSelectorUpdateWorkRecordNode {
    ShipSelectorUpdateWorkRecordRecord *record_00;
    u8 pad_04[4];
    void *buffer_08;
} ShipSelectorUpdateWorkRecordNode;

typedef struct ShipSelectorUpdateWorkRecordState {
    u8 pad_000[0x23C];
    ShipSelectorUpdateWorkRecordNode *node_23C;
} ShipSelectorUpdateWorkRecordState;

typedef struct ShipSelectorUpdateWorkRecordSample {
    float x;
    float y;
    float z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
    u8 pad_18[0x10];
} ShipSelectorUpdateWorkRecordSample;

extern float lbl_8034A350;
extern u8 script_byte_variables[];
extern s32 ship_route_entry_index;

extern void ship_path_sample_forward(ShipSelectorUpdateWorkRecordSample *output, s32 mode, float angle);
extern void ship_route_record_set_byte_07(u8 *object, u8 value);
extern void ship_selector_record_settle(ShipSelectorUpdateWorkRecordState *state,
                        ShipSelectorUpdateWorkRecordRecord *record,
                        s32 mask);
extern void script_request_queue(s32 identifier);

/* Route slot record update (second step of ship_selector_route_callback): caches the first
   non-zero sample, then applies the record's mode 0x18/0x19/0x1B/0x1D to
   its base selection (+0x17), mirrored into script_byte_variables[0xC0]. */
void ship_selector_update_work_record(ShipSelectorUpdateWorkRecordState *state) {
    ShipSelectorUpdateWorkRecordNode *node = state->node_23C;
    ShipSelectorUpdateWorkRecordRecord *record = node->record_00;
    ShipSelectorUpdateWorkRecordSample sample;

    if (node->buffer_08 != 0) {
        *(s32 *)node->buffer_08 = 0;
    }

    if (record->field_50 == 0) {
        ship_path_sample_forward(&sample, 1, lbl_8034A350);
        if (lbl_8034A350 != sample.x ||
            lbl_8034A350 != sample.y ||
            lbl_8034A350 != sample.z ||
            0 != sample.angle_x ||
            0 != sample.angle_y ||
            0 != sample.angle_z) {
            record->value_54 = sample.x;
            record->value_58 = sample.y;
            record->value_5C = sample.z;
            record->value_60 = sample.angle_x;
            record->value_64 = sample.angle_y;
            record->value_68 = sample.angle_z;
            record->field_50 = 1;
        }
    }

    /* Gate below: current weighted entry (ship_route_entry_index) is 0 or this
       record's field_20. */
    switch (record->mode_04) {
    case 0x19:
        if (record->active_17 == 2) {
            break;
        }
        if (!((ship_route_entry_index == 0) | (ship_route_entry_index == record->field_20))) {
            break;
        }
        if (record->active_17 == 3) {
            record->field_32 = 0;
            record->active_17 = 2;
            script_byte_variables[0xC0] = record->active_17;
            record->field_1A = 0;
            record->field_06 = -1;
            record->field_05 = 2;
            ship_route_record_set_byte_07((u8 *)record, 0);
            break;
        }
        /* fall through */
    case 0x18:
        if (record->active_17 == 0) {
            break;
        }
        if (!((ship_route_entry_index == 0) | (ship_route_entry_index == record->field_20))) {
            break;
        }
        record->active_17 = 0;
        script_byte_variables[0xC0] = record->active_17;
        record->field_1A = 0;
        record->field_06 = -1;
        record->field_05 = 0;
        ship_route_record_set_byte_07((u8 *)record, 0);
        script_request_queue(0x74CC); /* id 0x74CC: meaning unknown */
        break;

    case 0x1D:
        if (ship_route_entry_index == 0) {
            ship_selector_record_settle(state, record, 0x100);
        }
        break;

    case 0x1B:
        if (record->active_17 == 0) {
            break;
        }
        if (!((ship_route_entry_index == 0) | (ship_route_entry_index == record->field_20))) {
            break;
        }
        record->active_17 = 0;
        break;
    }
}

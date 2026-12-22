typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct ShipCameraInitCurrentEntryEntry {
    u8 pad_00[4];
    s32 field_04;
    s32 field_08;
    void *field_0C;
    void *field_10;
    void *field_14;
    void *field_18;
} ShipCameraInitCurrentEntryEntry;

typedef struct ShipCameraInitCurrentEntryState {
    s32 field_00;
    u8 pad_04[0x0C];
    s32 field_10;
    s32 field_14;
    void *field_18;
    s32 field_1C;
    ShipCameraInitCurrentEntryEntry entries[1];
} ShipCameraInitCurrentEntryState;

typedef struct ShipCameraInitCurrentEntryObject {
    u8 pad_00[0x1A08];
    void *field_1A08;
    void *field_1A0C;
} ShipCameraInitCurrentEntryObject;

extern s32 ship_round_phase;
extern s32 ship_view_side;
extern s32 ship_rule_turn;
extern void *ship_auto_camera_command_value(ShipCameraInitCurrentEntryObject *object, s32 value,
                         void *entry_data);

void ship_camera_init_current_entry(ShipCameraInitCurrentEntryState *state, void *table,
                 ShipCameraInitCurrentEntryObject *object)
{
    ShipCameraInitCurrentEntryEntry *entry = &state->entries[state->field_1C];
    s32 value;
    void *result;

    value = *(s16 *)((u8 *)table
        + ship_rule_turn * 0xC80
        + ship_round_phase * 0x320
        + ship_view_side * 0x190
        + entry->field_04 * 0x32
        + state->field_00 * 2);
    if (value == -1) {
        value = state->field_10;
    }

    entry->field_08 = value;
    state->field_14 = value;
    state->field_10 = value;
    result = ship_auto_camera_command_value(object, value, entry->field_18);
    entry->field_0C = result;
    entry->field_10 = object->field_1A08;
    entry->field_14 = object->field_1A0C;
    state->field_18 = result;
}

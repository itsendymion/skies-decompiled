typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipSelectorAdvanceToWantedRowTarget {
    char pad_00[0x04];
    u32 value_04;
} ShipSelectorAdvanceToWantedRowTarget;

typedef struct ShipSelectorAdvanceToWantedRowOwner {
    char pad_00[0xE8];
    ShipSelectorAdvanceToWantedRowTarget *target_E8;
    char pad_EC[0xA0];
    f32 limit_18C;
    f32 scale_190;
} ShipSelectorAdvanceToWantedRowOwner;

typedef struct ShipSelectorAdvanceToWantedRowTable {
    s8 rows_00[0xC0];
    f32 rate_C0;
    f32 offset_C4;
} ShipSelectorAdvanceToWantedRowTable;

typedef struct ShipSelectorAdvanceToWantedRowState {
    char pad_00[0x05];
    s8 current_05;
    s8 wanted_06;
    s8 kind_07;
    char pad_08[0x06];
    s16 flags_0E;
    u8 mode_10;
    char pad_11[0x01];
    s8 lock_12;
    char pad_13[0x04];
    s8 row_17;
    char pad_18[0x02];
    s16 field_1A;
    char pad_1C[0x50];
    ShipSelectorAdvanceToWantedRowTable table_6C;
} ShipSelectorAdvanceToWantedRowState;

extern void script_request_queue_tag1(s32 sound);

void ship_selector_pick_row_by_range(ShipSelectorAdvanceToWantedRowOwner *owner, ShipSelectorAdvanceToWantedRowState *state)
{
    s16 i;
    s8 *row;
    s8 *entry;
    s32 offset;
    s8 current;
    s32 row_index;
    s32 ok;
    ShipSelectorAdvanceToWantedRowTable *table;

    table = &state->table_6C;
    row_index = state->row_17;
    offset = row_index * 0xE;
    current = state->current_05;
    row = table->rows_00 + offset;
    if (current == row[0]) {
        return;
    }
    if (owner->target_E8 == 0) {
        ok = 0;
    } else if (owner->limit_18C > (f32)owner->target_E8->value_04 - table->rate_C0 * owner->scale_190 - table->offset_C4) {
        ok = 1;
    } else {
        ok = 0;
    }
    if (ok == 1) {
        state->field_1A = 0;
        for (entry = row, i = 0; i < 12; entry++, i++) {
            if (entry[2] == 0xFF) {
                return;
            }
            if (state->wanted_06 == entry[2]) {
                state->current_05 = table->rows_00[offset + i + 3];
                state->kind_07 = 2;
                return;
            }
        }
    } else if (row_index == 1 && current == table->rows_00[0x10]) {
        state->field_1A = 0;
        state->wanted_06 = -2;
        state->current_05 = table->rows_00[0x11];
        state->kind_07 = 5;
        script_request_queue_tag1(0x74CC);
    }
}

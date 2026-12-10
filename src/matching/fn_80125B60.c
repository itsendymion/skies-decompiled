typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn80125B60Target {
    char pad_00[0x04];
    u32 value_04;
} Fn80125B60Target;

typedef struct Fn80125B60Owner {
    char pad_00[0xE8];
    Fn80125B60Target *target_E8;
    char pad_EC[0xA0];
    f32 limit_18C;
    f32 scale_190;
} Fn80125B60Owner;

typedef struct Fn80125B60Table {
    s8 rows_00[0xC0];
    f32 rate_C0;
    f32 offset_C4;
} Fn80125B60Table;

typedef struct Fn80125B60State {
    char pad_00[0x05];
    s8 current_05;
    s8 wanted_06;
    char pad_07[0x07];
    s16 flags_0E;
    signed char mode_10;
    char pad_11[0x01];
    s8 lock_12;
    char pad_13[0x04];
    s8 row_17;
    char pad_18[0x02];
    s16 field_1A;
    char pad_1C[0x50];
    Fn80125B60Table table_6C;
} Fn80125B60State;

void ship_selector_advance_to_wanted_row(Fn80125B60Owner *owner, Fn80125B60State *state)
{
    Fn80125B60Table *table;
    s16 i;
    s8 *row;
    s32 offset;
    s32 ok;
    s32 current;

    table = &state->table_6C;
    if (((state->mode_10 & 0x7F) != 0) | (state->flags_0E != 0)) {
        return;
    }
    if (state->lock_12 != 0) {
        return;
    }
    offset = state->row_17 * 0xE;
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
    if (ok != 1) {
        return;
    }
    state->field_1A = 0;
    for (i = 0; i < 12; row++, i++) {
        if (row[2] == 0xFF) {
            return;
        }
        if (state->wanted_06 == row[2]) {
            state->current_05 = table->rows_00[offset + i + 3];
            return;
        }
    }
}

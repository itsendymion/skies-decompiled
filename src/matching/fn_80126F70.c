typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;

typedef struct Fn80126F70Entry {
    s8 kind_00;
    s8 up_01;
    s8 down_02;
    s8 pad_03;
    s8 limit_04;
    char pad_05[0x0F];
} Fn80126F70Entry;

typedef struct Fn80126F70State {
    char pad_00[0x05];
    s8 current_05;
    char pad_06[0x06];
    s16 count_0C;
    s16 flags_0E;
    u8 mode_10;
    s8 page_11;
    char pad_12[0x05];
    s8 row_17;
    char pad_18[0x54];
    s8 table_6C[0x48];
    Fn80126F70Entry entries_B4[1];
} Fn80126F70State;

void ship_menu_cursor_hold_step(void *unused, Fn80126F70State *state)
{
    s32 current;
    s8 *table;
    s32 up;
    s32 down;
    short selected;
    Fn80126F70Entry *entry;
    s32 limit;
    current = state->current_05;
    table = state->table_6C;
    entry = (Fn80126F70Entry *)(table + state->page_11 * 0x14 + 0x48);
    selected = table[state->row_17 * 0xE];
    up = entry->up_01;
    down = entry->down_02;
    limit = entry->limit_04;

    if (current == selected && (state->flags_0E & 1)) {
        return;
    }
    if (current == selected && (state->flags_0E & 4)) {
        state->count_0C--;
        if (state->count_0C > 0) {
            return;
        }
        state->count_0C = 0;
        state->flags_0E = 0;
        return;
    }
    if ((state->mode_10 & 0x7F) == 0) {
        return;
    }
    if (current == up) {
        if (state->count_0C >= (u8)limit) {
            return;
        }
        state->count_0C++;
        return;
    }
    if (current != down) {
        return;
    }
    if (state->count_0C <= 0) {
        return;
    }
    state->count_0C--;
}

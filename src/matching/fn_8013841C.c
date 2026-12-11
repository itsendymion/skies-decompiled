typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipPartyGridCursorStepInput {
    u32 current_00;
    u32 previous_04;
    u32 pressed_08;
    u32 repeat_0C;
    u8 pad_10[0x14];
} ShipPartyGridCursorStepInput;

typedef struct ShipPartyGridCursorStepCursor {
    u8 pad_00[2];
    s8 member_02;
    u8 pad_03[2];
    s8 column_05;
    u8 pad_06;
    s8 row_07;
    u8 pad_08[2];
    u8 dirty_0A;
    u8 pad_0B[5];
    s8 slots_10[6];
    s16 value_16;
} ShipPartyGridCursorStepCursor;

extern ShipPartyGridCursorStepInput lbl_8030A6D4[];
extern s32 active_pad_index;

extern u8 *ship_party_record(void);
extern s32 ship_skill_collect_learned_sorted(u8 *out, s8 *mask, s32 kind);
extern void ship_battle_list_set_highlighted_row(s8 row);
extern void ship_battle_list_set_selected_tab(s8 column);
extern void ship_skill_menu_build_rows(s32 member, s32 value, s8 *slots);
extern void ship_name_caption_set_hidden(s32 flag);
extern void sound_effect_play(s32 id, s32 a, s32 b);

static inline s8 *member_mask(s32 member)
{
    s8 *mask = 0;

    if (member >= 0 && member < 4) {
        mask = (s8 *)(ship_party_record() + member * 0x1C + 0x1C6);
    }
    return mask;
}

static inline void move_column(ShipPartyGridCursorStepCursor *cursor, u32 repeat)
{
    s32 column_step;
    s32 column;
    s32 offset;
    s32 count;
    s32 member_2;
    s32 j;
    s32 member;
    s8 *mask;
    s32 found_2;
    s32 slot_2;
    s32 new_row;
    s32 k;
    s32 base;
    u8 out[6];

    base = cursor->column_05;
    member = cursor->member_02;
    column_step = 0;
    if (repeat & 1) {
        column_step = -1;
    }
    if (repeat & 2) {
        column_step += 1;
    }
    column = base + column_step;
    if (column < 0) {
        column = 5;
    }
    if (column > 5) {
        column = 0;
    }
    column_step = (column_step > -1) ? column_step : -1;
    column_step = (column_step < 1) ? column_step : 1;
    if (column_step != 0) {
        for (j = 0, offset = member * 0x1C; j < 6; j++) {
            count = 0;
            mask = 0;
            if (member >= 0 && member < 4) {
                mask = (s8 *)(ship_party_record() + offset + 0x1C6);
            }
            if (mask != 0) {
                count = ship_skill_collect_learned_sorted(out, mask, column);
            }
            if (count > 0) {
                break;
            }
            column += column_step;
            if (column < 0) {
                column = 5;
            }
            if (column > 5) {
                column = 0;
            }
        }
    }
    if (cursor->column_05 == column) {
        return;
    }
    cursor->column_05 = column;
    ship_battle_list_set_selected_tab(cursor->column_05);
    member_2 = cursor->member_02;
    mask = member_mask(member_2);
    if (mask != 0) {
        ship_skill_collect_learned_sorted((u8 *)cursor->slots_10, mask, cursor->column_05);
    }
    new_row = cursor->row_07;
    if (new_row < 0) {
        new_row = 5;
    }
    if (new_row > 5) {
        new_row = 0;
    }
    for (k = 0; k < 6; k++) {
        slot_2 = cursor->slots_10[new_row];
        found_2 = 0;
        if (slot_2 >= 0 && slot_2 < 0x24) {
            found_2 = 1;
        }
        if (found_2) {
            break;
        }
        new_row--;
        if (new_row < 0) {
            new_row = 5;
        }
        if (new_row > 5) {
            new_row = 0;
        }
    }
    cursor->row_07 = new_row;
    ship_battle_list_set_highlighted_row(cursor->row_07);
    ship_skill_menu_build_rows(cursor->member_02, cursor->value_16, cursor->slots_10);
    if (cursor != 0) {
        cursor->dirty_0A = 0;
    }
    ship_name_caption_set_hidden(1);
    sound_effect_play(0xF, 1, 0);
}

void ship_party_grid_cursor_step(ShipPartyGridCursorStepCursor *cursor, s32 unused, s32 arg2)
{
    s32 found;
    s32 t;
    s32 slot;
    s32 row_step;
    s32 i;
    u32 repeat;
    s32 current;
    s32 row;

    if (cursor == 0) {
        return;
    }
    repeat = lbl_8030A6D4[active_pad_index].repeat_0C;
    current = cursor->row_07;
    row_step = 0;
    if (repeat & 8) {
        row_step = -1;
    }
    if (repeat & 4) {
        row_step += 1;
    }
    row = current + row_step;
    if (row < 0) {
        row = 5;
    }
    if (row > 5) {
        row = 0;
    }
    t = (row_step > -1) ? row_step : -1;
    row_step = (t < 1) ? t : 1;
    if (row_step != 0) {
        for (i = 0; i < 6; i++) {
            slot = cursor->slots_10[row];
            found = 0;
            if (slot >= 0 && slot < 0x24) {
                found = 1;
            }
            if (found) {
                break;
            }
            row += row_step;
            if (row < 0) {
                row = 5;
            }
            if (row > 5) {
                row = 0;
            }
        }
    }
    if (current != row) {
        cursor->row_07 = row;
        ship_battle_list_set_highlighted_row((s8)row);
        if (cursor != 0) {
            cursor->dirty_0A = 0;
        }
        ship_name_caption_set_hidden(1);
        sound_effect_play(0xF, 1, 0);
        return;
    }

    move_column(cursor, repeat);
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct MenuEntry {
    s8 active;
    s8 value_01;
    u8 pad_02[2];
    s16 value_04;
    u8 pad_06[10];
} MenuEntry;

typedef struct MenuRow {
    u8 pad_00[8];
    s8 active_08;
    s8 value_09;
    u8 pad_0A[2];
    s16 value_0C;
    u8 pad_0E[2];
} MenuRow;

typedef struct MenuData {
    s8 count;
    s8 category;
    s8 available;
    s8 selected;
    s8 page;
    s8 page_count;
    s8 transition;
    u8 flags;
    MenuEntry entries[8];
} MenuData;

typedef struct MenuTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0A];
    MenuData *data;
} MenuTask;

typedef struct InputState {
    u8 pad_00[8];
    u32 pressed;
    u32 repeat;
    u8 pad_10[0x14];
} InputState;

typedef struct PlayerRecord {
    s32 type;
    u8 pad_04[0x1C];
} PlayerRecord;

typedef struct PlayerObject {
    u8 pad_00[0x102];
    s16 field_102;
    s16 field_104;
} PlayerObject;

extern InputState pad_inputs[];
extern PlayerRecord battle_command_records[];
extern PlayerObject *battle_members[];
extern s32 battle_menu_display_open;
extern s32 active_pad_index;
extern s32 battle_turn_slot;
extern MenuTask *command_ring_task;
extern MenuTask *battle_category_menu;
extern MenuTask *battle_category_menu_task;

extern void *arena_allocate_tracked(s32 size);
extern void battle_item_menu_fill_page(MenuData *data);
extern void battle_menu_display_create_task(void *data);
extern void battle_menu_display_request_release(void *data);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern MenuTask *task_set_task(MenuTask *owner, void (*callback)(void));
extern void battle_menu_task_choose_member(void);
extern void battle_party_member_recompute_stats(s32 player);
extern void battle_command_store_and_open_cursor(MenuTask *task, s32 player, s16 value, s32 type);

void battle_menu_task_choose_category_entry(MenuTask *task) {
    MenuData *data;
    MenuEntry *entry;
    MenuRow *row;
    s32 current;
    s32 old_value;
    s32 value;
    s8 old_selection;
    u32 flags;

    switch (task->state) {
    case 0:
        task->state = 1;
        data = arena_allocate_tracked(0x88);
        task->data = data;
        data->category = 9;
        data->page = 0;
        battle_item_menu_fill_page(data);
        data->selected = -1;
        data->flags |= 1;
        break;

    case 1:
        if (battle_menu_display_open != 0) {
            break;
        }
        battle_menu_display_create_task(task->data);
        task->state = 2;
        battle_menu_display_open = 1;
        task->data->page = 0;
        break;

    case 2:
        data = task->data;
        flags = pad_inputs[active_pad_index].repeat;
        if ((flags & 1) != 0) {
            old_value = data->category;
            value = old_value;
            do {
                value--;
                if (value < 9) {
                    value = 14;
                }
            } while ((data->available & (1 << (value - 9))) == 0);
            if (value != old_value) {
                data->category = value;
                data->page = 0;
                battle_item_menu_fill_page(data);
                data->selected = -1;
                data->flags |= 1;
                sound_effect_play(0, 1, 0);
            }
        }
        flags = pad_inputs[active_pad_index].repeat;
        if ((flags & 2) != 0) {
            old_value = data->category;
            value = old_value;
            do {
                value++;
                if (value > 14) {
                    value = 9;
                }
            } while ((data->available & (1 << (value - 9))) == 0);
            if (value != old_value) {
                data->category = value;
                data->page = 0;
                battle_item_menu_fill_page(data);
                data->selected = -1;
                data->flags |= 1;
                sound_effect_play(0, 1, 0);
            }
        }

        flags = pad_inputs[active_pad_index].pressed;
        if ((flags & 0x100) != 0) {
            data->selected = 0;
            task->state = 3;
            sound_effect_play(0, 1, 2);
            break;
        }
        if ((flags & 0x200) != 0) {
            command_ring_task->state = 2;
            task->state = 7;
            sound_effect_play(0, 1, 7);
            break;
        }
        flags = pad_inputs[active_pad_index].repeat;
        if ((flags & 8) != 0) {
            data->selected = data->count - 1;
            task->state = 3;
            sound_effect_play(0, 1, 0);
        }
        flags = pad_inputs[active_pad_index].repeat;
        if ((flags & 4) != 0) {
            data->selected = 0;
            task->state = 3;
            sound_effect_play(0, 1, 0);
        }
        break;

    case 3:
        data = task->data;
        data->transition = 0;
        flags = pad_inputs[active_pad_index].pressed;
        if ((flags & 0x200) != 0) {
            task->state = 2;
            data->selected = -1;
            sound_effect_play(0, 1, 0);
        }
        if (data->selected < 0 || data->count == 0) {
            break;
        }

        flags = pad_inputs[active_pad_index].repeat;
        if ((flags & 8) != 0) {
            sound_effect_play(0, 1, 0);
            data->transition = 1;
            if (data->selected == 0) {
                task->state = 2;
                data->selected = -1;
                data->transition = 0;
            }
            break;
        }
        if ((flags & 4) != 0) {
            sound_effect_play(0, 1, 0);
            data->transition = 2;
            if (data->selected == data->count - 1) {
                task->state = 2;
                data->selected = -1;
                data->transition = 0;
            }
            break;
        }
        old_value = data->page;
            if ((flags & 1) != 0) {
                data->page--;
                if (data->page < 0) {
                    data->page = data->page_count - 1;
                }
                if (old_value != data->page) {
                    sound_effect_play(0, 1, 0);
                }
                battle_item_menu_fill_page(data);
                data->flags |= 1;
                data->selected = 0;
                break;
            }
            if ((flags & 2) != 0) {
                data->page++;
                if (data->page >= data->page_count) {
                    data->page = 0;
                }
                if (old_value != data->page) {
                    sound_effect_play(0, 1, 0);
                }
                battle_item_menu_fill_page(data);
                data->selected = 0;
                data->flags |= 1;
                break;
            }
        flags = pad_inputs[active_pad_index].pressed;
        if ((flags & 0x100) != 0) {
            current = battle_turn_slot;
            entry = &data->entries[data->selected];
            if (entry->active == 0) {
                break;
            }
            switch (data->category) {
            case 10:
                if (battle_category_menu_task == 0) {
                    task->state = 4;
                    battle_category_menu_task = task_set_task(battle_category_menu, battle_menu_task_choose_member);
                    sound_effect_play(0, 1, 2);
                }
                break;
            case 11:
                row = (MenuRow *)((u8 *)data + data->selected * 0x10);
                if (row->value_09 == -1) {
                    battle_members[current]->field_102 = -1;
                } else {
                    battle_members[current]->field_102 = row->value_0C;
                    sound_effect_play(0, 1, 0x16);
                }
                old_selection = data->selected;
                battle_item_menu_fill_page(data);
                data->selected = old_selection;
                data->flags |= 1;
                battle_party_member_recompute_stats(current);
                command_ring_task->state = 2;
                task->state = 7;
                break;
            case 12:
                row = (MenuRow *)((u8 *)data + data->selected * 0x10);
                if (row->value_09 == -1) {
                    battle_members[current]->field_104 = -1;
                } else {
                    battle_members[current]->field_104 = row->value_0C;
                    sound_effect_play(0, 1, 0x16);
                }
                old_selection = data->selected;
                battle_item_menu_fill_page(data);
                data->selected = old_selection;
                data->flags |= 1;
                battle_party_member_recompute_stats(current);
                command_ring_task->state = 2;
                task->state = 7;
                break;
            case 9:
                battle_command_store_and_open_cursor(task, current, entry->value_04, 5);
                battle_command_records[battle_turn_slot].type = 5;
                sound_effect_play(0, 1, 2);
                break;
            }
            break;
        }
        if ((flags & 0x400) != 0) {
            data->flags |= 2;
            task->state = 6;
            sound_effect_play(0, 1, 6);
        }
        break;

    case 4:
    case 5:
        break;

    case 6:
        if (pad_inputs[active_pad_index].pressed != 0) {
            task->state = 3;
            task->data->flags &= ~2;
            sound_effect_play(0, 1, 7);
        }
        break;

    case 7:
        task->flags |= 0x40;
        battle_category_menu = 0;
        battle_menu_display_request_release(task->data);
        battle_menu_display_open = 0;
        break;
    }
}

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

typedef struct MenuData {
    s8 count;
    s8 category;
    s8 available;
    s8 selected;
    s8 page;
    s8 page_count;
    s8 transition;
    s8 flags;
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

extern InputState pad_inputs[];
extern PlayerRecord battle_command_records[];
extern s32 battle_menu_display_open;
extern s32 battle_special_menu_running;
extern s32 active_pad_index;
extern s32 battle_turn_slot;
extern MenuTask *command_ring_task;

extern void *arena_allocate_tracked(s32 size);
extern void battle_special_menu_fill(MenuData *data);
extern void battle_menu_display_create_task(void *data);
extern void battle_menu_display_request_release(void *data);
extern void sound_effect_play(s32 first, s32 second, s32 third);
extern void battle_command_store_and_open_cursor(MenuTask *task, s32 player, s16 value, s32 type);

void battle_special_menu_task(MenuTask *task)
{
    MenuData *data;
    MenuEntry *entry;
    s8 selected;
    u32 flags;

    switch (task->state) {
    case 0:
        task->state = 1;
        data = arena_allocate_tracked(0x88);
        task->data = data;
        battle_special_menu_fill(data);
        data->selected = 0;
        data->page = 0;
        data->page_count = 1;
        data->flags |= 1;
    case 1:
        if (battle_menu_display_open == 0) {
            battle_menu_display_create_task(task->data);
            task->state = 2;
            battle_menu_display_open = 1;
        }
        break;

    case 2:
        data = task->data;
        data->transition = 0;
        selected = data->selected;
        if (selected < 0) {
            break;
        }
        if (data->count > 1) {
            flags = pad_inputs[active_pad_index].repeat;
            if ((flags & 8) != 0) {
                data->transition = 1;
                sound_effect_play(0, 1, 0);
                break;
            }
            if ((flags & 4) != 0) {
                data->transition = 2;
                sound_effect_play(0, 1, 0);
                break;
            }
        }
        flags = pad_inputs[active_pad_index].pressed;
        if ((flags & 0x100) != 0) {
            entry = &data->entries[selected];
            if (entry->active != 0) {
                sound_effect_play(0, 1, 2);
                task->state = 4;
                battle_command_store_and_open_cursor(task, battle_turn_slot, entry->value_04, 8);
                battle_command_records[battle_turn_slot].type = 8;
            } else {
                sound_effect_play(0, 1, 3);
            }
        } else if ((flags & 0x200) != 0) {
            command_ring_task->state = 2;
            data->transition = 4;
            task->state = 7;
            data->flags &= ~1;
            sound_effect_play(0, 1, 7);
        } else if ((flags & 0x400) != 0) {
            data->flags |= 2;
            task->state = 6;
            sound_effect_play(0, 1, 6);
        }
        break;

    case 3:
        break;

    case 6:
        if (pad_inputs[active_pad_index].pressed != 0) {
            task->state = 2;
            task->data->flags &= ~2;
            sound_effect_play(0, 1, 7);
        }
        break;

    case 7:
        task->flags |= 0x40;
        battle_special_menu_running = 0;
        battle_menu_display_request_release(task->data);
        battle_menu_display_open = 0;
        break;
    }
}

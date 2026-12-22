typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef struct Entry {
    s8 active;
    u8 pad1[3];
    short kind;
    u8 pad6[10];
} Entry;
typedef struct State {
    s8 count;
    u8 p1[2];
    s8 selected;
    u8 page, mode, event;
    s8 flags;
    Entry entries[8];
} State;
typedef struct Task {
    u8 pad[0x18];
    u8 flags, state;
    u8 pad1A[10];
    State *data;
} Task;
typedef struct Input {
    u32 p0, p4, pressed, repeat, p10, p14, p18, p1C, p20;
} Input;
extern s8 game_progress[];
extern Input pad_inputs[];
extern int battle_turn_slot, battle_menu_display_open, active_pad_index, battle_skill_menu;
extern u32 battle_command_records[][8];
extern Task *command_ring_task;
extern State *arena_allocate_tracked(int);
extern void battle_smove_list(int, void *, State *);
extern void battle_menu_display_create_task(State *), battle_menu_display_request_release(State *);
extern void sound_effect_play(int, int, int);
extern void battle_command_store_and_open_cursor(Task *, int, int, int);
void battle_skill_menu_task(Task *task)
{
    State *s;
    Entry *entry;
    s8 selected;
    switch (task->state) {
    case 0:
        task->state = 1;
        s = arena_allocate_tracked(0x88);
        task->data = s;
        battle_smove_list(game_progress[0x328 + battle_turn_slot],
                    game_progress + game_progress[0x328 + battle_turn_slot] * 0x5C, s);
        s->selected = 0;
        s->page = 0;
        s->mode = 1;
        s->flags |= 1;
    case 1:
        if (battle_menu_display_open == 0) {
            battle_menu_display_create_task(task->data);
            task->state = 2;
            battle_menu_display_open = 1;
        }
        break;
    case 2:
        s = task->data;
        s->event = 0;
        selected = s->selected;
        if (selected >= 0) {
            if (s->count > 1) {
                if (pad_inputs[active_pad_index].repeat & 8) {
                    s->event = 1;
                    sound_effect_play(0, 1, 0);
                    break;
                }
                if (pad_inputs[active_pad_index].repeat & 4) {
                    s->event = 2;
                    sound_effect_play(0, 1, 0);
                    break;
                }
            }
            if (pad_inputs[active_pad_index].pressed & 0x100) {
                entry = &s->entries[selected];
                if (entry->active) {
                    sound_effect_play(0, 1, 2);
                    task->state = 4;
                    battle_command_store_and_open_cursor(task, battle_turn_slot, entry->kind, 2);
                    battle_command_records[battle_turn_slot][0] = 2;
                } else
                    sound_effect_play(0, 1, 3);
            } else if (pad_inputs[active_pad_index].pressed & 0x200) {
                command_ring_task->state = 2;
                s->event = 4;
                task->state = 7;
                s->flags &= ~1;
                sound_effect_play(0, 1, 7);
            } else if (pad_inputs[active_pad_index].pressed & 0x400) {
                s->flags |= 2;
                task->state = 6;
                sound_effect_play(0, 1, 6);
            }
        }
        break;
    case 3:
        break;
    case 6:
        if (pad_inputs[active_pad_index].pressed) {
            task->state = 2;
            task->data->flags &= ~2;
            sound_effect_play(0, 1, 7);
        }
        break;
    case 7:
        task->flags |= 0x40;
        battle_skill_menu = 0;
        battle_menu_display_request_release(task->data);
        battle_menu_display_open = 0;
        break;
    }
}

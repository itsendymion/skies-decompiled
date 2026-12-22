typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef int s32;
typedef unsigned int u32;

typedef struct Menu {
    s8 *availability;
    u8 count;
    s8 selected;
    u8 command, hint, actor, active;
    u8 unknown_0A[2];
} Menu;
typedef struct Task {
    u8 unknown_00[0x18];
    u8 flags, state;
    u8 unknown_1A[0xA];
    Menu *menu;
    u8 *panel;
} Task;
typedef struct Action {
    s32 type;
    u8 actor, unknown_05;
    s16 identifier;
    u8 unknown_08[5];
    s8 pending;
    u8 unknown_0E[0x12];
} Action;
typedef struct Actor {
    u8 unknown_00[0x1C];
    u32 flags;
    u8 unknown_20[0xDE];
    u8 count, unknown_FF;
    s8 choice;
} Actor;
typedef struct Battle {
    u8 unknown_00[5];
    s8 mode;
    s16 unknown_06, unknown_08, pending;
} Battle;
typedef struct Input {
    u32 held, unknown_04, pressed, repeat;
    u8 unknown_10[8];
    u32 counter;
    u8 unknown_1C[8];
} Input;
typedef struct Item {
    u8 unknown_00[0x14];
    s8 active;
    u8 unknown_15[0xF];
} Item;

extern s8 *battle_wheel_flags;
extern s8 battle_menu_readiness, battle_wheel_option6_ready;
extern s32 battle_menu_display_open, battle_party_left_to_act, battle_previous_selected_slot;
extern s32 battle_turn_slot, current_battle_phase_step, active_pad_index;
extern s32 battle_command_menu_mask, battle_command_menu_value;
extern Task *command_ring_task;
extern Battle *party_spirit;
extern Actor *battle_members[];
extern Action battle_command_records[];
extern Input pad_inputs[];
extern u8 item_records[];
extern u8 game_progress[];

extern void *arena_allocate_tracked(u32 size);
extern void arena_free_list0_clone(void *);
extern void battle_wheel_menu_create_task(Menu *);
extern void battle_wheel_menu_request_release(Menu *);
extern void battle_status_text_request_release(void *);
extern void battle_party_slot_character_id(void *);
extern s32 battle_slot_is_able(s8);
extern s32 battle_menu_readiness_score(void);
extern void battle_id_table_add(s16);
extern s32 party_member_has_learned(void *, s8);
extern void sound_effect_play(s32, s32, s32);
extern void battle_menu_dispatch_mode(s32);
extern s8 moon_stones_owned_mask(void);

static inline Item *item_record(s16 identifier)
{
    return (Item *)(item_records + (identifier - 240) * 36);
}

void battle_command_menu_task(Task *task)
{
    s32 i, available, current;
    s32 j;
    s8 pending;
    u8 *character;
    Menu *menu;

    switch (task->state) {
    case 0:
        task->state = 1;
        task->menu = arena_allocate_tracked(12);
        task->panel = arena_allocate_tracked(58);
        battle_wheel_flags = arena_allocate_tracked(7);
        battle_menu_display_open = 0;
        battle_wheel_menu_create_task(task->menu);
        battle_party_slot_character_id(task->panel);
        battle_command_records[current = battle_turn_slot].type = 3;
        available = 1;
        for (; current <= 3; current++) {
            if (current == 3) {
                available = 1;
            }
            if (battle_slot_is_able((s8)current) != 0) {
                available = 0;
                break;
            }
        }
        battle_party_left_to_act = available;
        if (party_spirit->mode == 1)
            battle_wheel_option6_ready = 0;
        else
            battle_wheel_option6_ready = 1;
        /* Initialization immediately prepares this actor's menu. */
    case 1:
        character = game_progress + (s8)game_progress[0x328 + battle_turn_slot] * 92;
        battle_menu_readiness = battle_menu_readiness_score();
        if (battle_menu_readiness == 0) {
            for (i = 0; i < 4; i++) {
                if ((battle_members[i]->flags & 0x6D00) == 0)
                    break;
            }
            if (i == battle_turn_slot && party_spirit->mode == 0)
                battle_wheel_option6_ready = 1;
        }
        current = battle_turn_slot;
        pending = battle_command_records[battle_turn_slot].pending;
        if (pending > 0) {
            switch (battle_command_records[battle_turn_slot].type) {
            case 5:
                if (battle_command_records[battle_turn_slot].identifier != -1 &&
                    item_record(battle_command_records[battle_turn_slot].identifier)->active != 0)
                    battle_id_table_add(battle_command_records[battle_turn_slot].identifier);
                break;
            case 1:
                battle_members[current]->count++;
            case 2:
            case 8:
                party_spirit->pending += pending;
                break;
            }
            battle_command_records[current].pending = 0;
        }
        battle_previous_selected_slot = -1;
        menu = task->menu;
        menu->count = 7;
        menu->availability = battle_wheel_flags;
        menu->actor = battle_turn_slot;
        menu->selected = 3;
        battle_wheel_flags[3] = 1;
        battle_wheel_flags[1] = 0;
        if ((battle_members[battle_turn_slot]->flags & 0x200) == 0) {
            for (j = 0; j < 36; j++) {
                if (party_member_has_learned(character, (s8)j) != 0) {
                    battle_wheel_flags[1] = 1;
                    break;
                }
            }
        }
        battle_wheel_flags[5] = 1;
        battle_wheel_flags[0] = 1;
        if (battle_members[battle_turn_slot]->flags & 0x1000)
            battle_wheel_flags[0] = 0;
        battle_wheel_flags[4] = 1;
        switch (battle_wheel_option6_ready) {
        case 1:
            battle_wheel_flags[6] = 1;
            battle_wheel_option6_ready = 0;
            break;
        case 0:
            battle_wheel_flags[6] = 0;
            break;
        }
        if (battle_menu_readiness != 0) {
            battle_wheel_flags[6] = 2;
            battle_wheel_option6_ready = 0;
        }
        battle_wheel_flags[2] = 0;
        for (i = 36; i < 60; i++) {
            if (party_member_has_learned(character, (s8)i) != 0) {
                battle_wheel_flags[2] = 1;
                break;
            }
        }
        task->state = 2;
        break;
    case 2:
        task->state = 3;
        break;
    case 3:
        menu = task->menu;
        menu->command = 0;
        menu->hint = 0;
        menu->active = 1;
        if (pad_inputs[active_pad_index].held & 8) {
            if (menu->selected != 6) menu->hint = 2;
        } else if (pad_inputs[active_pad_index].held & 4) {
            if (menu->selected != 0) menu->hint = 1;
        } else if (pad_inputs[active_pad_index].held & 1) {
            if (menu->selected != 6) menu->hint = 2;
        } else if (pad_inputs[active_pad_index].held & 2) {
            if (menu->selected != 0) menu->hint = 2;
        }
        if (menu->selected < 0) break;
        if (pad_inputs[active_pad_index].repeat & 8) {
            if (menu->selected != 6) {
                sound_effect_play(0, 1, 15);
                pad_inputs[active_pad_index].counter = 0;
                menu->command = 2;
            }
        } else if (pad_inputs[active_pad_index].repeat & 4) {
            if (menu->selected != 0) {
                sound_effect_play(0, 1, 15);
                pad_inputs[active_pad_index].counter = 0;
                menu->command = 1;
            }
        } else if (pad_inputs[active_pad_index].repeat & 1) {
            if (menu->selected != 6) {
                sound_effect_play(0, 1, 15);
                pad_inputs[active_pad_index].counter = 0;
                menu->command = 2;
            }
        } else if (pad_inputs[active_pad_index].repeat & 2) {
            if (menu->selected != 0) {
                sound_effect_play(0, 1, 15);
                pad_inputs[active_pad_index].counter = 0;
                menu->command = 1;
            }
        } else if (pad_inputs[active_pad_index].pressed & 0x100) {
            if (menu->availability[menu->selected] != 0) {
                battle_menu_dispatch_mode(menu->selected);
                sound_effect_play(0, 1, 2);
            } else {
                sound_effect_play(0, 1, 3);
            }
        } else if (pad_inputs[active_pad_index].pressed & 0x200) {
            i = battle_turn_slot;
            for (;;) {
                if (i <= 0) return;
                --i;
                if ((battle_members[i]->flags & 0x6D00) == 0) break;
            }
            current_battle_phase_step = 4;
            task->state = 4;
            sound_effect_play(0, 1, 15);
        } else {
            if (pad_inputs[active_pad_index].pressed & 0x400) {
                task->panel[0] = 1;
                task->state = 6;
                sound_effect_play(0, 1, 6);
            }
            if (pad_inputs[active_pad_index].pressed & 0x800) {
                s32 mask = moon_stones_owned_mask();
                battle_command_menu_mask = mask;
                if (mask != 0) {
                    s32 old, next;
                    old = battle_command_menu_value = battle_members[battle_turn_slot]->choice;
                    next = old;
                    do {
                        next++;
                        if (next > 5) next = 0;
                    } while ((mask & (1 << next)) == 0);
                    if (next != old) {
                        battle_command_menu_value = next;
                        sound_effect_play(0, 1, 0);
                        battle_members[battle_turn_slot]->choice = battle_command_menu_value;
                        task->panel[battle_turn_slot * 14 + 14] = battle_command_menu_value;
                        sound_effect_play(0, 1, 22);
                    }
                }
            }
        }
        break;
    case 6:
        if (pad_inputs[active_pad_index].pressed != 0) {
            task->state = 2;
            task->panel[0] = 0;
            sound_effect_play(0, 1, 7);
        }
        break;
    case 4:
        task->menu->active = 0;
        break;
    case 5:
        task->state = 4;
        break;
    case 7:
        task->flags |= 0x40;
        if (battle_wheel_flags != 0) {
            arena_free_list0_clone(battle_wheel_flags);
            battle_wheel_flags = 0;
        }
        command_ring_task = 0;
        battle_wheel_menu_request_release(task->menu);
        battle_status_text_request_release(task->panel);
        break;
    }
}

typedef signed char s8;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct PlayerSelection {
    u8 value;
    u8 pad_01[0x0D];
} PlayerSelection;

typedef struct MenuTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0A];
    void *data;
} MenuTask;

typedef struct MenuData {
    u8 count;
    s8 player;
    s8 available_players;
    s8 selected;
    u8 pad_04[3];
    u8 flags;
    u8 pad_08[6];
    PlayerSelection player_selections[4];
} MenuData;

typedef struct MenuEntry {
    u8 field_00;
    s8 field_01;
    s8 field_02;
    s8 field_03;
    u8 pad_04[8];
    short field_0C;
    u8 pad_0E[2];
} MenuEntry;

typedef struct InputState {
    u32 current;
    u32 previous;
    u32 pressed;
    u32 repeat;
    u32 hold_count;
    u32 repeat_limit;
    u32 repeat_row;
    u32 pad_1C;
    u32 pad_20;
} InputState;

typedef struct PlayerObject {
    u8 pad_00[0xB6];
    short selected_option;
    u8 pad_B8[0x48];
    u8 menu_player;
} PlayerObject;

typedef struct ChildTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0A];
    void *data;
} ChildTask;

typedef struct ParentTask {
    u8 pad_00[0x18];
    u8 flags;
    u8 state;
    u8 pad_1A[0x0E];
    MenuData *data_28;
} ParentTask;

extern u32 active_pad_index;
extern u32 battle_turn_slot;
extern InputState lbl_8030A6D4[];
extern PlayerObject *battle_members[];
extern ParentTask *command_ring_task;
extern ChildTask *battle_category_menu;
extern ChildTask *battle_category_menu_task;

extern void *arena_allocate_tracked(u32 size);
extern s8 moon_stones_owned_mask(void);
extern void battle_menu_icon_create_task(void *arg0);
extern void battle_menu_icon_request_release(void *arg0);
extern void battle_item_menu_fill_page(void *arg0);
extern void battle_party_member_recompute_stats(u32 index);
extern void sound_effect_play(int first, int second, int third);

void battle_menu_task_choose_member(MenuTask *task) {
    MenuData *data;
    MenuEntry *entries;
    PlayerObject **records;
    MenuData *output;
    int player;
    int old_value;
    int value;
    s8 old_selection;
    u32 flags;

    switch (task->state) {
    case 0:
        data = arena_allocate_tracked(0x88);
        task->data = data;
        data->selected = -1;
        data->count = 6;
        data->available_players = moon_stones_owned_mask();
        data->player = battle_members[battle_turn_slot]->menu_player;
        data->flags |= 1;
        battle_menu_icon_create_task(data);
        task->state = 2;
        break;

    case 2:
        data = task->data;
        flags = lbl_8030A6D4[active_pad_index].repeat;
        if ((flags & 1) != 0) {
            old_value = data->player;
            value = old_value;
            do {
                value--;
                if (value < 0) {
                    value = 5;
                }
            } while ((data->available_players & (1 << value)) == 0);
            if (value != old_value) {
                data->player = value;
                sound_effect_play(0, 1, 0);
            }
        }

        flags = lbl_8030A6D4[active_pad_index].repeat;
        if ((flags & 2) != 0) {
            old_value = data->player;
            value = old_value;
            do {
                value++;
                if (value > 5) {
                    value = 0;
                }
            } while ((data->available_players & (1 << value)) == 0);
            if (value != old_value) {
                data->player = value;
                sound_effect_play(0, 1, 0);
            }
        }

        flags = lbl_8030A6D4[active_pad_index].pressed;
        if ((flags & 0x100) != 0) {
            battle_category_menu->state = 3;
            task->state = 7;
            battle_members[battle_turn_slot]->menu_player = data->player;
            data = battle_category_menu->data;
            entries = (MenuEntry *)data;
            battle_members[battle_turn_slot]->selected_option = entries[data->selected].field_0C;
            old_selection = data->selected;
            battle_item_menu_fill_page(battle_category_menu->data);
            data->selected = old_selection;
            data->flags |= 1;
            battle_party_member_recompute_stats(battle_turn_slot);
            records = battle_members;
            output = command_ring_task->data_28;
            for (player = 0; player < 4; player++) {
                if (records[player] != 0) {
                    output->player_selections[player].value = records[player]->menu_player;
                }
            }
            sound_effect_play(0, 1, 22);
            command_ring_task->state = 2;
            battle_category_menu->state = 7;
            task->state = 7;
        } else if ((flags & 0x200) != 0) {
            battle_category_menu->state = 3;
            task->state = 7;
            sound_effect_play(0, 1, 7);
        }
        break;

    case 7:
        battle_menu_icon_request_release(task->data);
        task->flags |= 0x40;
        battle_category_menu_task = 0;
        break;
    }
}

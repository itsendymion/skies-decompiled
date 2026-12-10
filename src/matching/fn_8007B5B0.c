typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef enum Fn8007B5B0State {
    FN8007B5B0_STATE_INIT,
    FN8007B5B0_STATE_WAIT,
    FN8007B5B0_STATE_INPUT,
    FN8007B5B0_STATE_UNUSED3,
    FN8007B5B0_STATE_UNUSED4,
    FN8007B5B0_STATE_UNUSED5,
    FN8007B5B0_STATE_RESUME,
    FN8007B5B0_STATE_CLOSE
} Fn8007B5B0State;

typedef struct Fn8007B5B0Entry {
    s8 active;
    s8 field_01;
    s16 field_02;
    s16 value_04;
    u8 pad_06[2];
    void *resource_08;
    u8 pad_0C[4];
} Fn8007B5B0Entry;

typedef struct Fn8007B5B0Data {
    s8 count;
    s8 selected;
    s8 available;
    s8 direction;
    s8 field_04;
    s8 field_05;
    s8 state;
    s8 flags;
    Fn8007B5B0Entry entries[8];
} Fn8007B5B0Data;

typedef struct Fn8007B5B0Object {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8007B5B0Data *data_24;
} Fn8007B5B0Object;

typedef struct Fn8007B5B0Record {
    s32 state;
    u8 pad_04[0x1C];
} Fn8007B5B0Record;

typedef struct Fn8007B5B0Input {
    u8 pad_00[8];
    u32 flags_08;
    u32 direction_flags_0C;
    u8 pad_10[0x14];
} Fn8007B5B0Input;

extern Fn8007B5B0Record battle_command_records[];
extern Fn8007B5B0Input lbl_8030A6D4[];
extern Fn8007B5B0Object *command_ring_task;
extern Fn8007B5B0Object *lbl_80347314;
extern s32 battle_turn_slot;
extern s32 lbl_80346C10;
extern s32 active_pad_index;

extern void *arena_allocate_tracked(s32 size);
extern void battle_skill_menu_fill(Fn8007B5B0Data *data);
extern void battle_command_store_and_open_cursor(Fn8007B5B0Object *object, s32 index, s16 value, s32 kind);
extern void battle_menu_display_create_task(void *data);
extern void battle_menu_display_request_release(void *data);
extern void sound_effect_play(s32 first, s32 second, s32 third);

void battle_skill_category_menu_task(Fn8007B5B0Object *object)
{
    Fn8007B5B0Data *data;
    Fn8007B5B0Entry *entry;
    s32 index;
    s32 candidate;
    s32 current;
    s8 direction;
    u32 state;
    u32 flags;

    state = object->state_19;

    switch (state) {
    case 0:
        object->state_19 = 1;
        data = arena_allocate_tracked(0x88);
        object->data_24 = data;
        data->selected = 3;
        battle_skill_menu_fill(data);
        data->flags |= 1;
        data->direction = 0;
        data->field_04 = 0;
        data->field_05 = 1;
        break;
    case 1:
        if (lbl_80346C10 != 0) {
            break;
        }
        battle_menu_display_create_task(object->data_24);
        object->state_19 = 2;
        lbl_80346C10 = 1;
        break;
    case 2:
        data = object->data_24;
        data->state = 0;
        direction = data->direction;
        if (direction < 0) {
            break;
        }

        if (data->count > 1) {
            current = active_pad_index;
            flags = lbl_8030A6D4[current].direction_flags_0C;
            if ((flags & 0x8) != 0) {
                sound_effect_play(0, 1, 0);
                data->state = 1;
                break;
            }
            if ((flags & 0x4) != 0) {
                sound_effect_play(0, 1, 0);
                data->state = 2;
                break;
            }
        }

        current = active_pad_index;
        flags = lbl_8030A6D4[current].direction_flags_0C;
        if ((flags & 1) != 0) {
            index = data->selected;
            candidate = index;
            do {
                candidate--;
                if (candidate < 3) {
                    candidate = 8;
                }
            } while ((data->available & (1 << (candidate - 3))) == 0);
            if (index == candidate) {
                break;
            }
            data->selected = candidate;
            data->direction = 0;
            battle_skill_menu_fill(data);
            data->flags |= 1;
            sound_effect_play(0, 1, 0);
            break;
        }
        if ((flags & 2) != 0) {
            index = data->selected;
            candidate = index;
            do {
                candidate++;
                if (candidate > 8) {
                    candidate = 3;
                }
            } while ((data->available & (1 << (candidate - 3))) == 0);
            if (index == candidate) {
                break;
            }
            data->selected = candidate;
            data->direction = 0;
            battle_skill_menu_fill(data);
            data->flags |= 1;
            sound_effect_play(0, 1, 0);
            break;
        }

        flags = lbl_8030A6D4[current].flags_08;
        if ((flags & 0x100) != 0) {
            index = direction;
            entry = &data->entries[index];
            if (entry->active != 0) {
                battle_command_store_and_open_cursor(object, battle_turn_slot, entry->value_04, 1);
                battle_command_records[battle_turn_slot].state = 1;
                sound_effect_play(0, 1, 2);
            } else {
                sound_effect_play(0, 1, 3);
            }
            break;
        }
        if ((flags & 0x200) != 0) {
            command_ring_task->state_19 = 2;
            object->state_19 = 7;
            sound_effect_play(0, 1, 7);
            break;
        }
        if ((flags & 0x400) == 0) {
            break;
        }
        data->flags |= 2;
        object->state_19 = 6;
        sound_effect_play(0, 1, 6);
        break;
    case 3:
        break;
    case 6:
        current = active_pad_index;
        if (lbl_8030A6D4[current].flags_08 == 0) {
            break;
        }
        object->state_19 = 2;
        data = object->data_24;
        data->flags &= ~2;
        sound_effect_play(0, 1, 7);
        break;
    case 7:
        object->flags_18 |= 0x40;
        lbl_80347314 = 0;
        battle_menu_display_request_release(object->data_24);
        lbl_80346C10 = 0;
        break;
    }
}

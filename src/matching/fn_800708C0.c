typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct State {
    s32 state_00;
    s8 fallback_04;
    u8 pad_05[4];
    s8 field_09;
    u8 field_0a;
    s8 field_0b;
    u8 field_0c;
    u8 pad_0d[0x13];
} State;

typedef struct Entry {
    u8 pad_00[4];
    s8 fallback_04;
    u8 pad_05[5];
    u8 field_0a;
    s8 field_0b;
    u8 field_0c;
    u8 pad_0d[3];
} Entry;

typedef struct Record {
    u8 pad[0x1c];
    u32 flags;
} Record;

typedef struct ObjectState {
    u8 pad_00[4];
    u32 flags_04;
    u8 pad_08[8];
    void (*callback_10)(void);
    u8 pad_14[0x3c];
    u8 byte_50;
} ObjectState;

typedef struct Object {
    u8 pad[0x24];
    ObjectState *state;
} Object;

extern s8 battle_turn_order[];
extern State battle_command_records[];
extern Entry battle_slots[];
extern Object *battle_piece_tasks[];
extern Record *battle_members[];
extern u8 acting_battle_slot;
extern s32 current_battle_phase_step;
extern s32 current_battle_phase;
extern s32 lbl_80347348;
extern u8 battle_turn_index;
extern s16 battle_turn_wait_bits;
extern void *battle_log_message;

extern s32 battle_slot_is_able(s8 index);
extern void battle_pieces_idle_all_except(s32 excluded);
extern void battle_slots_route_all_except(s32 excluded);
extern void battle_party_command_dispatch(void);
extern void battle_slot_task_choose_action(void);

static inline u32 record_flags(const Record *record)
{
    return record->flags;
}

static inline Record *actor_record(s32 index)
{
    return battle_members[index];
}

void battle_phase_start_acting_slot(void) {
    s32 index;
    s32 mapped;
    s32 fallback;
    s32 i;
    u32 flags;
    Object *object;
    Record *record;

    index = (s8)acting_battle_slot;
    switch (current_battle_phase_step) {
    case 0:
        mapped = battle_turn_order[(s8)battle_turn_index];
        if (mapped == -1) {
            current_battle_phase = 6;
            current_battle_phase_step = 0;
            break;
        }

        acting_battle_slot = mapped;
        if (battle_slot_is_able(mapped) == 0) {
            current_battle_phase = 5;
            current_battle_phase_step = 0;
            break;
        }

        record = actor_record(mapped);
        flags = record_flags(record);
        if ((flags & 0x6500) != 0) {
            current_battle_phase = 5;
            current_battle_phase_step = 0;
            break;
        }

        if (battle_command_records[mapped].state_00 == 11) {
            current_battle_phase = 5;
            current_battle_phase_step = 0;
            break;
        }

        if ((flags & 0x02000000) != 0) {
            record->flags = flags & ~0x02000000;
            current_battle_phase = 5;
            current_battle_phase_step = 0;
            break;
        }

        fallback = battle_command_records[mapped].fallback_04;
        if (fallback == -1 || battle_slot_is_able(fallback) != 0) {
            fallback = mapped;
        }
        battle_slots[mapped].fallback_04 = fallback;
        if ((battle_turn_wait_bits & (1 << mapped)) != 0) {
            break;
        }

        if (mapped < 4) {
            battle_piece_tasks[mapped]->state->callback_10 = battle_party_command_dispatch;
        } else {
            battle_piece_tasks[mapped]->state->callback_10 = battle_slot_task_choose_action;
        }

        for (i = 0; i < 12; i++) {
            battle_command_records[i].field_0a = 0;
            battle_command_records[i].field_0b = -1;
            battle_command_records[i].field_0c = 0xff;
            battle_command_records[i].field_09 = -1;
            battle_slots[i].field_0a = 0;
            battle_slots[i].field_0b = -1;
            battle_slots[i].field_0c = 0xff;
            if (battle_piece_tasks[i] != 0) {
                battle_piece_tasks[i]->state->byte_50 = 0;
            }
        }

        current_battle_phase_step = 1;
        battle_piece_tasks[mapped]->state->flags_04 = 0;
        battle_pieces_idle_all_except(mapped);
        break;

    case 1:
        object = battle_piece_tasks[index];
        flags = object->state->flags_04 & 0x13;
        switch ((s32)flags) {
        case 1:
            current_battle_phase_step = 2;
            battle_slots_route_all_except(index);
            battle_piece_tasks[index]->state->flags_04 &= ~0x13;
            break;
        case 2:
        case 3:
            current_battle_phase = 5;
            current_battle_phase_step = 0;
            object->state->flags_04 &= ~0x13;
            break;
        }
        break;

    case 2:
        *(s16 *)battle_log_message = 0;
        lbl_80347348 = 0;
        current_battle_phase = 4;
        current_battle_phase_step = 0;
        break;
    }
}


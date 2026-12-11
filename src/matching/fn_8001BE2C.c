typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterStartQueuedActionState {
    s8 id;
    u8 pad_01[3];
    s8 player;
    u8 pad_05[1];
    s16 mode;
    u8 pad_08[2];
    s16 input;
    u8 pad_0C[6];
    s16 value_12;
    u8 pad_14[8];
    s16 value_1C;
    u8 pad_1E[2];
    s16 value_20;
    u8 pad_22[5];
    s8 sequence[0x12];
    u8 pad_39[0x17];
    u32 flags_50;
    u8 pad_54[0x90];
    s16 value_E4;
    u8 pad_E6[2];
    s16 value_E8;
    u8 pad_EA[2];
    u32 flags_EC;
    u8 pad_F0[0x44];
    u32 field_134;
    u8 pad_138[0xA4];
    void *handle_1DC;
} BattleCharacterStartQueuedActionState;

typedef struct BattleCharacterStartQueuedActionInner {
    u8 pad_00[0x4C];
    BattleCharacterStartQueuedActionState *state;
} BattleCharacterStartQueuedActionInner;

typedef struct BattleCharacterStartQueuedActionRoot {
    u8 pad_00[0x24];
    BattleCharacterStartQueuedActionInner *inner;
} BattleCharacterStartQueuedActionRoot;

extern BattleCharacterStartQueuedActionRoot *battle_character_tasks[14];
extern u8 battle_slots[];
extern s16 battle_actor_find_record_with_callback(BattleCharacterStartQueuedActionInner *inner, s16 input, int arg2, int arg3);
extern void battle_character_history_push(BattleCharacterStartQueuedActionState *state, s8 value);
extern void battle_character_restart_looping_motion(BattleCharacterStartQueuedActionRoot *root);

static inline BattleCharacterStartQueuedActionRoot *find_root(s8 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleCharacterStartQueuedActionRoot *candidate = battle_character_tasks[index];

        if (candidate != 0 && candidate->inner->state->id == id) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline BattleCharacterStartQueuedActionRoot *find_root_or_default(s8 id)
{
    BattleCharacterStartQueuedActionRoot *selected = find_root(id);

    return selected != 0 ? selected : find_root(0);
}

static inline void validate_selected_state(BattleCharacterStartQueuedActionState *state)
{
    if (state->value_20 >= 0x36 || state->value_20 < 0x34) {
        state->value_20 = 0x36;
        if (state->handle_1DC != 0) {
            battle_character_history_push(state, (s8)state->value_20);
            battle_slots[(s8)state->id * 0x10 + 9] = 1;
        }
        state->value_20 = 0x37;
        state->flags_50 |= 0x00100000u;
    }
}

void battle_character_start_queued_action(BattleCharacterStartQueuedActionRoot *root)
{
    BattleCharacterStartQueuedActionRoot *selected;
    s8 player;
    BattleCharacterStartQueuedActionInner *inner = root->inner;
    BattleCharacterStartQueuedActionState *state = inner->state;
    s8 index;
    s16 result = battle_actor_find_record_with_callback(inner, state->input, 0, 0);

    if (result >= 0) {
        switch (state->mode) {
        case 4: {
            s8 value;

            for (index = 0; index < 10; index++) {
                value = state->sequence[index + 1];
                if (value < 0) {
                    if (index != 0) {
                        value = state->sequence[index];
                    } else {
                        value = -1;
                    }
                    goto value_ready;
                }
            }
            value = state->sequence[index];

value_ready:
            if (value != 0x11) {
                if (state->handle_1DC != 0) {
                    battle_character_history_push(state, (s8)state->value_20);
                    battle_slots[(s8)state->id * 0x10 + 9] = 1;
                }
                state->value_20 = 0x32;
            } else {
                state->value_20 = 0x38;
            }

            player = root->inner->state->player;
            selected = find_root_or_default(player);
            validate_selected_state(selected->inner->state);
            break;
        }
        default:
            if (state->handle_1DC != 0) {
                battle_character_history_push(state, (s8)state->value_20);
                battle_slots[(s8)state->id * 0x10 + 9] = 1;
            }
            state->value_20 = 0x33;
            break;
        }

        state->value_1C = state->mode;
        state->mode = state->input;
        state->flags_50 |= 0x00200000u;
        state->value_12 = 0;
        state->value_E8 = state->value_E4;
        state->value_E4 = result;
        state->field_134 = 0;
        state->flags_EC &= 0x7FFFFFFFu;
        battle_character_restart_looping_motion(root);
    }
}

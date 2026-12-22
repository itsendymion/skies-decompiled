typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleReactionModePickState {
    char pad_00[0x06];
    s16 field_06;
    char pad_08[0x02];
    s16 field_0A;
    char pad_0C[0x14];
    s16 field_20;
    char pad_22[0xCA];
    u32 flags_EC;
    char pad_F0[0x74];
    f32 field_164;
} BattleReactionModePickState;

typedef struct BattleReactionModePickMiddle {
    char pad_00[0x4C];
    BattleReactionModePickState *state_4C;
} BattleReactionModePickMiddle;

typedef struct BattleReactionModePickObject {
    char pad_00[0x24];
    BattleReactionModePickMiddle *middle_24;
} BattleReactionModePickObject;

extern u32 battle_reaction_modes;
extern BattleReactionModePickObject *battle_character_find_by_id_or_first(u8 index);
extern s16 battle_actor_find_record_with_callback(BattleReactionModePickMiddle *middle, s16 mode, s16 sentinel,
                       s16 skip_side_effects);
extern s32 game_rand(void);
extern s16 battle_character_switch_event_by_id(u8 index, s16 mode, u8 action);
extern void battle_route_event_create_for_state(BattleReactionModePickObject *object, u8 action);
extern s32 battle_character_face_character(u8 index, u8 action);

s32 battle_reaction_mode_pick(u8 index, u8 action)
{
    s16 random_index;
    BattleReactionModePickObject *owner;
    s16 selected;
    u32 modes_word;
    s16 *mode;
    s16 *random_mode;
    s16 result;
    BattleReactionModePickState *state;
    f32 current;
    f32 threshold;
    s16 i;

    selected = -1;
    modes_word = battle_reaction_modes;
    owner = battle_character_find_by_id_or_first(index);
    mode = (s16 *)&modes_word;
    i = 0;
    state = owner->middle_24->state_4C;

    state->field_0A = state->field_06;
    while (i < 2) {
        result = battle_actor_find_record_with_callback(owner->middle_24, mode[0], -1, 1);
        if (result >= 0) {
            break;
        }
        mode++;
        i++;
    }
    if (result < 0) {
        selected = 3;
    }

    random_mode = (s16 *)&modes_word;
    while (selected < 0) {
        random_index = (s16)(game_rand() % 2);
        result = battle_actor_find_record_with_callback(owner->middle_24, random_mode[random_index], -1,
                             1);
        if (result >= 0) {
            selected = random_mode[random_index];
        }
    }

    battle_character_switch_event_by_id(index, selected, action);
    threshold = -1.0f;
    state->flags_EC |= 8;
    current = state->field_164;
    if (current > threshold) {
        battle_route_event_create_for_state(owner, action);
    }

    switch (random_index) {
    case 0:
        state->field_20 = 0x34;
        break;
    case 1:
        state->field_20 = 0x35;
        break;
    default:
        break;
    }
    return battle_character_face_character(index, action);
}

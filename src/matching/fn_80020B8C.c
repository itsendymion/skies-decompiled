typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleObjectPrepareUpdateState {
    s8 id_00;
    u8 pad_01[3];
    s8 key_04;
    u8 pad_05[1];
    s16 x_06;
    s16 y_08;
    u8 pad_0A[0x0A];
    s16 saved_x_14;
    s16 saved_y_16;
    u8 pad_18[0x42];
    s8 alternate_key_5A;
    u8 pad_5B[0x91];
    u32 flags_EC;
} BattleObjectPrepareUpdateState;

typedef struct BattleObjectPrepareUpdateInner {
    u8 pad_00[0x4C];
    BattleObjectPrepareUpdateState *state_4C;
} BattleObjectPrepareUpdateInner;

typedef struct BattleObjectPrepareUpdateOuter {
    u8 pad_00[0x24];
    BattleObjectPrepareUpdateInner *inner_24;
} BattleObjectPrepareUpdateOuter;

extern BattleObjectPrepareUpdateOuter *battle_character_tasks[14];
extern void battle_actor_run_action_step(BattleObjectPrepareUpdateOuter *object);

static inline BattleObjectPrepareUpdateOuter *find_object(s8 id)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        BattleObjectPrepareUpdateOuter *candidate = battle_character_tasks[index];

        if (candidate != 0 && candidate->inner_24->state_4C->id_00 == id) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

static inline BattleObjectPrepareUpdateOuter *find_object_or_default(s8 id)
{
    BattleObjectPrepareUpdateOuter *selected = find_object(id);

    return selected != 0 ? selected : find_object(0);
}

static inline void normalize_coordinates(BattleObjectPrepareUpdateOuter *object)
{
    BattleObjectPrepareUpdateState *state = object->inner_24->state_4C;
    u32 flags = state->flags_EC;

    if (flags & 0x00008000u) {
        state->flags_EC = flags & ~0x00008000u;
        state->x_06 = state->saved_x_14;
        state->y_08 = state->saved_y_16;
    }
}

void battle_object_prepare_update(BattleObjectPrepareUpdateOuter *object, s16 x, s16 y, int select_sibling)
{
    BattleObjectPrepareUpdateState *state = object->inner_24->state_4C;

    if (select_sibling != 0) {
        s8 key = state->key_04;
        BattleObjectPrepareUpdateOuter *selected;

        if (state->flags_EC & 0x00000080u) {
            key = state->alternate_key_5A;
        }
        selected = find_object_or_default(key);
        selected->inner_24->state_4C->flags_EC |= 0x00002000u;
    }

    if (state->flags_EC & 0x00008000u) {
        normalize_coordinates(object);
        battle_actor_run_action_step(object);
    } else {
        s16 saved_x = state->x_06;
        s16 saved_y = state->y_08;

        state->x_06 = x;
        state->y_08 = y;
        normalize_coordinates(object);
        battle_actor_run_action_step(object);
        state->x_06 = saved_x;
        state->y_08 = saved_y;
    }
}

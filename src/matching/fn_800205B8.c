typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleActorIdIsCurrentState BattleActorIdIsCurrentState;
typedef struct Fn800205B8Inner Fn800205B8Inner;
typedef struct Fn800205B8Object Fn800205B8Object;

struct BattleActorIdIsCurrentState {
    s8 index_00;
};

/* Retail stores the behavior-bearing links at these explicit offsets. */
#define OBJECT_INNER(object) \
    (*(Fn800205B8Inner **)((u8 *)(object) + 0x24))
#define INNER_STATE(inner) \
    (*(BattleActorIdIsCurrentState **)((u8 *)(inner) + 0x4C))
#define STATE_FLAGS_F0(state) \
    (*(u32 *)((u8 *)(state) + 0xF0))

extern Fn800205B8Object *battle_character_tasks[];
extern s32 current_battle_phase;

extern void battle_selection_pair_resolved(s16 *out0, s16 *out1);

static inline Fn800205B8Object *find_object(s8 value) {
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn800205B8Object *object = battle_character_tasks[index];

        if (object != 0 && INNER_STATE(OBJECT_INNER(object))->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

int battle_actor_id_is_current(s16 value) {
    if (current_battle_phase == 7) {
        Fn800205B8Object *object = find_object((s8)value);

        object = object != 0 ? object : find_object(0);

        if ((STATE_FLAGS_F0(INNER_STATE(OBJECT_INNER(object))) & 0x00008000) == 0) {
            return 1;
        }
    }

    {
        s16 first;
        s16 second;

        battle_selection_pair_resolved(&first, &second);
        if (first == value) {
            return 1;
        }
        return 0;
    }
}

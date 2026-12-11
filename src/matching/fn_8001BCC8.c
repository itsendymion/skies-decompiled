typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterIsActingState BattleCharacterIsActingState;
typedef struct Fn8001BCC8Inner Fn8001BCC8Inner;
typedef struct Fn8001BCC8Object Fn8001BCC8Object;

struct BattleCharacterIsActingState {
    s8 index_00;
};

#define OBJECT_INNER(object) \
    (*(Fn8001BCC8Inner **)((u8 *)(object) + 0x24))
#define INNER_STATE(inner) \
    (*(BattleCharacterIsActingState **)((u8 *)(inner) + 0x4C))
#define STATE_FLAGS_F0(state) \
    (*(u32 *)((u8 *)(state) + 0xF0))

extern Fn8001BCC8Object *battle_character_tasks[];
extern s32 current_battle_phase;
extern void battle_selection_pair_resolved(s16 *out0, s16 *out1);

static inline Fn8001BCC8Object *find_object(s8 value) {
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001BCC8Object *object = battle_character_tasks[index];

        if (object != 0 && INNER_STATE(OBJECT_INNER(object))->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

int battle_character_is_acting(s16 value) {
    int result = 0;
    int valid;
    s16 second;
    s16 first;

    if (current_battle_phase == 7) {
        Fn8001BCC8Object *object = find_object((s8)value);

        object = object != 0 ? object : find_object(0);

        if ((STATE_FLAGS_F0(INNER_STATE(OBJECT_INNER(object))) & 0x00008000) == 0) {
            valid = 1;
        } else {
            goto query;
        }
    } else {
query:
        battle_selection_pair_resolved(&first, &second);
        if (first == value) {
            valid = 1;
        } else {
            valid = 0;
        }
    }

    if (valid != 0) {
        result = 1;
    }

    return result;
}

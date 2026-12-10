typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8001DB44State {
    s8 selector;
    char pad_01[3];
    s8 query;
    char pad_05[1];
    s16 mode;
    char pad_08[0xE8];
    u32 flags_f0;
} Fn8001DB44State;

typedef struct Fn8001DB44Inner {
    char pad_00[0x4C];
    Fn8001DB44State *state;
} Fn8001DB44Inner;

typedef struct Fn8001DB44Object {
    char pad_00[0x24];
    Fn8001DB44Inner *inner;
} Fn8001DB44Object;

extern Fn8001DB44Object *battle_character_tasks[14];

static inline Fn8001DB44Object *find_object(s8 selector)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001DB44Object *candidate = battle_character_tasks[index];

        if (candidate != 0 && candidate->inner->state->selector == selector) {
            return battle_character_tasks[index];
        }
    }
    return 0;
}

int battle_character_partner_property(Fn8001DB44Object *object, s8 mode)
{
    Fn8001DB44Object *selected;
    Fn8001DB44State *state;
    s8 query = object->inner->state->query;

    selected = find_object(query);
    selected = selected != 0 ? selected : find_object(0);
    state = selected->inner->state;

    switch (mode) {
    case 0:
        if (state->mode == 11 || state->mode == 32) {
            return 1;
        }
        break;
    case 1:
        if ((state->flags_f0 & 0x400000) != 0) {
            return 1;
        }
        break;
    }
    return 0;
}

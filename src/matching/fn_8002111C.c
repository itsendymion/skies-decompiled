typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8002111CState {
    s8 kind_00;
    char pad_01[0xEB];
    u32 flags_EC;
} Fn8002111CState;

typedef struct Fn8002111CMiddle {
    char pad_00[0x4C];
    Fn8002111CState *state_4C;
} Fn8002111CMiddle;

typedef struct Fn8002111CObject {
    char pad_00[0x24];
    Fn8002111CMiddle *middle_24;
} Fn8002111CObject;

extern Fn8002111CObject *battle_character_tasks[];
extern int battle_object_switch_to_event(Fn8002111CObject *object, s16 mode, s16 value);

static inline Fn8002111CObject *find_object(s8 key)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8002111CObject *entry = battle_character_tasks[index];

        if (entry != 0 && entry->middle_24->state_4C->kind_00 == key) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

int battle_character_apply_mode_by_id(s8 key, s16 value, s16 mode)
{
    Fn8002111CObject *object;

    object = find_object(key);
    object = object != 0 ? object : find_object(0);
    object->middle_24->state_4C->flags_EC &= ~1u;

    switch (mode) {
    case 0x18:
    case 8:
    case 0x1D:
        object = find_object(key);
        object = object != 0 ? object : find_object(0);
        if (battle_object_switch_to_event(object, 0x20, value) == 0) {
            object = find_object(key);
            object = object != 0 ? object : find_object(0);
            return battle_object_switch_to_event(object, 0x0B, value);
        }

        return 1;
    default:
        break;
    }

    object = find_object(key);
    object = object != 0 ? object : find_object(0);
    return battle_object_switch_to_event(object, 0x0B, value);
}

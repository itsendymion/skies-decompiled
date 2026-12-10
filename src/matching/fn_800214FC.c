typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn800214FCState {
    s8 index_00;
} Fn800214FCState;

typedef struct Fn800214FCMiddle {
    char pad_00[0x4C];
    Fn800214FCState *state_4C;
} Fn800214FCMiddle;

typedef struct Fn800214FCObject {
    char pad_00[0x24];
    Fn800214FCMiddle *middle_24;
} Fn800214FCObject;

extern Fn800214FCObject *battle_character_tasks[14];
extern int battle_object_switch_to_event(Fn800214FCObject *object, s16 event, s32 value);

static inline Fn800214FCObject *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn800214FCObject *object = battle_character_tasks[index];

        if (object != 0 && object->middle_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

static inline Fn800214FCObject *find_object_or_default(s8 value)
{
    Fn800214FCObject *object = find_object(value);

    return object != 0 ? object : find_object(0);
}

int battle_character_switch_event_by_id(s8 value, s16 event, s32 argument)
{
    return battle_object_switch_to_event(find_object_or_default(value), event, argument);
}

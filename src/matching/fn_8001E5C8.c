typedef signed char s8;
typedef unsigned int u32;

typedef struct Fn8001E5C8State {
    s8 index_00;
} Fn8001E5C8State;

typedef struct Fn8001E5C8Inner {
    char pad_00[0x28];
    u32 vector_28[3];
    char pad_34[0x18];
    Fn8001E5C8State *state_4C;
} Fn8001E5C8Inner;

typedef struct Fn8001E5C8Object {
    char pad_00[0x24];
    Fn8001E5C8Inner *inner_24;
} Fn8001E5C8Object;

extern Fn8001E5C8Object *battle_character_tasks[];
extern void battle_vector_copy_words(u32 *source, u32 *destination);

static inline Fn8001E5C8Object *find_object(s8 value)
{
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn8001E5C8Object *object = battle_character_tasks[index];

        if (object != 0 && object->inner_24->state_4C->index_00 == value) {
            return battle_character_tasks[index];
        }
    }

    return 0;
}

void battle_character_copy_rotation(u32 *output, s8 index)
{
    Fn8001E5C8Object *object = find_object(index);

    object = object != 0 ? object : find_object(0);
    if (object == 0) {
        output[0] = 0;
        output[1] = 0;
        output[2] = 0;
    }

    battle_vector_copy_words(object->inner_24->vector_28, output);
}

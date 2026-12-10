typedef signed char s8;
typedef unsigned int u32;

typedef struct Fn80017778State {
    char pad_00[0xF0];
    u32 flags_F0;
} Fn80017778State;

typedef struct Fn80017778Inner {
    char pad_00[0x4C];
    Fn80017778State *state_4C;
} Fn80017778Inner;

typedef struct Fn80017778Object {
    char pad_00[0x24];
    Fn80017778Inner *inner_24;
} Fn80017778Object;

extern Fn80017778Object *battle_character_tasks[];

void battle_characters_clear_control_flag(void) {
    s8 index;

    for (index = 0; index < 14; index++) {
        Fn80017778Object *object = battle_character_tasks[index];

        if (object != 0) {
            object->inner_24->state_4C->flags_F0 &= ~0x00400000;
        }
    }
}

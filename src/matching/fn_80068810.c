typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80068810Inner {
    char pad0[0x3C];
    int word;
    char pad40[4];
    s16 value;
} Fn80068810Inner;

typedef struct Fn80068810Outer {
    char pad0[0x24];
    Fn80068810Inner *inner;
} Fn80068810Outer;

typedef struct Fn80068810Record {
    char pad0[0x1C];
    u32 flags;
} Fn80068810Record;

typedef struct Fn80068810Entry {
    char pad0[0x06];
    s16 kind;
    char pad08[0x18];
} Fn80068810Entry;

typedef struct Fn80068810Kind {
    char pad0[0x1C];
    s16 level;
    char pad1E[0x12];
} Fn80068810Kind;

extern Fn80068810Outer *battle_piece_tasks[];
extern Fn80068810Record *battle_members[];
extern Fn80068810Entry battle_command_records[];
extern const Fn80068810Kind magic_records[];

void battle_action_effect_with_weapon_level(short entry, short index, int mode, s8 value) {
    s16 level;
    int slot;
    const Fn80068810Kind *kind;

    switch (mode) {
    case 1:
        kind = magic_records + battle_command_records[entry].kind;
        level = kind->level;
        break;
    }
    slot = index;
    {
        battle_piece_tasks[slot]->inner->word = -1;

        if (battle_members[slot]->flags & 0x6100) {
            battle_piece_tasks[slot]->inner->value = -1;
        } else {
            battle_piece_tasks[slot]->inner->value = value;
        }

        if (battle_piece_tasks[slot]->inner->value == value) {
            battle_piece_tasks[slot]->inner->word = level;
        }
    }
}

typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn80069CD8Inner {
    char pad0[0x3C];
    int word;
    char pad40[4];
    s16 value;
} Fn80069CD8Inner;

typedef struct Fn80069CD8Outer {
    char pad0[0x24];
    Fn80069CD8Inner *inner;
} Fn80069CD8Outer;

typedef struct Fn80069CD8Record {
    char pad0[0x1C];
    u32 flags;
} Fn80069CD8Record;

extern Fn80069CD8Outer *battle_piece_tasks[];
extern Fn80069CD8Record *battle_members[];

void battle_action_effect_unless_6100(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner->word = -1;

    if (battle_members[slot]->flags & 0x6100) {
        battle_piece_tasks[slot]->inner->value = -1;
        return;
    }

    battle_piece_tasks[slot]->inner->value = value;
}

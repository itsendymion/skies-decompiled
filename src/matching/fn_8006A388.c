typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8006A388Inner {
    char pad_00[0x3C];
    int word_3C;
    char pad_40[4];
    s16 value_44;
} Fn8006A388Inner;

typedef struct Fn8006A388Outer {
    char pad_00[0x24];
    Fn8006A388Inner *inner_24;
} Fn8006A388Outer;

typedef struct Fn8006A388Record {
    char pad_00[0x1C];
    u32 flags_1C;
} Fn8006A388Record;

extern Fn8006A388Outer *battle_piece_tasks[];
extern Fn8006A388Record *battle_members[];

void battle_action_effect_unless_2100(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner_24->word_3C = -1;
    if (battle_members[slot]->flags_1C & 0x2100) {
        battle_piece_tasks[slot]->inner_24->value_44 = -1;
        return;
    }
    battle_piece_tasks[slot]->inner_24->value_44 = value;
}

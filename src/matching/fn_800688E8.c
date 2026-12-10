typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn800688E8Inner {
    char pad_0[0x3c];
    int word;
    char pad_40[4];
    s16 value;
} Fn800688E8Inner;

typedef struct Fn800688E8Outer {
    char pad_0[0x24];
    Fn800688E8Inner* inner;
} Fn800688E8Outer;

typedef struct Fn800688E8Record {
    char pad_0[0x1c];
    u32 flags;
} Fn800688E8Record;

extern Fn800688E8Outer* battle_piece_tasks[];
extern Fn800688E8Record* battle_members[];

/*
 * Battle action handler for mode 0x2A (battle_action_handlers entry 42): clear
 * the damage marker and store `value` as the effect, or -1 when the
 * target record's flags contain 0x6100.
 */
void battle_action_handler_mode_2a(int arg0, short index, int arg2, s8 value) {
    int slot = index;

    battle_piece_tasks[slot]->inner->word = -1;

    if (battle_members[slot]->flags & 0x6100) {
        battle_piece_tasks[slot]->inner->value = -1;
        return;
    }

    battle_piece_tasks[slot]->inner->value = value;
}

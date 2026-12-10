typedef signed char s8;
typedef signed short s16;
typedef unsigned char u8;

extern u8 battle_setup[];
extern u8 party_derived_stats[];
extern u8 game_progress[];
extern int battle_initiative;
extern u8 *party_spirit;

extern int game_rand(void);

/* Rolls the battle start mode battle_initiative (0, 1 or 2) from preset or
   stat-derived chances. A preset in battle_setup forces 1. */
void battle_roll_start_mode(void) {
    int value;
    int roll;

    if (*(s16 *)battle_setup != -1) {
        battle_initiative = 1;
        return;
    }

    value = *(s8 *)(party_derived_stats + 0x2D5);
    roll = game_rand() % 101;
    /* -1 means derive the chance: stat * 4 + 30 - base, clamped 0..30. */
    if (value == -1) {
        value = ((*(s8 *)(game_progress + (*(s8 *)(game_progress + 0x328) * 0x5C) + 0xB) << 2) + 0x1E) - *party_spirit;
        if (value < 0) {
            value = 0;
        }
        if (value > 0x1E) {
            value = 0x1E;
        }
    }

    if (value > roll) {
        battle_initiative = 2;
        return;
    }

    value = *(s8 *)(party_derived_stats + 0x2D6);
    roll = game_rand() % 101;
    if (value == -1) {
        /* Derived chance: base - stat * 4, clamped 0..70. */
        value = *party_spirit - (*(s8 *)(game_progress + (*(s8 *)(game_progress + 0x328) * 0x5C) + 0xB) << 2);
        if (value < 0) {
            value = 0;
        }
        if (value > 0x46) {
            value = 0x46;
        }
    }

    if (value > roll) {
        battle_initiative = 0;
        return;
    }

    battle_initiative = 1;
}

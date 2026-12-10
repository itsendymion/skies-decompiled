typedef unsigned char u8;
typedef signed int s32;

extern u8 game_progress[];
extern u8 battle_command_records[];
extern int ai_target_candidates[];
extern char battle_ai_no_target_message[];

int battle_slot_is_able(signed char index);
int game_rand(void);
void debug_print_compiled_out(char *format, ...);

static inline int PickAnySlot(void)
{
    int index;
    int count = 0;

    for (index = 0; index <= 3; index++) {
        ai_target_candidates[index] = -1;
    }

    for (index = 0; index <= 3; index++) {
        if (battle_slot_is_able((signed char)index) != 0) {
            ai_target_candidates[count] = index;
            count++;
        }
    }

    return ai_target_candidates[game_rand() % count];
}

/* AI script target selector 23 (ai_target_pickers): returns the party slot holding
   character 1 (Aika) when it is able to act. If she cannot act it sets the
   actor's command to 0x226 and returns a random able party slot. */
int battle_ai_target_selector23(int slot)
{
    int index;

    for (index = 0; index < 4; index++) {
        if ((s32)game_progress[0x328 + index] == 1) {
            if (battle_slot_is_able((signed char)index) != 0) {
                return index;
            }
            *(s32 *)(battle_command_records + slot * 0x20) = 0x226;
            /* count may be 0 here (no able party slot): the modulo divides by
               zero. */
            return PickAnySlot();
        }
    }
    /* "Where is AIKA ?" (stubbed print); falls through returning 4. */
    debug_print_compiled_out(battle_ai_no_target_message);
    return index;
}

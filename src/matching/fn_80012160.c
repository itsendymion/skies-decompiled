typedef signed int s32;
typedef unsigned int u32;

extern s32 current_battle_phase;
extern u32 battle_debug_root;

/* Maps the battle mode current_battle_phase to a result code (callers compare
   against 5, i.e. mode 7); -1 while battle_debug_root is set or for modes 0/2
   and unknown values. The switch owns jumptable_802DAFE0. */
s32 battle_mode_result_code(void) {
    if (battle_debug_root != 0) {
        return -1;
    }

    switch (current_battle_phase) {
    case 1:
        return 1;
    case 4:
        return 2;
    case 7:
        return 5;
    case 8:
        return 4;
    case 5:
        return 7;
    case 3:
        return 8;
    case 6:
        return 9;
    case 0:
    case 2:
    default:
        return -1;
    }
}

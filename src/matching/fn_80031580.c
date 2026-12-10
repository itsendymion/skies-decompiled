typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern s16 battle_slot_activity_mode(s32 arg0);
extern void battle_status_window_set_activity(s32 arg0, s8 arg1, s32 arg2, s32 arg3);

/* Forwards to battle_status_window_set_activity (set actor activity mode), except that mode 2 is
   skipped while battle_slot_activity_mode reports a nonzero state (including -1 for a
   missing actor). */
void battle_slot_set_activity_mode_guarded(s32 arg0, s8 arg1, s32 arg2, s32 arg3) {
    s16 value = battle_slot_activity_mode(arg0);

    switch (arg1) {
    case 2:
        if (value != 0) {
            return;
        }
        break;
    }

    battle_status_window_set_activity(arg0, arg1, arg2, arg3);
}

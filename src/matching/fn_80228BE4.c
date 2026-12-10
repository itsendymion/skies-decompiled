typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;

/* main_mode_states: one s32 state per main mode (main_mode_enter clears [index]);
   +0x0C is the mode-3 title front-end state, +0x18 the mode-6 state. */
typedef struct ModeStateArray {
    u8 pad_00[0x0C];
    s32 title_state_0c;
} ModeStateArray;

extern u8 field_persistent_state[];
extern u32 event_flag_bits[];
extern ModeStateArray main_mode_states;
extern s32 field_stage_requested;

extern void flags_clear_all(void);
extern s32 growth_tables_load(void);
extern void* words_clear_block(void *dst, s32 size);
extern void script_set_variable15(s32 value);
extern void storage_screen_clear_record(void);

/* Mode-3 state 14: clear the script flag tables and progress data, set the
 * new-game flags, reset the storage-menu block and enter state 15 (the
 * memory-card screen, title_front_state15_storage_screen -> storage_screen_run_frame). */
void title_front_state14_clear_for_new_game(void) {
    u32 *event_flags;

    flags_clear_all();
    growth_tables_load();
    words_clear_block(field_persistent_state, 0xCC0);
    script_set_variable15(0);

    event_flags = event_flag_bits;
    field_stage_requested = 1;
    event_flags[0x22] |= 0x20; /* byte offset +0x88 of the flag table */

    storage_screen_clear_record();
    main_mode_states.title_state_0c = 0xF;
}

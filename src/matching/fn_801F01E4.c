typedef signed int s32;
typedef unsigned char u8;

extern char growth_file_name[];
extern u8 game_progress[];
extern u8 growth_file[];
extern void *growth_tables;

extern void *file_load_whole(char *name);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void arena_free_list0_clone(void *allocation);
extern void party_member_reset_from_growth(s32 index);
extern void party_store_reset(void *state);
extern void ship_stats_entry_state_reset(void);
extern void party_refresh_summary(void);
extern s32 ship_stats_selectors_apply_shared(void);

s32 growth_tables_load(void) {
    void *allocation;
    s32 i;

    allocation = file_load_whole(growth_file_name);
    words_copy_block(growth_file, allocation, 0xB74);
    growth_tables = growth_file;
    arena_free_list0_clone(allocation);

    for (i = 0; i < 6; i++) {
        party_member_reset_from_growth(i);
    }

    party_store_reset(game_progress + 0x328);
    party_store_reset(game_progress + 0xC48);
    ship_stats_entry_state_reset();
    party_refresh_summary();
    return ship_stats_selectors_apply_shared();
}

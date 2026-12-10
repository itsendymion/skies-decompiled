typedef signed short s16;
typedef signed int s32;

extern char battle_stv_bank_format[];
extern char battle_stv_path_format[];

extern s32 battle_music_pick_category(void);
extern s32 game_rand(void);
extern void fn_8025CB24(char *dst, char *format, ...);
extern void sound_bank_load_and_wait(char *path);

/*
 * Load a randomly chosen STV sample bank synchronously: bank
 * battle_music_pick_category() + rand % 2, formatted as "STV%02d.SAMP" and then as
 * "/SOUND/%s", processed by sound_bank_load_and_wait.
 */
void battle_stv_load_random_bank_sync(void) {
    char path[32];
    char name[16];
    s32 base = battle_music_pick_category();

    fn_8025CB24(name, battle_stv_bank_format, (s16)(base + (game_rand() % 2)));
    fn_8025CB24(path, battle_stv_path_format, name);
    sound_bank_load_and_wait(path);
}

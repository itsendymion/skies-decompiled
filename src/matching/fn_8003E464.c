typedef signed short s16;
typedef signed int s32;

extern char battle_stv_family_format[];

extern s32 battle_stv_family_base(void);
extern s32 game_rand(void);
extern void fn_8025CB24(char *dst, char *format, ...);

void battle_stv_random_family_name(char *name) {
    s32 base = battle_stv_family_base();

    fn_8025CB24(name, battle_stv_family_format, (s16)(base + (game_rand() % 2)));
}

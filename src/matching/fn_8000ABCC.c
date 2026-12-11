typedef signed short s16;

typedef struct BattleSharedStateInitForIndexState {
    s16 count_0;
    char small_name_2[0x20];
    char state_name_22[0x20];
    char icon_name_42[0x20];
    char pad_62[0x3A2];
    void *owned_404[32];
} BattleSharedStateInitForIndexState;

extern BattleSharedStateInitForIndexState battle_stage_files;
extern int fn_8025CB24(char *destination, const char *format, ...);
extern void battle_setup_hook_empty(void);

static const char padding_0[12] = { 0 };
static const char small_name_format[] = "s%03d.sml";
static const char state_name_format[] = "s%03d.sst";
static const char icon_name[] = "stsicon.mld";

void battle_shared_state_init_for_index(s16 index) {
    int i;

    battle_stage_files.count_0 = 3;
    fn_8025CB24(battle_stage_files.small_name_2, small_name_format, index);
    fn_8025CB24(battle_stage_files.state_name_22, state_name_format, index);
    fn_8025CB24(battle_stage_files.icon_name_42, icon_name);
    battle_setup_hook_empty();

    for (i = 0; i < 32; i++) {
        battle_stage_files.owned_404[i] = 0;
    }
}

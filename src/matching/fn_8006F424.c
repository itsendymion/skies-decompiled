typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct BattlePhaseLossRecord {
    u8 pad_00[0x04];
    s8 kind_04;
} BattlePhaseLossRecord;

extern BattlePhaseLossRecord *party_spirit;
extern s16 battle_exit_route;
extern s32 battle_mode_state;
extern s32 battle_win_music;
extern s32 game_over_prompt_state;

extern void sound_handle_stop_longest_fade(s32 mode);

void battle_phase_loss(void)
{
    sound_handle_stop_longest_fade(1);
    battle_win_music = 0xFFFF;
    battle_mode_state = 6;
    switch (party_spirit->kind_04) {
    case 2:
        battle_exit_route = 3;
        break;
    case 1:
        battle_exit_route = 1;
        battle_mode_state = 9;
        game_over_prompt_state = 0;
        break;
    case 0:
    default:
        battle_exit_route = 2;
        break;
    }
}

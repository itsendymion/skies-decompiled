typedef signed char s8;
typedef signed int s32;

extern int battle_sound_id_for_member_action(int value, int mode);
extern void sound_effect_play(int first, int second, int value);

void battle_member_action_sound_publish(const s8 *value) {
    s32 result;

    result = battle_sound_id_for_member_action(*value, 2);
    sound_effect_play(0, 7, (s8)result);
}

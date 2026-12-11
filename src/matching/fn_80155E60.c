typedef union {
    int words[5];
    char bytes[20];
} ShipSoundBankSelectSoundPath;

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    void *field_C;
    char field_10[0x80];
} ShipSoundBankSelectState;

extern ShipSoundBankSelectState *ship_multi_se_state;
extern ShipSoundBankSelectSoundPath ship_sound_bank_path;

extern void sound_track_start_loading(ShipSoundBankSelectSoundPath *);
extern void fn_8025F120(char *, ShipSoundBankSelectSoundPath *);

/*
 * Selects the ship-battle sound bank "/SOUND/F<group>000<nn>.mlt" and starts
 * loading it when (group, number) differs from the cached pair.
 */
void ship_sound_bank_select(int arg0, int arg1) {
    ShipSoundBankSelectSoundPath path = ship_sound_bank_path;
    ShipSoundBankSelectState *state = ship_multi_se_state;

    if (state->field_0 != arg0 || state->field_4 != arg1) {
        state->field_0 = arg0;
        state->field_4 = arg1;

        /* Template "/SOUND/F3000012.mlt": byte 8 = group digit, 13..14 = number % 100. */
        path.bytes[8] = arg0 + '0';
        path.bytes[13] = ((arg1 % 100) / 10) + '0';
        path.bytes[14] = (arg1 % 10) + '0';

        sound_track_start_loading(&path);
        fn_8025F120(state->field_10, &path);
        /* Load pending; ship_multi_se_start waits for it before playing. */
        state->field_8 = 1;
    }
}

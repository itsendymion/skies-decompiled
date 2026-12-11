typedef signed char s8;

typedef struct {
    int field_0;
    int field_4;
    int field_8;
    void *field_C;
    char field_10[0x80];
} ShipMultiSeStartState;

extern ShipMultiSeStartState *ship_multi_se_state;
extern char ship_multi_se_prepare_miss[];

extern void ship_diagnostic_record(char *, int, int);
extern int sound_track_none_loading(void *);
extern void *sound_effect_play_kind15(s8, s8);

/* Starts multi-SE `arg1` from bank `arg0` once the bank has finished
 * loading. Returns the handle, or 0 on a bank mismatch or while loading. */
void *ship_multi_se_start(int arg0, int arg1) {
    ShipMultiSeStartState *state = ship_multi_se_state;

    if (state->field_0 != arg0) {
        /* "MLT SE preparation miss Bank=%d No=%d" */
        ship_diagnostic_record(ship_multi_se_prepare_miss, arg0, arg1);
        return 0;
    }

    if (state->field_8 != 0) {
        if (sound_track_none_loading(&state->field_10) != 0) {
            state->field_8 = 0;
        } else {
            return 0;
        }
    }

    state->field_C = sound_effect_play_kind15((s8)arg0, (s8)arg1);
    return state->field_C;
}

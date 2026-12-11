typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct BattleGaugeAnimateValueStats {
    char pad0[0x6];
    s16 field_06;
    s16 field_08;
    s16 field_0a;
} BattleGaugeAnimateValueStats;

typedef struct BattleGaugeAnimateValueState {
    s32 state;
    f32 field_04;
    f32 field_08;
    f32 field_0c;
    f32 field_10;
} BattleGaugeAnimateValueState;

extern BattleGaugeAnimateValueStats *party_spirit;
extern f32 battle_gauge_shown_value;
extern f32 battle_gauge_value_step;
extern f32 battle_gauge_target_value;
extern f32 battle_gauge_value_difference;
extern s32 battle_gauge_stepping;
extern s32 battle_gauge_wait_frames;
extern s32 battle_gauge_animating;
extern f32 lbl_80348340;
extern f32 lbl_803484A4;

/*
 * Animates the HUD gauge's displayed value toward the current value
 * (stats +0x8) and returns it. State 0 initialises, 1 tracks/animates over
 * about 39 calls per change, 2 settles immediately (set by battle_gauge_request_snap).
 */
f32 battle_gauge_animate_value(BattleGaugeAnimateValueState *arg0) {
    BattleGaugeAnimateValueStats *stats;
    f32 current;
    f32 step;
    f32 target;
    s32 target_int;
    f32 target_float;
    f32 difference;

    stats = party_spirit;
    arg0->field_04 = stats->field_06;
    stats = party_spirit;
    arg0->field_08 = stats->field_08;
    stats = party_spirit;
    arg0->field_0c = stats->field_0a;

    switch (arg0->state) {
    /* Initialise: display = settled = current value. */
    case 0:
        battle_gauge_animating = 0;
        battle_gauge_wait_frames = 0;
        battle_gauge_stepping = 0;
        battle_gauge_shown_value = arg0->field_08;
        battle_gauge_target_value = arg0->field_08;
        arg0->state = 1;
        break;
    /* Track: detect a change, then step the display toward the current value. */
    case 1:
        target_int = (target = battle_gauge_target_value);
        target_float = target_int;
        /* Changed: step = (settled - current) / 39.0 (lbl_803484A4). */
        if (arg0->field_08 != target_float) {
            difference = target - arg0->field_08;
            battle_gauge_animating = 1;
            battle_gauge_value_difference = difference;
            battle_gauge_value_step = difference / lbl_803484A4;
        }
        if (battle_gauge_animating == 1) {
            battle_gauge_wait_frames++;
        }
        /* Animation starts on the second call after a change. */
        if (battle_gauge_wait_frames > 1) {
            battle_gauge_stepping = 1;
        }
        if (battle_gauge_stepping == 1) {
            current = battle_gauge_shown_value - (step = battle_gauge_value_step);
            battle_gauge_shown_value = current;
            /* lbl_80348340 is 0.0: a positive step counts the display down. */
            if (step > lbl_80348340) {
                if (current <= arg0->field_08) {
                    battle_gauge_value_step = lbl_80348340;
                    battle_gauge_target_value = arg0->field_08;
                    battle_gauge_shown_value = arg0->field_08;
                    battle_gauge_stepping = 0;
                    battle_gauge_wait_frames = 0;
                }
            } else {
                if (current >= arg0->field_08) {
                    battle_gauge_value_step = lbl_80348340;
                    battle_gauge_target_value = arg0->field_08;
                    battle_gauge_shown_value = arg0->field_08;
                    battle_gauge_stepping = 0;
                    battle_gauge_wait_frames = 0;
                }
            }
        } else {
            battle_gauge_animating = 0;
        }
        break;
    /* Snap requested by battle_gauge_request_snap: settle immediately. */
    case 2:
        battle_gauge_value_step = lbl_80348340;
        battle_gauge_target_value = arg0->field_08;
        battle_gauge_shown_value = arg0->field_08;
        battle_gauge_stepping = 0;
        battle_gauge_wait_frames = 0;
        arg0->state = 1;
        break;
    }

    arg0->field_10 = battle_gauge_shown_value;
    return battle_gauge_shown_value;
}

typedef signed short s16;
typedef signed int s32;

typedef struct BattleStatusWindowSetPendingStepObj {
    s32 flags;
    char pad4[0xE];
    s16 state;
    s32 value14;
    char pad18[0x1D6];
    s16 mode1EE;
} BattleStatusWindowSetPendingStepObj;

extern BattleStatusWindowSetPendingStepObj *battle_status_windows[];

/*
 * Stores the sign of `value` as a mode in +0x1EE (0 zero, 1 negative,
 * 2 positive) and its magnitude in +0x14; states 3/4/6/8/10 also set
 * flag 0x800000.
 */
void battle_status_window_set_pending_step(s16 index, s32 value) {
    s32 offset = index * 4;
    BattleStatusWindowSetPendingStepObj **table = battle_status_windows;
    BattleStatusWindowSetPendingStepObj *obj = *(BattleStatusWindowSetPendingStepObj **)((char *)table + offset);
    float abs_value;

    if (obj == 0) {
        return;
    }
    /* 0x40000000: slot disabled. */
    if (obj->flags & 0x40000000) {
        return;
    }

    if (value == 0) {
        obj->mode1EE = 0;
    } else {
        if (value < 0) {
            obj->mode1EE = 1;
        } else if (value > 0) {
            obj->mode1EE = 2;
        }
    }

    abs_value = __fabs((float)value);
    obj = *(BattleStatusWindowSetPendingStepObj **)((char *)table + offset);
    obj->value14 = (s32)abs_value;

    obj = *(BattleStatusWindowSetPendingStepObj **)((char *)table + offset);
    switch (obj->state) {
    case 3:
    case 4:
    case 6:
    case 8:
    case 10:
        obj->flags |= 0x800000;
        break;
    }
}

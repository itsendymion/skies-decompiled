typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;

typedef struct BattleStatusWindowClearOrLatchMaskObj {
    s32 flags;
    char pad4[0xE];
    s16 state;
    char pad14[0x28];
    u16 flags3C;
    char pad3E[2];
    u16 flags40;
    char pad42[0x2A];
    s16 value6C;
} BattleStatusWindowClearOrLatchMaskObj;

extern BattleStatusWindowClearOrLatchMaskObj *battle_status_windows[];

/*
 * Mode 1 in states 1/2/6/8 latches the `mask` bits present in +0x3C into
 * +0x40 and flags the slot; every other case clears `mask` from +0x3C.
 */
void battle_status_window_clear_or_latch_mask(s16 index, u16 mask, s32 mode) {
    BattleStatusWindowClearOrLatchMaskObj *obj = battle_status_windows[index];

    if (obj == 0) {
        return;
    }
    /* 0x40000000: slot disabled. */
    if (obj->flags & 0x40000000) {
        return;
    }

    if (mode == 1) {
        switch (obj->state) {
        case 1:
        case 2:
        case 6:
        case 8:
            mask &= obj->flags3C;
            if (mask == 0) {
                return;
            }

            obj->flags40 |= mask;
            obj = battle_status_windows[index];
            obj->value6C = 0xFF;
            obj = battle_status_windows[index];
            obj->flags |= 0x08000000;
            return;
        default:
            obj->flags3C &= ~mask;
            return;
        }
    }

    obj->flags3C &= ~mask;
}

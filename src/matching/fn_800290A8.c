typedef signed short s16;
typedef unsigned short u16;

typedef struct BattleStatusWindowTestMaskObj {
    char pad0[0x3C];
    u16 flags3C;
} BattleStatusWindowTestMaskObj;

extern BattleStatusWindowTestMaskObj *battle_status_windows[];

/*
 * Returns whether actor slot `index` exists and has any `mask` bit set in
 * +0x3C. The disabled flag 0x40000000 is not checked.
 */
int battle_status_window_test_mask(s16 index, u16 mask) {
    BattleStatusWindowTestMaskObj *obj = battle_status_windows[index];

    if (obj == 0) {
        return 0;
    }

    return (mask & obj->flags3C) != 0;
}

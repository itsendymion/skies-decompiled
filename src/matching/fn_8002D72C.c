typedef signed char s8;
typedef unsigned char u8;
typedef short s16;

typedef struct {
    s16 field_0;
    s16 field_2;
    char pad4;
    s8 field_5;
    u8 field_6;
    char pad7;
    s16 field_8;
    s16 field_a;
    char padc[0x1c];
    s16 field_28[6];
    s16 field_34[6];
    s16 field_40[16];
    s16 field_60[16];
    s16 field_80[5];
    s16 field_8a[5];
    s16 field_94[6];
    s16 field_a0[6];
    char padac[0xc];
    s8 field_b8;
    s8 field_b9;
    s16 field_ba;
    s16 field_bc[6];
    s16 field_c8[16];
    s16 field_e8[5];
    s16 field_f2[6];
} BattleRecordRecomputeDerivedStatsObj;

/*
 * Recomputes a battle record's derived stats as clamp(modifier + base).
 * Each sum is truncated to s16 (s8 for +0x5) before it is clamped.
 */
void battle_record_recompute_derived_stats(BattleRecordRecomputeDerivedStatsObj* obj) {
    s16 value;
    s8 byte_value;
    int i;

    value = obj->field_2 + obj->field_b8;
    if (value < 0) {
        value = 0;
    }
    obj->field_0 = value;

    byte_value = obj->field_6 + obj->field_b9;
    if (byte_value < 1) {
        byte_value = 1;
    } else if (byte_value > obj->field_b9 * 2) {
        byte_value = obj->field_b9 * 2;
    }
    obj->field_5 = byte_value;

    value = obj->field_a + obj->field_ba;
    if (value < 1) {
        value = 1;
    } else if (value > obj->field_ba * 2) {
        value = obj->field_ba * 2;
    }
    obj->field_8 = value;

    /* +0x28[6] = clamp(+0x34 + +0xBC, 0, 255) */
    for (i = 0; i < 6; i++) {
        value = obj->field_34[i] + obj->field_bc[i];
        if (value < 0) {
            value = 0;
        } else if (value > 255) {
            value = 255;
        }
        obj->field_28[i] = value;
    }

    /* +0x40[16] = clamp(+0x60 + +0xC8, 0, 255) */
    for (i = 0; i < 16; i++) {
        value = obj->field_60[i] + obj->field_c8[i];
        if (value < 0) {
            value = 0;
        } else if (value > 255) {
            value = 255;
        }
        obj->field_40[i] = value;
    }

    /* +0x80[5] = clamp(+0x8A + +0xE8, 1, 2 * base) */
    for (i = 0; i < 5; i++) {
        value = obj->field_8a[i] + obj->field_e8[i];
        if (value < 1) {
            value = 1;
        } else if (value > obj->field_e8[i] * 2) {
            value = obj->field_e8[i] * 2;
        }
        obj->field_80[i] = value;
    }

    /* +0x94[6] = clamp(+0xA0 + +0xF2, 1, 2 * base) */
    for (i = 0; i < 6; i++) {
        value = obj->field_a0[i] + obj->field_f2[i];
        if (value < 1) {
            value = 1;
        } else if (value > obj->field_f2[i] * 2) {
            value = obj->field_f2[i] * 2;
        }
        obj->field_94[i] = value;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct ShipCardApplyWeakeningValues {
    u8 pad_00[0x1C];
    s16 value_1C;
    s16 delta_1E;
    s16 value_20;
    s16 delta_22;
    u8 pad_24[0x1C];
    s16 value_40;
    s16 delta_42;
    u8 pad_44[0x0C];
    s16 timer_50;
    s16 timer_52;
    s16 timer_54;
    u8 pad_56[0x20];
    s16 value_76;
    s16 delta_78;
    s16 value_7A;
    s16 delta_7C;
    u8 pad_7E[0x1A];
    s16 value_98;
    s16 delta_9A;
    s16 value_9C;
    s16 delta_9E;
    u8 pad_A0[0x1A];
    s16 value_BA;
    s16 delta_BC;
    s16 value_BE;
    s16 delta_C0;
    u8 pad_C2[0x1A];
    s16 value_DC;
    s16 delta_DE;
    s16 value_E0;
    s16 delta_E2;
    u8 pad_E4[0x1A];
    s16 value_FE;
    s16 delta_100;
    s16 value_102;
    s16 delta_104;
} ShipCardApplyWeakeningValues;

typedef struct ShipCardApplyWeakeningGlobal {
    s16 flags_00;
    s16 flags_02;
    u8 pad_04[0x1C];
    ShipCardApplyWeakeningValues *values_20;
    ShipCardApplyWeakeningValues *values_24;
} ShipCardApplyWeakeningGlobal;

extern ShipCardApplyWeakeningGlobal *ship_battle_table;
extern s8 magic_records[];
extern const s8 ship_item_records[];

#define SCALE_FIELD(base, value_field, delta_field) \
    do { \
        (base)->delta_field = -(base)->value_field / 4; \
        (base)->value_field += (base)->delta_field; \
    } while (0)

void ship_card_apply_weakening(s8 *record)
{
    ShipCardApplyWeakeningValues *values;
    s16 *flags;
    s32 limit;
    const s8 *entry;

    if (record[1] == 0) {
        values = ship_battle_table->values_24;
        flags = &ship_battle_table->flags_02;
    } else {
        values = ship_battle_table->values_20;
        flags = &ship_battle_table->flags_00;
    }

    switch (record[0]) {
    case 5:
        if (record[7] == 0) {
            return;
        }
        if (record[7] == 4) {
            return;
        }
        limit = magic_records[(*(s16 *)(record + 8) * 0x30) + 0x29];
        if (values->timer_54 > limit) {
            record[7] = 0;
            return;
        }
        if (values->timer_54 == 0) {
            SCALE_FIELD(values, value_1C, delta_1E);
            SCALE_FIELD(values, value_20, delta_22);
            SCALE_FIELD(values, value_40, delta_42);
            SCALE_FIELD(values, value_76, delta_78);
            SCALE_FIELD(values, value_7A, delta_7C);
            SCALE_FIELD(values, value_98, delta_9A);
            SCALE_FIELD(values, value_9C, delta_9E);
            SCALE_FIELD(values, value_BA, delta_BC);
            SCALE_FIELD(values, value_BE, delta_C0);
            SCALE_FIELD(values, value_DC, delta_DE);
            SCALE_FIELD(values, value_E0, delta_E2);
            SCALE_FIELD(values, value_FE, delta_100);
            SCALE_FIELD(values, value_102, delta_104);
        }
        record[7] = 1;
        values->timer_54 = magic_records[(*(s16 *)(record + 8) * 0x30) + 0x29];
        *flags &= ~3;
        values->timer_52 = 0;
        values->timer_50 = 0;
        *flags |= 4;
        return;
    case 1:
        entry = ship_item_records;
        entry += (*(s16 *)(record + 8) - 0x1E0) * 0x24;
        limit = *(entry += 0x13);
        if (values->timer_54 > limit) {
            record[7] = 0;
            return;
        }
        if (values->timer_54 == 0) {
            SCALE_FIELD(values, value_1C, delta_1E);
            SCALE_FIELD(values, value_20, delta_22);
            SCALE_FIELD(values, value_40, delta_42);
            SCALE_FIELD(values, value_76, delta_78);
            SCALE_FIELD(values, value_7A, delta_7C);
            SCALE_FIELD(values, value_98, delta_9A);
            SCALE_FIELD(values, value_9C, delta_9E);
            SCALE_FIELD(values, value_BA, delta_BC);
            SCALE_FIELD(values, value_BE, delta_C0);
            SCALE_FIELD(values, value_DC, delta_DE);
            SCALE_FIELD(values, value_E0, delta_E2);
            SCALE_FIELD(values, value_FE, delta_100);
            SCALE_FIELD(values, value_102, delta_104);
        }
        record[7] = 1;
        values->timer_54 = *entry;
        *flags &= ~3;
        values->timer_52 = 0;
        values->timer_50 = 0;
        *flags |= 4;
        return;
    case 2:
    case 7:
        return;
    default:
        return;
    }
}

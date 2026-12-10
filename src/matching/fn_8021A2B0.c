typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef struct { s8 kind; u8 pad; s16 value; } Bonus;
typedef struct { u8 pad_00[0x1A]; Bonus bonuses[1]; u8 pad_1E[6]; } Equipment;
typedef struct { u8 pad_00[0x12]; Bonus bonuses[4]; u8 pad_22[6]; } Accessory;
typedef struct { u8 pad_00[0x12]; Bonus bonus; u8 pad_16[14]; } Ability;
typedef struct { u8 pad_00[0x18]; s16 equipment[5]; s16 accessories[3]; } Loadout;
extern Equipment ship_cannon_records[];
extern Accessory ship_accessory_records[];
extern Ability crew_records[];
static inline s32 kind_ok(s32 kind) {
    s32 result = 0;
    if (kind >= 0 && kind < 0x62) result = 1;
    return result;
}
static inline s32 equipment_ok(s32 id) {
    s32 result = 0;
    if (id >= 0x190 && id <= 0x1B7) result = 1;
    return result;
}
static inline s32 accessory_ok(s32 id) {
    s32 result = 0;
    if (id >= 0x1B8 && id <= 0x1DF) result = 1;
    return result;
}
static inline s32 ability_ok(s32 id) {
    s32 result = 0;
    if (id >= 0 && id < 22) result = 1;
    return result;
}
static inline s32 bonus_value(Bonus *bonus, s32 kind) {
    s32 result = 0;
    if (bonus != 0 && kind_ok(kind)) {
        if (bonus->kind == kind) result = bonus->value;
    }
    return result;
}
static inline s32 equipment_value(s32 id, s32 kind) {
    s32 result = 0;
    if (equipment_ok(id) && kind_ok(kind)) {
        Bonus *bonus = ship_cannon_records[id - 0x190].bonuses;
        s32 i;
        for (i = 0; i < 1; i++, bonus++) {
            result += bonus_value(bonus, kind);
        }
    }
    return result;
}
static inline s32 accessory_value(s32 id, s32 kind) {
    s32 result = 0;
    if (accessory_ok(id) && kind_ok(kind)) {
        Bonus *bonus = ship_accessory_records[id - 0x1B8].bonuses;
        s32 i;
        for (i = 0; i < 4; i++) {
            result += bonus_value(&bonus[i], kind);
        }
    }
    return result;
}
static inline s32 ability_value(s32 id, s32 kind) {
    s32 result = 0;
    if (ability_ok(id) && kind_ok(kind))
        result = bonus_value(&crew_records[id].bonus, kind);
    return result;
}
static inline s32 equipment_total(s16 *ids, s32 kind) {
    s32 result = 0;
    s32 i;
    if (ids != 0 && kind_ok(kind))
        for (i = 0; i < 5; i++) result += equipment_value(ids[i], kind);
    return result;
}
static inline s32 accessory_total(s16 *ids, s32 kind) {
    s32 result = 0;
    s32 i;
    if (ids != 0 && kind_ok(kind))
        for (i = 0; i < 3; i++) result += accessory_value(ids[i], kind);
    return result;
}
static inline s32 ability_total(s8 *ids, s32 kind) {
    s32 result = 0;
    s32 i;
    if (ids != 0 && kind_ok(kind))
        for (i = 0; i < 22; i++) result += ability_value(ids[i], kind);
    return result;
}
s32 ship_stats_bonus_total(Loadout *loadout, s8 *abilities, s32 kind) {
    s32 result = 0;
    if (loadout != 0 && abilities != 0 && kind_ok(kind)) {
        result += equipment_total(loadout->equipment, kind);
        result += accessory_total(loadout->accessories, kind);
        result += ability_total(abilities, kind);
    }
    return result;
}

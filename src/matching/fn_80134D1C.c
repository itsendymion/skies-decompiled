typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

/* One 0x22-byte equipment entry of the party card (ship_party_ship_init_from_config parts_60[5]). */
typedef struct ShipWeaponInfoFillInfo {
    char name_00[0x11];
    char pad_11[0x01];
    s16 id_12;
    u8 kind_14;
    u8 rank_15;
    s16 attack_16;
    s16 attack_bonus_18;
    s16 hit_1A;
    s16 hit_bonus_1C;
    s8 range_1E;
    s8 cost_1F;
    s8 flag_20;
} ShipWeaponInfoFillInfo;

/* 0x24-byte equipment definition in ship_cannon_records, indexed by id - 0x190. */
typedef struct ShipWeaponInfoFillEquipment {
    char name_00[0x11];
    s8 mask_11;
    s8 kind_12;
    s8 rank_13;
    s16 value_14;
    s16 value_16;
    s8 range_18;
    s8 cost_19;
    u8 bonus_1A[4];
    u8 pad_1E[6];
} ShipWeaponInfoFillEquipment;

typedef struct ShipWeaponInfoFillMember {
    char pad_00[0x18];
    s16 ids_18[5];
} ShipWeaponInfoFillMember;

extern const ShipWeaponInfoFillEquipment ship_cannon_records[];

extern s32 ship_stats_equipment_slot_valid(s32 slot);
extern s32 ship_stats_weapon_id_valid(s32 id);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern s32 ship_stats_part_attack_value(ShipWeaponInfoFillMember *member, void *party, const ShipWeaponInfoFillEquipment *equipment);
extern s32 ship_stats_part_hit_value(ShipWeaponInfoFillMember *member, void *party, const ShipWeaponInfoFillEquipment *equipment);
extern s32 ship_stats_weapon_range(ShipWeaponInfoFillMember *member, void *party, const ShipWeaponInfoFillEquipment *equipment);
extern s32 ship_stats_weapon_cost(ShipWeaponInfoFillMember *member, void *party, const ShipWeaponInfoFillEquipment *equipment);
extern void memset(void *destination, s32 value, s32 size);

void ship_weapon_info_fill(ShipWeaponInfoFillInfo *info, ShipWeaponInfoFillMember *member, void *party, s32 slot)
{
    const ShipWeaponInfoFillEquipment *equipment;
    s16 id;

    if (info == 0) {
        return;
    }
    if (member == 0 || party == 0 || ship_stats_equipment_slot_valid(slot) == 0 || ship_stats_weapon_id_valid(member->ids_18[slot]) == 0) {
        if (info != 0) {
            memset(info, 0, 0x11);
            info->rank_15 = info->kind_14 = info->id_12 = -1;
            info->attack_16 = 0;
            info->attack_bonus_18 = 0;
            info->hit_1A = 0;
            info->hit_bonus_1C = 0;
            info->range_1E = 0;
            info->cost_1F = 0;
            info->flag_20 = 0;
        }
    } else {
        id = member->ids_18[slot];
        equipment = &ship_cannon_records[id - 0x190];
        words_copy_block(info->name_00, equipment->name_00, 0x11);
        info->id_12 = id;
        info->kind_14 = equipment->kind_12;
        info->rank_15 = equipment->rank_13;
        info->attack_16 = ship_stats_part_attack_value(member, party, equipment);
        info->attack_bonus_18 = 0;
        info->hit_1A = ship_stats_part_hit_value(member, party, equipment);
        info->hit_bonus_1C = 0;
        info->range_1E = ship_stats_weapon_range(member, party, equipment);
        info->cost_1F = ship_stats_weapon_cost(member, party, equipment);
        info->flag_20 = 0;
    }
}

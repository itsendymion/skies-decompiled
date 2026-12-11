typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct PartyMemberFillStatsStats {
    u8 pad_00[0x48];
    s16 base_attack_48;
    u8 pad_4A[0x02];
    s16 base_defense_4C;
    s16 base_quick_4E;
    u8 pad_50[0x02];
    s16 attack_52;
    s16 defense_54;
    s16 magic_defense_56;
    s16 hit_58;
    s16 quick_5A;
} PartyMemberFillStatsStats;

typedef struct PartyMemberFillStatsMember {
    u8 pad_00[0x10];
    s16 weapon_10;
    s16 armor_12;
    s16 accessory_14;
    u8 pad_16[0x46];
} PartyMemberFillStatsMember;

extern PartyMemberFillStatsMember game_progress[];

extern s32 inventory_item_value_by_kind(s32 item, s32 kind);

void party_member_fill_stats(PartyMemberFillStatsStats *stats, s32 index) {
    s16 total;

    total = 0;
    stats->attack_52 = stats->base_attack_48;
    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, 0x10);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, 0x10);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, 0x10);
    }
    stats->attack_52 += total;
    if (stats->attack_52 > 999) {
        stats->attack_52 = 999;
    }

    total = 0;
    stats->defense_54 = stats->base_defense_4C;
    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, 0x11);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, 0x11);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, 0x11);
    }
    stats->defense_54 += total;
    if (stats->defense_54 > 999) {
        stats->defense_54 = 999;
    }

    total = 0;
    stats->magic_defense_56 = stats->base_defense_4C;
    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, 0x12);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, 0x12);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, 0x12);
    }
    stats->magic_defense_56 += total;
    if (stats->magic_defense_56 > 999) {
        stats->magic_defense_56 = 999;
    }

    total = 0;
    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, 0x13);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, 0x13);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, 0x13);
    }
    stats->hit_58 = total;
    if (stats->hit_58 > 999) {
        stats->hit_58 = 999;
    }

    total = 0;
    stats->quick_5A = stats->base_quick_4E;
    if (game_progress[index].weapon_10 != -1) {
        total = inventory_item_value_by_kind(game_progress[index].weapon_10, 0x14);
    }
    if (game_progress[index].armor_12 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].armor_12, 0x14);
    }
    if (game_progress[index].accessory_14 != -1) {
        total += inventory_item_value_by_kind(game_progress[index].accessory_14, 0x14);
    }
    stats->quick_5A += total;
    if (stats->quick_5A > 999) {
        stats->quick_5A = 999;
    }
}

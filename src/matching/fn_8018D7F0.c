typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;

typedef struct StatusPanelPreviewEquipmentEquipment {
    u8 pad_00[0x10];
    s16 weapon_10;
    s16 armor_12;
    s16 accessory_14;
    u8 pad_16[0x5C - 0x16];
} StatusPanelPreviewEquipmentEquipment;

typedef struct StatusPanelPreviewEquipmentStats {
    u8 pad_00[0x4A];
    s16 stat_4A;
    u8 pad_4C[4];
    s16 stat_50;
    s16 stat_52;
    s16 stat_54;
    s16 stat_56;
    s16 stat_58;
    s16 stat_5A;
    u8 pad_5C[0x78 - 0x5C];
} StatusPanelPreviewEquipmentStats;

typedef struct StatusPanelPreviewEquipmentCompare {
    s32 current;
    s32 change;
} StatusPanelPreviewEquipmentCompare;

typedef struct StatusPanelPreviewEquipmentState {
    u8 pad_00[3];
    s8 member_03;
    u8 pad_04[4];
    StatusPanelPreviewEquipmentCompare stats_08[7];
    s32 weapon_40;
    s32 armor_44;
    s32 accessory_48;
} StatusPanelPreviewEquipmentState;

extern StatusPanelPreviewEquipmentEquipment game_progress[];
extern StatusPanelPreviewEquipmentStats party_derived_stats[];
extern u8 item_stat_rows[];

extern s32 item_category(s16 id);
extern void party_member_derive_numbers(s32 member);

static inline void compare_stat(StatusPanelPreviewEquipmentCompare *entry, s32 value)
{
    if (value == entry->current) {
        entry->change = 1;
    } else if (value < entry->current) {
        entry->change = 3;
    } else {
        entry->change = 2;
    }
    entry->current = value;
}

static inline void compare_stat_block(StatusPanelPreviewEquipmentState *state, StatusPanelPreviewEquipmentStats *stats)
{
    s32 value_50;
    s32 value_5A;
    s32 value_58;
    s32 value_56;
    s32 value_4A;
    s32 value_54;
    s32 value_52;

    value_52 = stats->stat_52;
    value_54 = stats->stat_54;
    value_4A = stats->stat_4A;
    value_56 = stats->stat_56;
    value_58 = stats->stat_58;
    value_5A = stats->stat_5A;
    value_50 = stats->stat_50;
    compare_stat(&state->stats_08[0], value_52);
    compare_stat(&state->stats_08[1], value_54);
    compare_stat(&state->stats_08[2], value_4A);
    compare_stat(&state->stats_08[3], value_56);
    compare_stat(&state->stats_08[4], value_58);
    compare_stat(&state->stats_08[5], value_5A);
    compare_stat(&state->stats_08[6], value_50);
}

void status_panel_preview_equipment(StatusPanelPreviewEquipmentState *state) {
    s16 previous;
    StatusPanelPreviewEquipmentEquipment *equipment = &game_progress[state->member_03];
    s32 item;
    s32 category;
    StatusPanelPreviewEquipmentStats *stats = &party_derived_stats[state->member_03];

    state->weapon_40 = equipment->weapon_10;
    state->armor_44 = equipment->armor_12;
    state->accessory_48 = equipment->accessory_14;
    item = *(s32 *)(item_stat_rows + 0xB4);
    category = item_category((s16)item);
    switch (category) {
    case 0:
        previous = equipment->weapon_10;
        equipment->weapon_10 = item;
        break;
    case 1:
        previous = equipment->armor_12;
        if (item == equipment->armor_12) {
            equipment->armor_12 = -1;
        } else {
            equipment->armor_12 = item;
        }
        break;
    case 2:
        previous = equipment->accessory_14;
        if (item == equipment->accessory_14) {
            equipment->accessory_14 = -1;
        } else {
            equipment->accessory_14 = item;
        }
        break;
    }
    party_member_derive_numbers(state->member_03);

    compare_stat_block(state, stats);

    switch (category) {
    case 0:
        equipment->weapon_10 = previous;
        break;
    case 1:
        equipment->armor_12 = previous;
        break;
    case 2:
        equipment->accessory_14 = previous;
        break;
    }
    party_member_derive_numbers(state->member_03);
}

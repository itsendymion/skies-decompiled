typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct StatusPanelFillMemberRecordMember {
    u8 pad_00[0x0B];
    u8 level_0B;
    u8 pad_0C[0x02];
    s8 rank_0E;
    u8 pad_0F;
    s16 weapon_10;
    s16 armor_12;
    s16 accessory_14;
    u8 pad_16[0x04];
    s16 value_1A;
    s16 value_1C;
    s16 value_1E;
    u8 pad_20[0x04];
    u32 experience_24;
    u8 pad_28[0x0C];
    s8 stats_34[6];
    u8 pad_3A[0x22];
} StatusPanelFillMemberRecordMember;

typedef struct StatusPanelFillMemberRecordParty {
    StatusPanelFillMemberRecordMember members_00[9];
    u8 pad_33C[0x0C];
    s16 title_counter_348;
} StatusPanelFillMemberRecordParty;

typedef struct StatusPanelFillMemberRecordCharacter {
    u8 pad_00[0x48];
    s16 value_48;
    s16 value_4A;
    s16 value_4C;
    s16 value_4E;
    s16 value_50;
    s16 value_52;
    s16 value_54;
    s16 value_56;
    s16 value_58;
    s16 value_5A;
    u8 pad_5C[0x1C];
} StatusPanelFillMemberRecordCharacter;

typedef struct StatusPanelFillMemberRecordPanel {
    u8 kind_00;
    u8 flag_01;
    u8 flag_02;
    s8 index_03;
    u8 level_04;
    u8 pad_05[0x03];
    s32 stat_08;
    s32 zero_0C;
    s32 stat_10;
    s32 zero_14;
    s32 stat_18;
    s32 zero_1C;
    s32 stat_20;
    s32 zero_24;
    s32 stat_28;
    s32 zero_2C;
    s32 stat_30;
    s32 zero_34;
    s32 stat_38;
    s32 zero_3C;
    s32 weapon_40;
    s32 armor_44;
    s32 accessory_48;
    void *weapon_name_4C;
    u8 *armor_name_50;
    u8 *accessory_name_54;
    u32 experience_58;
    s32 next_level_5C;
    s32 value_60;
    s32 rank_64;
    s32 value_68;
    s32 value_6C;
    s32 value_70;
    s32 value_74;
    s32 value_78;
    s32 title_name_7C;
    s32 stats_80[6];
    s32 magic_98[6];
} StatusPanelFillMemberRecordPanel;

extern StatusPanelFillMemberRecordParty game_progress;
extern StatusPanelFillMemberRecordCharacter party_derived_stats[];
extern u8 armor_records[];
extern u8 accessory_records[];

extern void *item_data_row(s32 weapon);
extern s32 party_member_exp_to_next_level(s32 index);
/* party_title_name_record ignores its argument and returns the `char *` title-name
   record for the current title rank (party_work_out_vyse_title thresholds the counter). */
extern s32 party_title_name_record(s32 id);
extern s32 party_member_magic_exp_to_next(s32 index, s32 kind);

void status_panel_fill_member_record(StatusPanelFillMemberRecordPanel *panel, s8 index, u8 flag_a, u8 flag_b, u8 kind) {
    StatusPanelFillMemberRecordParty *party = &game_progress;
    StatusPanelFillMemberRecordMember *member = &party->members_00[index];
    StatusPanelFillMemberRecordCharacter *character = &party_derived_stats[index];

    panel->kind_00 = kind;
    panel->flag_01 = flag_a;
    panel->flag_02 = flag_b;
    panel->index_03 = index;
    panel->level_04 = party->members_00[index].level_0B;
    panel->stat_08 = character->value_52;
    panel->zero_0C = 0;
    panel->stat_10 = character->value_54;
    panel->zero_14 = 0;
    panel->stat_18 = character->value_4A;
    panel->zero_1C = 0;
    panel->stat_20 = character->value_56;
    panel->zero_24 = 0;
    panel->stat_28 = character->value_58;
    panel->zero_2C = 0;
    panel->stat_30 = character->value_5A;
    panel->zero_34 = 0;
    panel->stat_38 = character->value_50;
    panel->zero_3C = 0;

    panel->weapon_40 = member->weapon_10;
    if (panel->weapon_40 == -1) {
        panel->weapon_name_4C = 0;
    } else {
        panel->weapon_name_4C = item_data_row(member->weapon_10);
    }
    panel->armor_44 = member->armor_12;
    if (panel->armor_44 == -1) {
        panel->armor_name_50 = 0;
    } else {
        panel->armor_name_50 = armor_records + (member->armor_12 - 0x50) * 0x28;
    }
    panel->accessory_48 = member->accessory_14;
    if (panel->accessory_48 == -1) {
        panel->accessory_name_54 = 0;
    } else {
        panel->accessory_name_54 = accessory_records + (member->accessory_14 - 0xA0) * 0x28;
    }

    panel->experience_58 = member->experience_24;
    panel->next_level_5C = party_member_exp_to_next_level(index);
    panel->value_60 = member->value_1A;
    panel->rank_64 = member->rank_0E;
    panel->value_68 = member->value_1C;
    panel->value_6C = member->value_1E;
    panel->value_70 = character->value_48;
    panel->value_74 = character->value_4C;
    panel->value_78 = character->value_4E;
    panel->title_name_7C = party_title_name_record(party->title_counter_348);
    panel->stats_80[0] = member->stats_34[0];
    panel->stats_80[1] = member->stats_34[1];
    panel->stats_80[2] = member->stats_34[2];
    panel->stats_80[3] = member->stats_34[3];
    panel->stats_80[4] = member->stats_34[4];
    panel->stats_80[5] = member->stats_34[5];
    panel->magic_98[0] = party_member_magic_exp_to_next(index, 0);
    panel->magic_98[1] = party_member_magic_exp_to_next(index, 1);
    panel->magic_98[2] = party_member_magic_exp_to_next(index, 2);
    panel->magic_98[3] = party_member_magic_exp_to_next(index, 3);
    panel->magic_98[4] = party_member_magic_exp_to_next(index, 4);
    panel->magic_98[5] = party_member_magic_exp_to_next(index, 5);
}

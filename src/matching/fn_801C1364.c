typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ShopCopyPartyMemberSlot {
    u8 *source_00;
    s8 member_04;
    u8 kind_05;
    u8 element_06;
    u8 rank_07;
    u8 level_08;
    u8 pad_09;
    s16 stat_0A;
    s16 stat_0C;
    s16 stat_0E;
    s16 stat_10;
    s16 stat_12;
    s16 stat_14;
    s16 stat_16;
    s16 stat_18;
    s16 stat_1A;
    s16 stat_1C;
    s16 stat_1E;
    u16 stat_20;
    u8 pad_22[2];
} ShopCopyPartyMemberSlot;

typedef struct ShopCopyPartyMemberTable {
    u8 pad_00[0x38];
    ShopCopyPartyMemberSlot slots_38[4];
} ShopCopyPartyMemberTable;

typedef struct ShopCopyPartyMemberOwner {
    u8 pad_00[0x24];
    ShopCopyPartyMemberTable *table_24;
} ShopCopyPartyMemberOwner;

extern ShopCopyPartyMemberOwner *shop_screen_task;
extern u8 game_progress[];
extern u8 party_derived_stats[];
extern char shop_copy_party_member_message[];

extern void debug_print_compiled_out(const char *format, ...);

void shop_copy_party_member(u8 index)
{
    s8 member;
    u8 *stats;
    u8 *growth;

    if (index >= 4) {
        debug_print_compiled_out(shop_copy_party_member_message, index);
    }
    member = game_progress[0x328 + index];
    shop_screen_task->table_24->slots_38[index].member_04 = member;
    stats = game_progress + member * 0x5C;
    growth = party_derived_stats + member * 0x78;
    shop_screen_task->table_24->slots_38[index].source_00 = stats;
    shop_screen_task->table_24->slots_38[index].kind_05 = stats[0x0B];
    shop_screen_task->table_24->slots_38[index].element_06 = stats[0x0D];
    shop_screen_task->table_24->slots_38[index].rank_07 = stats[0x0E];
    shop_screen_task->table_24->slots_38[index].stat_10 = *(s16 *)(stats + 0x18);
    shop_screen_task->table_24->slots_38[index].stat_12 = *(s16 *)(stats + 0x1A);
    shop_screen_task->table_24->slots_38[index].level_08 = stats[0x0F];
    shop_screen_task->table_24->slots_38[index].stat_0A = *(s16 *)(stats + 0x10);
    shop_screen_task->table_24->slots_38[index].stat_0C = *(s16 *)(stats + 0x12);
    shop_screen_task->table_24->slots_38[index].stat_0E = *(s16 *)(stats + 0x14);
    shop_screen_task->table_24->slots_38[index].stat_14 = *(s16 *)(growth + 0x52);
    shop_screen_task->table_24->slots_38[index].stat_16 = *(s16 *)(growth + 0x54);
    shop_screen_task->table_24->slots_38[index].stat_18 = *(s16 *)(growth + 0x4A);
    shop_screen_task->table_24->slots_38[index].stat_1A = *(s16 *)(growth + 0x56);
    shop_screen_task->table_24->slots_38[index].stat_1C = *(s16 *)(growth + 0x58);
    shop_screen_task->table_24->slots_38[index].stat_1E = *(s16 *)(growth + 0x5A);
    shop_screen_task->table_24->slots_38[index].stat_20 = *(s16 *)(growth + 0x50);
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct FieldMenuApplyQueryRowToStatsRow {
    s16 value_00;
    u8 pad_02[0x12];
} FieldMenuApplyQueryRowToStatsRow;

typedef struct FieldMenuApplyQueryRowToStatsRequest {
    s32 member_00;
    s32 level_04;
    u8 flag_08;
    u8 pad_09[0x0D];
    FieldMenuApplyQueryRowToStatsRow rows_16[5];
    u8 pad_7A[0x0A];
} FieldMenuApplyQueryRowToStatsRequest;

typedef struct FieldMenuApplyQueryRowToStatsOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} FieldMenuApplyQueryRowToStatsOwner;

extern u8 menu_page_records[];
extern s8 game_progress[];
extern FieldMenuApplyQueryRowToStatsOwner *field_menu_root;

extern void inventory_query_equipment(FieldMenuApplyQueryRowToStatsRequest *request);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);

void field_menu_apply_query_row_to_stats(void)
{
    s32 flag;
    FieldMenuApplyQueryRowToStatsRequest request;
    u8 *global = menu_page_records;
    u8 *state = field_menu_root->slot_24[0];
    s8 rank;
    s32 index;
    s32 value;
    s32 level;

    index = *(s32 *)(global + 0x7C);
    value = game_progress[index + 0x328];
    level = *(s32 *)(global + 0x3C4) + 1;
    flag = *(s32 *)(state + 0x44);
    rank = *(s32 *)(state + 4);
    request.member_00 = value;
    request.level_04 = level;
    request.flag_08 = flag;
    inventory_query_equipment(&request);
    field_menu_fill_stat_row(3, request.rows_16[rank].value_00, *(s32 *)(global + 0x3C4) + 1);
    field_menu_fill_stat_row(4, request.rows_16[rank].value_00, *(s32 *)(global + 0x3C4) + 1);
}

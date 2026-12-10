typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct QueryRow {
    u8 state;
    s8 status;
    u8 category;
    u8 unknown03[3];
    s16 id;
    u8 unknown08[4];
    u32 first, second;
} QueryRow;
typedef struct Query {
    s32 member, category;
    u8 page;
    s8 pages;
    u8 flag, unknown0B[5];
    QueryRow rows[6];
} Query;
typedef struct Member {
    s32 field00, selection;
    u8 unknown08[0x3C];
    s32 page;
} Member;
typedef struct Party { u8 unknown00[0x24]; Member **members; } Party;
typedef struct Config {
    u8 unknown00[0x52C];
    s32 member;
    u8 unknown530[0x1C];
    s32 category;
} Config;
extern Config menu_page_records;
extern Party *field_menu_root;
extern void inventory_query_equipment(Query *query);
s16 equipment_page_selected_id(void) {
    Query query;
    Config *config = &menu_page_records;
    Member *member;
    s32 number;
    s32 category;
    s32 page;

    member = field_menu_root->members[0];
    category = config->category + 6;
    number = (s8)config->member;
    page = member->page;
    query.member = number;
    query.category = category;
    query.page = page;
    inventory_query_equipment(&query);
    return query.rows[member->selection].id;
}

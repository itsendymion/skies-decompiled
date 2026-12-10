typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

/* One row of the menu query filled by field_menu_build_current_query (stride 0x14). */
typedef struct MenuRow {
    s8 enabled_00;
    u8 pad_01[3];
    s16 target_04; /* 0 none, 1 one member, 2 whole party, 0xF0 ship */
    s16 item_06;
    s16 effect_08;
    u8 pad_0A[0xA];
} MenuRow;

typedef struct MenuQuery {
    s32 field_00;
    s32 selected_04;
    u8 field_08;
    u8 pad_09[7];
    MenuRow rows[6];
} MenuQuery;

/* Configuration entry returned by field_menu_build_current_query (cursor at +0x04). */
typedef struct MenuCursor {
    s32 field_00;
    s32 index_04;
} MenuCursor;

typedef struct MenuOwner {
    u8 pad_00[0x24];
    MenuCursor **cursors_24;
} MenuOwner;

typedef struct MenuConfig {
    u8 pad_000[0x7C];
    s32 member_07C;
    u8 pad_080[0xEC];
    s32 mode_16C;
    u8 pad_170[0x1EC];
    s32 special_35C;
} MenuConfig;

typedef struct Party {
    s8 *members_00;
    u8 pad_04[8];
    s8 count_0C;
} Party;

/* Character record in game_progress (stride 0x5C); field names follow party_member_record. */
typedef struct Character {
    u8 pad_00[0xD];
    s8 mp_0D;
    s8 max_mp_0E;
    u8 pad_0F[0x4D];
} Character;

typedef struct ArtInfo {
    u8 pad_00[0x15];
    s8 effect_15;
    u8 pad_16[0x1A];
} ArtInfo;

typedef struct ItemInfo {
    u8 pad_00[0x12];
    s8 effect_12;
    u8 pad_13[0x11];
} ItemInfo;

typedef struct ShipItemInfo {
    u8 pad_00[0x12];
    u8 effect_12;
    u8 pad_13[0x11];
} ShipItemInfo;

extern Party menu_screen_table;
extern MenuConfig menu_page_records;
extern MenuOwner *field_menu_root;
extern Character game_progress[];
extern ArtInfo magic_records[];
extern ItemInfo item_records[];
extern ShipItemInfo ship_item_records[];

extern MenuCursor *field_menu_build_current_query(MenuQuery *query);
extern s32 item_use_target_hp_below_max(s8 index);
extern s32 item_use_stat_below_cap(s32 effect, s32 index);
extern s32 party_use_from_menu(s32 slot, s32 first, s32 kind, s32 value, s32 all);
extern s32 item_category(s16 value);
extern void field_menu_resolve_resource_slot(s32 slot);

/* MP counterpart of item_use_target_hp_below_max's party-member test (no index bound). */
static inline s32 MemberMpBelowMax(s8 index)
{
    Character *member = &game_progress[menu_screen_table.members_00[index]];

    return member->max_mp_0E > member->mp_0D;
}

static inline s8 PartySlot(s32 index)
{
    s8 *slots = (s8 *)game_progress + 0x328;

    return slots[index];
}

static inline s8 CurrentRowEnabled(MenuQuery *query)
{
    MenuCursor *cursor = field_menu_build_current_query(query);

    return query->rows[cursor->index_04].enabled_00;
}

static inline s16 CurrentRowTarget(MenuQuery *query)
{
    MenuCursor *cursor = field_menu_build_current_query(query);

    return query->rows[cursor->index_04].target_04;
}

static inline s16 CurrentRowItem(MenuQuery *query)
{
    MenuCursor *cursor = field_menu_build_current_query(query);

    return query->rows[cursor->index_04].item_06;
}

/* Retail rebuilds the query a second time (result unused) before reading the
   row selected by the first call; the two helpers below keep that call. */
static inline s16 RefreshedRowItem(MenuQuery *query)
{
    MenuCursor *cursor = field_menu_build_current_query(query);

    field_menu_build_current_query(query);
    return query->rows[cursor->index_04].item_06;
}

static inline s16 RefreshedRowEffect(MenuQuery *query)
{
    MenuCursor *cursor = field_menu_build_current_query(query);

    field_menu_build_current_query(query);
    return query->rows[cursor->index_04].effect_08;
}

void item_use_screen_apply_to_target(void)
{
    s32 target;
    s32 slot;
    s32 valid;
    s32 item;
    s32 current_value;
    s32 effect;
    s32 kind;
    s32 row_effect;
    Character *records = game_progress;
    MenuQuery query;
    MenuCursor *cursor;
    s32 category;
    s32 prior_value;
    MenuConfig *config = &menu_page_records;
    s32 member;
    s32 i;

    cursor = field_menu_root->cursors_24[0];

    switch (config->mode_16C) {
    case 0:
        switch (config->special_35C) {
        case 0:
            kind = 1;
            break;
        case 4:
            kind = 5;
            break;
        default:
            kind = 1;
            break;
        }
        break;
    case 1:
        kind = 0;
        break;
    case 2:
        kind = 4;
        break;
    case 3:
        kind = 3;
        break;
    }

    /* Is the selected row usable on its current target? */
    valid = 0;
    if (CurrentRowEnabled(&query) == 1) {
        switch (CurrentRowTarget(&query)) {
        case 1:
            row_effect = RefreshedRowEffect(&query);
            switch (row_effect) {
            case 31:
            case 32:
                valid = item_use_target_hp_below_max(cursor->index_04);
                break;
            case 48:
            case 49:
                valid = MemberMpBelowMax(cursor->index_04);
                break;
            case 50:
            case 51:
                valid = item_use_target_hp_below_max(cursor->index_04);
                if (valid != 1) {
                    valid = MemberMpBelowMax(cursor->index_04);
                }
                break;
            case 54:
            case 55:
            case 56:
            case 57:
            case 58:
            case 59:
            case 60:
                row_effect = RefreshedRowEffect(&query);
                valid = item_use_stat_below_cap(row_effect, cursor->index_04);
                break;
            }
            break;

        case 2:
            row_effect = RefreshedRowEffect(&query);
            switch (row_effect) {
            case 31:
            case 32:
                for (i = 0; i < menu_screen_table.count_0C; i++) {
                    valid = item_use_target_hp_below_max(i);
                    if (valid == 1) {
                        break;
                    }
                }
                break;
            case 48:
            case 49:
            {
                for (i = 0; i < menu_screen_table.count_0C; i++) {
                    valid = MemberMpBelowMax(i);
                    if (valid == 1) {
                        break;
                    }
                }
                break;
            }
            case 50:
            case 51:
            {
                for (i = 0; i < menu_screen_table.count_0C; i++) {
                    valid = MemberMpBelowMax(i);
                    if (valid == 1) {
                        break;
                    }
                    valid = item_use_target_hp_below_max(i);
                    if (valid == 1) {
                        break;
                    }
                }
                break;
            }
            }
            break;

        case 0xF0:
            row_effect = RefreshedRowEffect(&query);
            switch (row_effect) {
            case 100:
            case 101:
                valid = item_use_target_hp_below_max(cursor->index_04);
                break;
            case 115:
                valid = 1;
                break;
            }
            break;

        case 0:
            valid = 1;
            break;
        }

        item = CurrentRowItem(&query);
    }

    if (valid == 0) {
        field_menu_resolve_resource_slot(3);
        return;
    }

    /* Apply it, then decide which menu sound to play. */
    member = cursor->index_04;
    valid = 0;
    if (member < 4) {
        slot = PartySlot(member);
    } else {
        slot = 6;
    }

    prior_value = *(s16 *)((u8 *)records + 0xC8);
    target = CurrentRowTarget(&query);
    party_use_from_menu(PartySlot(config->member_07C), slot, kind,
                RefreshedRowItem(&query), target);

    current_value = *(s16 *)((u8 *)records + 0xC8);

    if (kind == 0) {
        effect = magic_records[item].effect_15;
    } else {
        category = item_category(item);
        switch (category) {
        case 3:
            effect = item_records[item - 0xF0].effect_12;
            break;
        case 7:
            effect = ship_item_records[item - 0x1E0].effect_12;
            break;
        case 0:
        case 1:
        case 2:
        default:
            effect = -1;
            break;
        }
    }

    switch (effect) {
    case 31:
    case 32:
        switch (CurrentRowTarget(&query)) {
        case 1:
            valid = item_use_target_hp_below_max(cursor->index_04);
            break;
        case 2:
            for (i = 0; i < menu_screen_table.count_0C; i++) {
                valid = item_use_target_hp_below_max(i);
                if (valid == 1) {
                    break;
                }
            }
            break;
        }
        break;

    case 48:
    case 49:
        switch (CurrentRowTarget(&query)) {
        case 1:
            valid = MemberMpBelowMax(cursor->index_04);
            break;
        case 2:
            for (i = 0; i < menu_screen_table.count_0C; i++) {
                valid = MemberMpBelowMax(i);
                if (valid == 1) {
                    break;
                }
            }
            break;
        }
        break;

    case 50:
    case 51:
        switch (CurrentRowTarget(&query)) {
        case 1:
            valid = item_use_target_hp_below_max(cursor->index_04);
            if (valid != 1) {
                valid = MemberMpBelowMax(cursor->index_04);
            }
            break;
        case 2:
            for (i = 0; i < menu_screen_table.count_0C; i++) {
                valid = MemberMpBelowMax(i);
                if (valid == 1) {
                    break;
                }
                valid = item_use_target_hp_below_max(i);
                if (valid == 1) {
                    break;
                }
            }
            break;
        }
        break;

    case 100:
    case 101:
        switch (CurrentRowTarget(&query)) {
        case 0xF0:
            valid = item_use_target_hp_below_max(cursor->index_04);
            break;
        }
        break;

    case 115:
        valid = 1;
        break;

    case 0:
        valid = 1;
        break;

    case 53:
    case 75:
    case 76:
        if (prior_value != current_value && current_value != 32) {
            field_menu_resolve_resource_slot(16);
        } else {
            field_menu_resolve_resource_slot(2);
        }
        return;

    default:
        field_menu_resolve_resource_slot(2);
        return;
    }

    /* Retail narrows the sound id to s16 (extsh at +0x940). */
    field_menu_resolve_resource_slot((s16)(valid == 0 ? 21 : 20));
}

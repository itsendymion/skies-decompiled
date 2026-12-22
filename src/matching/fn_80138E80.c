typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ShipChoiceGridSetSlotAndRowCommand {
    s8 row;
    s8 column;
    s8 slot;
    s8 value;
    s8 row_value;
} ShipChoiceGridSetSlotAndRowCommand;

typedef struct SkillMenu {
    u8 pad_00;
    s8 state_01;
    s8 player_02;
    u8 pad_03[2];
    s8 page_05;
    u8 pad_06;
    s8 selection_07;
    s8 target_08;
    u8 pad_09;
    u8 active_0A;
    u8 pad_0B[5];
    s8 skills_10[6];
    s16 points_16;
    s16 costs_18[4];
} SkillMenu;

typedef struct SkillMenuController {
    u8 pad_00[8];
    u32 flags_08;
} SkillMenuController;

typedef struct SkillDef {
    u8 pad_00[0x14];
    u8 flags_14;
    s8 kind_15;
    u8 pad_16[0x12];
    s8 cost_28;
    u8 pad_29[7];
} SkillDef;

typedef struct Item {
    s16 id;
    s8 count;
    u8 other;
} Item;

extern SkillMenuController *pad_record_table[];
extern SkillDef magic_records[];
extern char *item_category4_help_texts[];
extern char ship_blank_name_text[2];

extern void ship_status_gauge_set_target(s32 value);
extern void ship_battle_list_set_header_cursor(s32 value);
extern void ship_battle_list_set_highlighted_row(s32 value);
extern void ship_battle_list_set_byte_08(s32 value);
extern void ship_battle_list_set_flag_07(s32 value);
extern void ship_battle_list_set_selected_tab(s32 value);
extern void ship_battle_list_set_sprite_mask(s16 value);
extern void ship_battle_list_set_kind(s32 value);
extern void ship_battle_list_set_hidden(s32 value);
extern void ship_name_caption_set_side(s8 flag);
extern void ship_name_caption_set_text(char *text);
extern void ship_name_caption_set_hidden(s32 mode);
extern void ship_rank_panel_set_selection(s8 selection);
extern void ship_grid_panel_set_byte_02(s32 mode);
extern void ship_choice_grid_set_slot_and_row(ShipChoiceGridSetSlotAndRowCommand *command);
extern u8 *ship_party_record(void);
extern s32 ship_command_row_available(s32 slot, s32 column, s32 kind, s32 value, s32 count);
extern s32 ship_party_row_cursor_step(s32 slot, s32 column, s32 kind, s32 value, s32 limit);
extern void ship_command_record_kind5(s32 player, s32 target, s32 skill);
extern void ship_party_grid_cursor_step(SkillMenu *menu);
extern s32 ship_state_map_six(s32 page);
extern s32 ship_skill_collect_learned_sorted(s8 *out, u8 *record, s32 page);
extern void ship_skill_menu_build_rows(s32 player, s32 points, s8 *skills);
extern void ship_command_column_replay(s32 index, s32 count);
extern void sound_effect_play(s32 first, s32 second, s32 third);

static inline u8 *player_record(s32 player)
{
    u8 *record = 0;
    if (player >= 0 && player < 4) {
        record = ship_party_record() + player * 0x1C + 0x1C6;
    }
    return record;
}

static inline s32 party_count(void)
{
    s32 count = 0;
    u8 *party = ship_party_record();
    if (party != 0) {
        for (count = 0; count < 4; count++) {
            if ((s8)party[count] < 0) {
                break;
            }
        }
    }
    return count;
}

static inline s32 first_target(SkillMenu *menu)
{
    s32 count;
    s32 column;
    s32 slot;
    s32 value;

    column = menu->player_02;
    count = party_count();
    for (slot = 0; slot >= 0 && slot < count && ship_command_row_available(slot, column, 5, -1, count) == 0; slot++) {
    }
    value = slot > -1 ? slot : -1;
    value = value < count ? value : count;
    if (value < 0 || value >= count) {
        value = -1;
    }
    return value;
}

static inline s32 search_page(s8 *found, s32 player, s32 start, s32 step)
{
    s32 i;
    s32 count;
    u8 *record;
    s32 page = start;

    for (i = 0; i < 6; i++) {
        count = 0;
        record = player_record(player);
        if (record != 0) {
            count = ship_skill_collect_learned_sorted(found, record, page);
        }
        if (count > 0) {
            break;
        }
        page += step;
        if (page < 0) {
            page = 5;
        }
        if (page > 5) {
            page = 0;
        }
    }
    return page;
}

static inline s32 first_page(s8 *found, s32 player)
{
    return search_page(found, player, 0, 1);
}

static inline void set_page(SkillMenu *menu, s32 page)
{
    menu->page_05 = page;
}

static inline void set_first_page(SkillMenu *menu, s8 *found, s32 player)
{
    set_page(menu, first_page(found, player));
}

static inline void load_skills(SkillMenu *menu)
{
    u8 *record = player_record(menu->player_02);
    if (record != 0) {
        ship_skill_collect_learned_sorted(menu->skills_10, record, menu->page_05);
    }
}

static inline s32 page_mask(s8 *scan, s32 player)
{
    s32 mask = 0;
    u8 *record = player_record(player);
    if (record != 0) {
        s32 kind;
        for (kind = 5; kind >= 0; kind--) {
            mask <<= 1;
            mask |= ship_skill_collect_learned_sorted(scan, record, kind) > 0;
        }
    }
    return mask;
}

static inline s32 valid_slot(s32 slot)
{
    s32 valid = 0;
    if (slot >= 0 && slot < 6) {
        valid = 1;
    }
    return valid;
}

static inline s32 valid_skill(s32 skill)
{
    s32 valid = 0;
    if (skill >= 0 && skill < 0x24) {
        valid = 1;
    }
    return valid;
}

static inline s32 selected_skill(SkillMenu *menu)
{
    s32 slot = menu->selection_07;
    s32 skill = 0x24;
    if (valid_slot(slot)) {
        skill = menu->skills_10[slot];
    }
    return skill;
}

static inline s32 skill_cost(s32 skill)
{
    SkillDef *defs = magic_records;
    s32 cost = 100;
    if (valid_skill(skill)) {
        cost = defs[skill].cost_28;
    }
    return cost;
}

static inline s32 has_field_item(void)
{
    s32 found = 0;
    Item *items = 0;
    u8 *base = ship_party_record();
    s32 i;
    if (base != 0) {
        items = (Item *)(base + 0x14E);
    }
    if (items != 0) {
        for (i = 0; i < 30; i++) {
            if (items[i].id == 0x1FD && items[i].count > 0) {
                found = 1;
                break;
            }
        }
    }
    return found;
}

static inline s32 restricted_kind(s32 kind)
{
    s32 restricted = 0;
    switch (kind) {
    case 0:
    case 0xC:
    case 0x1A:
        restricted = 1;
        break;
    }
    return restricted;
}

static inline s32 skill_usable(s32 skill, s32 item)
{
    SkillDef *defs = magic_records;
    s32 enabled;
    s32 usable;
    usable = 0;
    enabled = 0;
    if (valid_skill(skill)) {
        if (defs[skill].flags_14 & 1) {
            enabled = 1;
        }
    }
    if (enabled) {
        if (item || !restricted_kind(defs[skill].kind_15)) {
            usable = 1;
        }
    }
    return usable;
}

static inline s32 has_selection(SkillMenu *menu)
{
    s32 found = 0;
    if (valid_skill(selected_skill(menu))) {
        found = 1;
    }
    return found;
}

static inline void set_active(SkillMenu *menu, s32 active)
{
    if (menu != 0) {
        menu->active_0A = active;
    }
    ship_name_caption_set_hidden(!active);
}

static inline void show_skill_name(SkillMenu *menu)
{
    char *text = 0;
    if (menu != 0) {
        s32 slot = menu->selection_07;
        s32 flag = slot >= 3;
        if (has_selection(menu)) {
            s32 skill = selected_skill(menu);
            if (valid_skill(skill)) {
                text = item_category4_help_texts[skill];
            }
        }
        if (text == 0) {
            text = ship_blank_name_text;
        }
        ship_name_caption_set_side(flag);
        ship_name_caption_set_text(text);
    }
}

static inline s32 close_pressed(SkillMenu *menu)
{
    s32 closed = 0;
    if (pad_record_table[0]->flags_08 & 0xF0F) {
        set_active(menu, 0);
        sound_effect_play(0xF, 1, 7);
        closed = 1;
    }
    return closed;
}

static inline void show_list(SkillMenu *menu, s8 *scan)
{
    s32 points;
    s32 selection;
    s32 page;
    s32 player;
    selection = menu->selection_07;
    page = menu->page_05;
    player = menu->player_02;
    points = menu->points_16;
    ship_battle_list_set_kind(0);
    ship_battle_list_set_flag_07(1);
    ship_battle_list_set_byte_08(0);
    ship_battle_list_set_highlighted_row(selection);
    ship_battle_list_set_sprite_mask(page_mask(scan, player));
    ship_battle_list_set_selected_tab(page);
    ship_battle_list_set_header_cursor(1);
    ship_skill_menu_build_rows(player, points, menu->skills_10);
}

static inline void use_skill(SkillMenu *menu, s32 skill)
{
    s32 item = has_field_item();
    if (!skill_usable(skill, item)) {
        sound_effect_play(0xF, 1, 3);
    } else {
        ship_command_record_kind5(menu->player_02, menu->target_08, skill);
        ship_rank_panel_set_selection(-1);
        ship_grid_panel_set_byte_02(1);
        sound_effect_play(0xF, 1, 2);
        menu->state_01 = 6;
    }
}

static inline void set_first_target(SkillMenu *menu)
{
    menu->target_08 = first_target(menu);
}

s32 ship_command_menu_skill(SkillMenu *menu)
{
    s32 result;
    s8 scan[6];
    s8 found[6];
    ShipChoiceGridSetSlotAndRowCommand clear_first;
    ShipChoiceGridSetSlotAndRowCommand clear_last;

    result = 0;
    switch (menu->state_01) {
    case 0:
        set_first_page(menu, found, menu->player_02);
        menu->state_01 = 1;
    case 1: {
        load_skills(menu);
        show_list(menu, scan);
        ship_battle_list_set_hidden(0);
        ship_rank_panel_set_selection(-1);
        set_active(menu, 0);
        menu->state_01 = 2;
    }
    case 2: {
        u32 flags;

        ship_party_grid_cursor_step(menu);
        flags = pad_record_table[0]->flags_08;
        if (flags & 0x200) {
            ship_battle_list_set_hidden(1);
            set_active(menu, 0);
            sound_effect_play(0xF, 1, 7);
            result = 1;
        } else if (flags & 0x100) {
            s32 skill = selected_skill(menu);
            s32 cost = skill_cost(skill);
            if (!skill_usable(skill, has_field_item()) || menu->points_16 < cost) {
                sound_effect_play(0xF, 1, 3);
            } else {
                ship_status_gauge_set_target(menu->points_16 - cost);
                ship_grid_panel_set_byte_02(0);
                menu->state_01 = 4;
                set_active(menu, 0);
                sound_effect_play(0xF, 1, 2);
            }
        } else if (flags & 0x400) {
            if (has_selection(menu)) {
                show_skill_name(menu);
                set_active(menu, 1);
                sound_effect_play(0xF, 1, 6);
                menu->state_01 = 3;
            }
        }
        break;
    }
    case 3:
        if (close_pressed(menu)) {
            menu->state_01 = 2;
        }
        break;
    case 4:
        set_first_target(menu);
        menu->state_01 = 5;
    case 5: {
        u32 flags;

        menu->target_08 = ship_party_row_cursor_step(menu->target_08, menu->player_02, 5, -1,
                                      ship_state_map_six(menu->page_05));
        flags = pad_record_table[0]->flags_08;
        if (flags & 0x200) {
            s32 count;
            u8 *party;

            ship_status_gauge_set_target(menu->points_16);
            count = 0;
            party = ship_party_record();
            if (party != 0) {
                for (count = 0; count < 4; count++) {
                    if ((s8)party[count] < 0) {
                        break;
                    }
                }
            }
            if (menu != 0) {
                s32 selected;
                s32 column;

                column = menu->player_02;
                selected = menu->target_08;
                clear_first.row = selected;
                clear_first.column = column;
                clear_first.slot = 1;
                clear_first.row_value = -1;
                clear_first.value = -1;
                ship_choice_grid_set_slot_and_row(&clear_first);
                clear_last.row = selected;
                clear_last.column = column;
                clear_last.slot = 3;
                clear_last.row_value = -1;
                clear_last.value = -1;
                ship_choice_grid_set_slot_and_row(&clear_last);
                ship_command_column_replay(menu->player_02, count);
                set_active(menu, 0);
            }
            ship_rank_panel_set_selection(-1);
            ship_grid_panel_set_byte_02(1);
            sound_effect_play(0xF, 1, 7);
            menu->state_01 = 1;
        } else if (flags & 0x100) {
            s32 skill = selected_skill(menu);
            use_skill(menu, skill);
        }
        break;
    }
    case 6: {
        s32 cost;

        ship_battle_list_set_hidden(1);
        cost = skill_cost(selected_skill(menu));
        if (menu != 0 && cost > 0 && cost != 100) {
            menu->points_16 -= cost;
            menu->costs_18[menu->player_02] = cost;
            ship_status_gauge_set_target(menu->points_16);
        }
        set_active(menu, 0);
        result = 2;
        break;
    }
    }
    return result;
}

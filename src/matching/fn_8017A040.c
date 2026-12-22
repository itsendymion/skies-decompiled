typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SettingsScreenRunPhasesOwner {
    u8 pad_00[0x24];
    u8 **slot_24;
} SettingsScreenRunPhasesOwner;

typedef struct SettingsScreenRunPhasesInitialEntry {
    u8 pad_00[0x10];
    void *value_10;
} SettingsScreenRunPhasesInitialEntry;

extern u8 *menu_screen_table[];
extern SettingsScreenRunPhasesInitialEntry settings_options[];
extern void (*settings_option_apply[])(void);
extern SettingsScreenRunPhasesOwner *field_menu_root;
extern u32 field_menu_screen;
extern void *menu_pad_index;
extern void *field_menu_sprites3;

extern const float lbl_8034B000;
extern const float lbl_8034B004;
extern const float lbl_8034B008;
extern const float lbl_8034B00C;

extern void field_menu_set_help_text(void *value);
extern void settings_refresh_option_bytes(void);
extern void field_menu_release_node_boxes_and_modes(void);
extern int field_menu_any_node_box_busy(void);
extern int menu_input_fires(void *manager, int value);
extern void field_menu_release_node_boxes(void);
extern int settings_screen_step_cursor(void);
extern void *sprite_file_find_group(void *table, int index);
extern void field_sprite_group_queue(const void *source, int value,
                        float first, float second, float third);
extern void settings_screen_publish_endpoints(void);
extern void settings_screen_place_records(void);
extern void settings_screen_publish_reverse_endpoints(void);
extern void settings_screen_refresh_options(void);
extern void field_menu_select_screen_record(int value);
extern void field_menu_apply_sound_mode(void);

int settings_screen_run_phases(void)
{
    u8 *state;
    u8 *global;
    u32 table_index;
    u32 phase;

    state = field_menu_root->slot_24[0];
    table_index = *(u32 *)(state + 4);
    field_menu_set_help_text(settings_options[table_index].value_10);

    global = (u8 *)menu_screen_table;
    phase = *(u32 *)(global + 0x33C);

    switch (phase) {
    case 0:
        settings_refresh_option_bytes();
        field_menu_release_node_boxes_and_modes();
        *(u32 *)(*(u8 **)(menu_screen_table[0x21] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table[0x95] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table[0x96] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table[0x97] + 0x24)) = 1;
        *(u32 *)(*(u8 **)(menu_screen_table[0x64] + 0x24)) = 1;
        settings_screen_place_records();
        settings_screen_publish_reverse_endpoints();
        settings_screen_refresh_options();
        *(u32 *)(global + 0x33C) = 2;
        break;
    case 2:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)(global + 0x33C) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)(global + 0x33C) = 3;
        }
        break;
    case 3:
    {
        int result;
        u8 *state3;
        u8 *payload;
        u8 *resource;
        float value;

        result = settings_screen_step_cursor();
        state3 = *(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24));
        payload = *(u8 **)(menu_screen_table[
            *(u32 *)(state3 + 4) + 0x95] + 0x24);
        value = lbl_8034B000 + *(float *)(payload + 0x74);
        resource = (u8 *)sprite_file_find_group(field_menu_sprites3, 0x49);
        *(float *)(resource + 0x14) =
            (lbl_8034B004 + *(float *)(payload + 0x2C)) +
            (float)(*(int *)(state3 + 0x44) * 0x70);
        *(float *)(resource + 0x18) =
            lbl_8034B008 + *(float *)(payload + 0x30);
        field_sprite_group_queue(resource, 2, value,
                    lbl_8034B00C,
                    *(float *)(*(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24)) +
                               0x74));

        switch (result) {
        case -1:
            *(u32 *)(global + 0x33C) = 24;
            break;
        case 1:
            *(u32 *)(global + 0x33C) = 12;
            break;
        }
        break;
    }
    case 12:
    {
        u8 *payload;
        u8 *state12;
        u8 *resource;
        float value;

        state12 = *(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24));
        payload = *(u8 **)(menu_screen_table[
            *(u32 *)(state12 + 4) + 0x95] + 0x24);
        value = lbl_8034B000 + *(float *)(payload + 0x74);
        resource = (u8 *)sprite_file_find_group(field_menu_sprites3, 0x49);
        *(float *)(resource + 0x14) =
            (lbl_8034B004 + *(float *)(payload + 0x2C)) +
            (float)(*(int *)(state12 + 0x44) * 0x70);
        *(float *)(resource + 0x18) =
            lbl_8034B008 + *(float *)(payload + 0x30);
        field_sprite_group_queue(resource, 2, value,
                    lbl_8034B00C,
                    *(float *)(*(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24)) +
                               0x74));
        *(u32 *)(global + 0x33C) = 18;
        break;
    }
    case 18:
    {
        u8 *payload;
        u8 *state18;
        u8 *resource;
        float value;

        state18 = *(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24));
        payload = *(u8 **)(menu_screen_table[
            *(u32 *)(state18 + 4) + 0x95] + 0x24);
        value = lbl_8034B000 + *(float *)(payload + 0x74);
        resource = (u8 *)sprite_file_find_group(field_menu_sprites3, 0x49);
        *(float *)(resource + 0x14) =
            (lbl_8034B004 + *(float *)(payload + 0x2C)) +
            (float)(*(int *)(state18 + 0x44) * 0x70);
        *(float *)(resource + 0x18) =
            lbl_8034B008 + *(float *)(payload + 0x30);
        field_sprite_group_queue(resource, 2, value,
                    lbl_8034B00C,
                    *(float *)(*(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24)) +
                               0x74));

        if (field_menu_any_node_box_busy() == 0) {
            state18 = *(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24));
            settings_option_apply[*(u32 *)(state18 + 4)]();
            settings_refresh_option_bytes();
            *(u32 *)(global + 0x33C) = 3;
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            state18 = *(u8 **)(*(u8 **)((u8 *)field_menu_root + 0x24));
            settings_option_apply[*(u32 *)(state18 + 4)]();
            settings_refresh_option_bytes();
            *(u32 *)(global + 0x33C) = 3;
        }
        break;
    }
    case 24:
        settings_screen_publish_endpoints();
        *(u32 *)(global + 0x33C) = 19;
        break;
    case 19:
        if (field_menu_any_node_box_busy() == 0) {
            *(u32 *)((u8 *)menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
            field_menu_apply_sound_mode();
        } else if (menu_input_fires(menu_pad_index, 2) != 0 ||
                   menu_input_fires(menu_pad_index, 1) != 0) {
            field_menu_release_node_boxes();
            *(u32 *)((u8 *)menu_screen_table + 0x2FC) = 0;
            field_menu_screen = 2;
            field_menu_select_screen_record(2);
            field_menu_apply_sound_mode();
        }
        break;
    }

    return 0;
}

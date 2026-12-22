typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;

extern s32 reset_in_progress;
extern u8 *field_menu_root;
extern void *field_menu_opener;
extern void *task_layer2;
extern s32 field_menu_screen;
extern u8 game_progress[];

extern void *task_create_after_parent(void *arg0, void (*arg1)(u8 *));
extern void *arena_allocate_tracked(s32 size);
extern void field_menu_root_task(u8 *task);
extern void field_menu_select_screen_record(s32 arg0);
extern void field_menu_fill_party_descriptor(void);
extern void field_menu_clear_page_records(void);
extern void field_menu_build_node_set(void);
extern void menu_input_repeat_reset(void);
extern void field_menu_active_state(void);
extern void field_menu_request_close_nodes(void);

void field_menu_screen_task(u8 *task) {
    u8 state;

    if (reset_in_progress != 0) {
        task[0x19] = 0xff;
    }

    state = task[0x19];
    switch (state) {
    case 0:
    case 0xfe: {
        u8 *entry;
        s32 i;

        field_menu_root = task_create_after_parent(field_menu_opener, field_menu_root_task);
        *(void **)(field_menu_root + 0x24) = arena_allocate_tracked(4);
        task[0x19] = 1;

        entry = game_progress;
        for (i = 0; i < 6; i++) {
            if ((s8)entry[0xD] > (s8)entry[0xE]) {
                entry[0xD] = entry[0xE];
            }
            entry += 0x5c;
        }
        break;
    }
    case 1:
        field_menu_screen = 1;
        field_menu_select_screen_record(1);
        field_menu_fill_party_descriptor();
        field_menu_clear_page_records();
        field_menu_build_node_set();
        menu_input_repeat_reset();
        task[0x19] = 2;
        break;
    case 2:
        field_menu_active_state();
        break;
    case 3: {
        u8 *cursor;

        field_menu_request_close_nodes();
        if ((cursor = field_menu_root) != 0) {
            do {
                cursor[0x19] = 0xff;
                cursor = *(u8 **)(cursor + 4);
            } while (cursor != (u8 *)task_layer2);
        }
        task[0x19] = 0xff;
        break;
    }
    case 0xff:
        task[0x18] |= 0x40;
        break;
    }
}

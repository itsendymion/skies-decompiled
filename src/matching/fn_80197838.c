typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNode6167Node {
    u8 pad_0[0x24];
    u8 *payload;
} FieldMenuCreateNode6167Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];

extern void item_panel_run_type_66_node(void);
extern void status_panel_list_cursor_callback(void);
extern void command_row_list_cursor_callback(void);
extern void item_panel_setup_one_group_state(void *arg0);
extern void ship_status_setup_one_group_state(void *arg0);
extern void command_list_setup_one_layer_state(void *arg0);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNode6167Node *task_set_task(void *arg0, void (*arg1)(void));

void field_menu_create_node_61_67(s8 kind) {
    FieldMenuCreateNode6167Node *node;
    u8 *payload;
    u8 *global;
    u8 *inner;

    global = menu_screen_table;
    if (kind == 0x66) {
        node = task_set_task(field_menu_root, item_panel_run_type_66_node);
    } else if (kind == 0x67) {
        node = task_set_task(field_menu_root, status_panel_list_cursor_callback);
    } else {
        node = task_set_task(field_menu_root, command_row_list_cursor_callback);
    }
    node->payload = arena_allocate_tracked(0xC0);
    payload = node->payload;
    *(s32 *)(payload + 0x00) = 0;
    *(s32 *)(payload + 0xBC) = 0;

    inner = node->payload + 0x74;
    if (kind == 0x66) {
        item_panel_setup_one_group_state(inner);
    } else if (kind == 0x67) {
        ship_status_setup_one_group_state(inner);
    } else {
        command_list_setup_one_layer_state(inner);
    }

    *(f32 *)(payload + 0x14) = 0.0f;
    *(f32 *)(payload + 0x18) = 0.0f;
    *(f32 *)(payload + 0x0C) = 0.0f;
    *(f32 *)(payload + 0x10) = 0.0f;
    *(f32 *)(payload + 0x2C) = 0.0f;
    *(f32 *)(payload + 0x30) = 0.0f;
    *(f32 *)(payload + 0x34) = 0.0f;
    *(f32 *)(payload + 0x38) = 0.0f;
    *(f32 *)(payload + 0x1C) = 0.0f;
    *(f32 *)(payload + 0x20) = 0.0f;
    *(f32 *)(payload + 0x24) = 0.0f;
    *(f32 *)(payload + 0x28) = 0.0f;
    *(u16 *)(payload + 0x4A) = 0;
    *(u16 *)(payload + 0x4E) = 0;
    *(u16 *)(payload + 0x4C) = 0;
    *(u8 *)(payload + 0x48) = 0;
    *(f32 *)(payload + 0x3C) = 1.0f;
    *(f32 *)(payload + 0x40) = 1.0f;
    *(s32 *)(payload + 0x44) = 0;
    *(u8 *)(payload + 0x49) = 0;

    ((FieldMenuCreateNode6167Node **)(global + 0x10))[kind] = node;
    ((s32 *)node->payload)[1] = kind;
}

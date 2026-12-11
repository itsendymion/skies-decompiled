typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes6c77Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes6c77Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B508;
extern void status_equipment_panel_run(void);
extern void status_equipment_node_init(void *inner, s32 kind, s32 value);
extern void ship_status_setup_state_by_mode(void *state, s32 kind);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes6c77Node *task_set_task(void *owner, void (*callback)(void));

/* Creates the twelve choice-panel nodes (callback status_equipment_panel_run) in slots
 * 0x6C..0x77, one panel kind per index.
 */
void field_menu_create_nodes_6c_77(void) {
    FieldMenuCreateNodes6c77Node *node;
    u8 *payload;
    u8 *state;
    u8 *inner;
    s32 i;
    for (i = 0; i < 12; i++) {
        node = task_set_task(field_menu_root, status_equipment_panel_run);
        node->payload = arena_allocate_tracked(0xC0);
        *(s32 *)(node->payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(node->payload + 0xBC) = inner;
        state = node->payload + 0x74;
        switch (i) {
        case 0:
        case 2:
            status_equipment_node_init(inner, 1, -1);
            ship_status_setup_state_by_mode(state, 3);
            break;
        case 1:
        case 3:
            status_equipment_node_init(inner, 2, -1);
            ship_status_setup_state_by_mode(state, 4);
            break;
        case 4:
        case 5:
            status_equipment_node_init(inner, 7, -1);
            ship_status_setup_state_by_mode(state, 7);
            break;
        case 6:
        case 7:
            status_equipment_node_init(inner, 8, -1);
            ship_status_setup_state_by_mode(state, 8);
            break;
        case 8:
            status_equipment_node_init(inner, 9, -1);
            ship_status_setup_state_by_mode(state, 9);
            break;
        case 9:
            status_equipment_node_init(inner, 10, -1);
            ship_status_setup_state_by_mode(state, 10);
            break;
        case 10:
            status_equipment_node_init(inner, 13, -1);
            ship_status_setup_state_by_mode(state, 13);
            break;
        case 11:
            status_equipment_node_init(inner, 14, -1);
            ship_status_setup_state_by_mode(state, 14);
            break;
        }
        payload = node->payload;
        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        *(f32 *)(payload + 0x18) = lbl_8034B508;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = lbl_8034B508;
        *(f32 *)(payload + 0x2C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x30) = lbl_8034B4A0;
        *(f32 *)(payload + 0x34) = lbl_8034B4A0;
        *(f32 *)(payload + 0x38) = lbl_8034B4A0;
        *(f32 *)(payload + 0x1C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x20) = lbl_8034B4A0;
        *(f32 *)(payload + 0x24) = lbl_8034B4A0;
        *(f32 *)(payload + 0x28) = lbl_8034B4A0;
        *(u16 *)(payload + 0x4A) = 0;
        *(u16 *)(payload + 0x4E) = 0;
        *(u16 *)(payload + 0x4C) = 0;
        *(u8 *)(payload + 0x48) = 0;
        *(f32 *)(payload + 0x3C) = lbl_8034B484;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;
        /* slot 0x6C + i, recorded as the payload id */
        *(FieldMenuCreateNodes6c77Node **)(menu_screen_table + 0x1C0 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x6C;
    }
}

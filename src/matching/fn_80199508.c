typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes7a81Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes7a81Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B508;
extern const f32 lbl_8034B51C;

extern void status_equipment_panel_run(void);
extern void status_equipment_node_init(void *arg0, s32 arg1, s32 arg2);
extern void ship_status_setup_state_by_mode(void *arg0, s32 arg1);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes7a81Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_7a_81(void) {
    s32 i;
    FieldMenuCreateNodes7a81Node *node;
    u8 *payload;
    u8 *inner;

    for (i = 0; i < 8; i++) {
        node = task_set_task(field_menu_root, status_equipment_panel_run);
        node->payload = arena_allocate_tracked(0xC0);
        *(s32 *)(node->payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(node->payload + 0xBC) = inner;
        status_equipment_node_init(inner, 5, (s8)i);
        ship_status_setup_state_by_mode(node->payload + 0x74, 5);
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
        *(u8 *)(payload + 0x48) = 1;
        *(f32 *)(payload + 0x3C) = lbl_8034B51C;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;

        *(FieldMenuCreateNodes7a81Node **)(menu_screen_table + 0x1F8 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x7A;
    }
}

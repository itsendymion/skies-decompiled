typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes8386Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes8386Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B51C;

extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes8386Node *task_set_task(void *owner, void (*callback)(void));

extern void status_equipment_panel_run(void);
extern void status_equipment_node_init(void *, int, int);
extern void ship_status_setup_state_by_mode(void *, unsigned int);
extern void label_node_callback(void);
extern void label_node_setup_style(void *, int);

void field_menu_create_nodes_83_86(void) {
    s32 *inner;
    s32 i;
    u8 *base;
    u8 *payload;
    FieldMenuCreateNodes8386Node *node;

    base = menu_screen_table;
    for (i = 0; i < 2; i++) {
        node = task_set_task(field_menu_root, status_equipment_panel_run);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(s32 **)(payload + 0xBC) = inner;
        status_equipment_node_init(inner, (s8)(i + 15), -1);
        ship_status_setup_state_by_mode(node->payload + 0x74, i + 15);

        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        *(f32 *)(payload + 0x18) = lbl_8034B4A0;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = lbl_8034B4A0;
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

        *(FieldMenuCreateNodes8386Node **)(base + 0x21C + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x83;
    }

    for (i = 0; i < 2; i++) {
        s32 *second_inner;

        node = task_set_task(field_menu_root, label_node_callback);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        *(s32 **)(payload + 0xBC) = second_inner = arena_allocate_tracked(0x1C);
        second_inner[0] = 0;
        second_inner[2] = 0;
        second_inner[1] = 0;
        second_inner[3] = -1;
        *((u8 *)second_inner + 0x14) = i;
        second_inner[6] = 1;
        second_inner[4] = i;
        label_node_setup_style(payload + 0x74, 1);

        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        *(f32 *)(payload + 0x18) = lbl_8034B4A0;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = lbl_8034B4A0;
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

        *(FieldMenuCreateNodes8386Node **)(base + 0x224 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x85;
    }
}

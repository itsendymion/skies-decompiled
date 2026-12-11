typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes6869Node {
    u8 pad_0[0x24];
    u8 *payload;
} FieldMenuCreateNodes6869Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;

extern void status_panel_node_task(void);
extern void status_panel_fill_member_record(void *arg0, s8 arg1, s8 arg2, s8 arg3, s8 arg4);
extern void status_panel_setup_seven_slot_state(void *arg0, f32 arg1);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes6869Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_68_69(s32 arg0) {
    s32 i;
    FieldMenuCreateNodes6869Node *node;
    u8 *payload;
    u8 *inner;

    for (i = 0; i < 2; i++) {
        node = task_set_task(field_menu_root, status_panel_node_task);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0xB4);
        *(u8 **)(payload + 0xBC) = inner;
        status_panel_fill_member_record(inner, arg0, 0, 0, (s8)(i + 2));
        status_panel_setup_seven_slot_state(payload, lbl_8034B4A0);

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
        *(u8 *)(payload + 0x48) = 0;
        *(f32 *)(payload + 0x3C) = lbl_8034B484;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;

        *(FieldMenuCreateNodes6869Node **)(menu_screen_table + 0x1B0 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x68;
    }
}

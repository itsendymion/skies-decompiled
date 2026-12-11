typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNode5fNode {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNode5fNode;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B504;

extern void command_row_marker_node_task(void);
extern void command_row_bind_selection_record(void *arg0, void *arg1);
extern void command_row_setup_marker_state(void *arg0);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNode5fNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_node_5f(void) {
    FieldMenuCreateNode5fNode *node;
    u8 *payload;
    u8 *inner;

    node = task_set_task(field_menu_root, command_row_marker_node_task);
    node->payload = arena_allocate_tracked(0xC0);
    payload = node->payload;
    *(s32 *)(payload + 0x00) = 0;
    inner = arena_allocate_tracked(0x08);
    *(u8 **)(payload + 0xBC) = inner;
    command_row_bind_selection_record(inner, *(void **)(*(u8 **)(field_menu_root + 0x24)));
    command_row_setup_marker_state(payload + 0x74);

    *(f32 *)(payload + 0x14) = lbl_8034B4A0;
    *(f32 *)(payload + 0x18) = lbl_8034B504;
    *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
    *(f32 *)(payload + 0x10) = lbl_8034B504;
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

    *(FieldMenuCreateNode5fNode **)(menu_screen_table + 0x18C) = node;
    *(s32 *)(node->payload + 0x04) = 0x5F;
}

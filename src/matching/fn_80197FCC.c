typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes9194Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes9194Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B518;
extern const f32 lbl_8034B51C;

extern void option_row_node_task(void);
extern void option_row_node_set_index(s32 *arg0, s8 arg1);
extern void option_row_setup_two_layer_state(void *arg0, s8 arg1);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes9194Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_91_94(void) {
    s32 i;
    FieldMenuCreateNodes9194Node *node;
    u8 *payload;
    u8 *inner;

    for (i = 0; i < 4; i++) {
        node = task_set_task(field_menu_root, option_row_node_task);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x04);
        *(u8 **)(payload + 0xBC) = inner;
        option_row_node_set_index((s32 *)inner, (s8)i);
        option_row_setup_two_layer_state(node->payload + 0x74, (s8)i);

        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        *(f32 *)(payload + 0x18) = lbl_8034B518;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = lbl_8034B518;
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

        *(FieldMenuCreateNodes9194Node **)(menu_screen_table + 0x254 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x91;
    }
}

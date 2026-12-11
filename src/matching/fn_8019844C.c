typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes87888d90Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes87888d90Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B518;
extern const f32 lbl_8034B51C;

extern void mode_label_node_init(void *arg0, s32 arg1, s32 arg2, f32 arg3);
extern void mode_label_node_task(void);
extern void party_panel_setup_state_by_variant(void *arg0, s8 arg1, f32 arg2);
extern void panel_label_node_run(void);
extern void panel_label_node_set_word2(s32 *arg0, s32 arg1);
extern void panel_label_node_set_index(s32 *arg0, s32 arg1);
extern void panel_label_node_set_word1(s32 *arg0, s32 arg1);
extern void menu_node_install_state_channels(void *arg0);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes87888d90Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_87_88_8d_90(void) {
    s32 *inner;
    s32 i;
    s32 variant;
    s32 type;
    u8 *base;
    u8 *payload;
    FieldMenuCreateNodes87888d90Node *node;

    base = menu_screen_table;
    for (i = 0; i < 2; i++) {
        if (i == 0) {
            variant = 0x0C;
            type = 0x87;
        } else {
            variant = 0x0D;
            type = 0x88;
        }

        node = task_set_task(field_menu_root, mode_label_node_task);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x08);
        *(s32 **)(payload + 0xBC) = inner;
        mode_label_node_init(inner, 1, (s8)variant, lbl_8034B484);
        party_panel_setup_state_by_variant(node->payload + 0x74, (s8)variant, lbl_8034B484);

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

        *(FieldMenuCreateNodes87888d90Node **)(base + (type << 2) + 0x10) = node;
        *(s32 *)(node->payload + 0x04) = type;
    }

    for (i = 0; i < 4; i++) {
        s32 *second_inner;

        node = task_set_task(field_menu_root, panel_label_node_run);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        *(s32 **)(payload + 0xBC) = second_inner = arena_allocate_tracked(0x0C);
        panel_label_node_set_word1(second_inner, 0);
        panel_label_node_set_index(second_inner, i);
        panel_label_node_set_word2(second_inner, 0);
        menu_node_install_state_channels(node->payload + 0x74);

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

        *(FieldMenuCreateNodes87888d90Node **)(base + 0x244 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x8D;
    }
}

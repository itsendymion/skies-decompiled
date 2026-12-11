typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes898c979aNode {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes898c979aNode;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B518;
extern const f32 lbl_8034B51C;

extern void mode_label_node_init(void *arg0, s32 arg1, s32 arg2, f32 arg3);
extern void mode_label_node_task(void);
extern void party_panel_setup_state_by_variant(void *arg0, s8 arg1, f32 arg2);
extern void sequence_panel_node_set_words(void *arg0, s32 arg1, s32 arg2);
extern void sequence_panel_gauge_node_task(void);
extern void sequence_panel_setup_gauge_state(void *arg0);
extern void sequence_panel_init_header(void *arg0, s32 arg1);
extern void sequence_panel_run_node(void);
extern void sequence_panel_setup_state_by_mode(void *arg0, s32 arg1);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes898c979aNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_89_8c_97_9a(void) {
    s32 i;
    s32 variant;
    s32 type;
    FieldMenuCreateNodes898c979aNode *node;
    u8 *payload;
    u8 *inner;
    u8 *base;

    base = menu_screen_table;
    for (i = 0; i < 4; i++) {
        switch (i) {
        case 0:
            variant = 0x0E;
            type = 0x89;
            break;
        case 1:
            variant = 0x0F;
            type = 0x8A;
            break;
        case 2:
            variant = 0x10;
            type = 0x8B;
            break;
        case 3:
        default:
            variant = 0x11;
            type = 0x8C;
            break;
        }

        node = task_set_task(field_menu_root, mode_label_node_task);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x08);
        *(u8 **)(payload + 0xBC) = inner;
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

        *(FieldMenuCreateNodes898c979aNode **)(base + (type << 2) + 0x10) = node;
        *(s32 *)(node->payload + 0x04) = type;
    }

    node = task_set_task(field_menu_root, sequence_panel_gauge_node_task);
    node->payload = arena_allocate_tracked(0xC0);
    payload = node->payload;
    *(s32 *)(payload + 0x00) = 0;
    inner = arena_allocate_tracked(0x08);
    *(u8 **)(payload + 0xBC) = inner;
    sequence_panel_node_set_words(inner, 0, 0);
    sequence_panel_setup_gauge_state(node->payload + 0x74);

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
    *(u8 *)(payload + 0x48) = 0;
    *(f32 *)(payload + 0x3C) = lbl_8034B484;
    *(f32 *)(payload + 0x40) = lbl_8034B484;
    *(s32 *)(payload + 0x44) = 0;
    *(u8 *)(payload + 0x49) = 0;

    *(FieldMenuCreateNodes898c979aNode **)(base + 0x26C) = node;
    *(s32 *)(node->payload + 0x04) = 0x97;

    for (i = 0; i < 3; i++) {
        node = task_set_task(field_menu_root, sequence_panel_run_node);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(payload + 0xBC) = inner;
        sequence_panel_init_header(inner, i);
        sequence_panel_setup_state_by_mode(node->payload + 0x74, i);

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
        *(u8 *)(payload + 0x48) = 0;
        *(f32 *)(payload + 0x3C) = lbl_8034B484;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;

        *(FieldMenuCreateNodes898c979aNode **)(base + 0x270 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x98;
    }
}

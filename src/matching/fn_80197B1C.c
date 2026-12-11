typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes484eNode {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes484eNode;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B498;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B50C;
extern const f32 lbl_8034B514;

extern void command_list_node_callback(void);
extern void command_list_setup_two_entry_state_variant(void *context, void *state, f32 value,
                        s8 source_variant, s8 layout_variant);
extern void command_list_setup_two_layer_state(void *state, f32 value);
extern void command_list_setup_two_entry_state(void *context, void *state, f32 value,
                        s8 layout_variant);
extern void command_list_entry_init(void *descriptor, s8 byte02, s8 byte01,
                        s8 byte00, s8 variant);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes484eNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_48_4e(s32 arg0) {
    s32 i;
    FieldMenuCreateNodes484eNode *node;
    u8 *payload;
    u8 *inner;
    u8 *state;

    for (i = 0; i < 7; i++) {
        node = task_set_task(field_menu_root, command_list_node_callback);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x64);
        *(u8 **)(payload + 0xBC) = inner;
        command_list_entry_init(inner, arg0, (s8)(i - 1), 2, 0);
        state = node->payload + 0x74;
        if (i == 0) {
            command_list_setup_two_layer_state(state, lbl_8034B4A0);
        } else if (i == 1) {
            command_list_setup_two_entry_state_variant(inner, state, lbl_8034B514, arg0,
                        (s8)(i - 1));
        } else {
            command_list_setup_two_entry_state(inner, state, lbl_8034B514, (s8)(i - 1));
        }

        *(f32 *)(payload + 0x14) = lbl_8034B50C;
        *(f32 *)(payload + 0x18) = lbl_8034B498;
        *(f32 *)(payload + 0x0C) = lbl_8034B50C;
        *(f32 *)(payload + 0x10) = lbl_8034B498;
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

        *(FieldMenuCreateNodes484eNode **)(menu_screen_table + 0x130 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x48;
    }
}

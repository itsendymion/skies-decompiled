typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes4f55Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes4f55Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B498;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B50C;
extern const f32 lbl_8034B514;

extern void command_list_node_callback(void);
extern void command_list_setup_one_entry_state(void *unused, void *state, s8 unused2, f32 value);
extern void command_list_setup_two_layer_state(void *state, f32 value);
extern void command_list_entry_init(void *descriptor, s8 byte02, s8 byte01,
                        s8 byte00, s8 variant);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes4f55Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_4f_55(s32 arg0) {
    s32 i;
    FieldMenuCreateNodes4f55Node *node;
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
        command_list_entry_init(inner, (s8)i, (s8)(i - 1), 4, 0);
        state = node->payload + 0x74;
        if (i == 0) {
            command_list_setup_two_layer_state(state, lbl_8034B4A0);
        } else {
            command_list_setup_one_entry_state(inner, state, (s8)(i - 1), lbl_8034B514);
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

        *(FieldMenuCreateNodes4f55Node **)(menu_screen_table + 0x14C + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x4F;
    }
    (void)arg0;
}

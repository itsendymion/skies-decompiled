typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes5d5eNode {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes5d5eNode;

typedef struct FieldMenuCreateNodes5d5eDescriptor {
    s32 field_0;
    s32 field_4;
    u8 field_8;
    u8 pad_9[0x77];
} FieldMenuCreateNodes5d5eDescriptor;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;

extern void item_panel_run_node(void);
extern void menu_output_record_init(void *output, u8 value, s8 index, u8 active,
                        f32 amount);
extern void command_row_setup_three_layer_state(void *state, f32 value);
extern void command_row_setup_two_layer_state(void *state);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);
extern void inventory_query_equipment(FieldMenuCreateNodes5d5eDescriptor *descriptor);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes5d5eNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_5d_5e(s32 arg0) {
    s32 i;
    FieldMenuCreateNodes5d5eNode *node;
    u8 *payload;
    u8 *state;
    u8 *inner;
    FieldMenuCreateNodes5d5eDescriptor descriptor;

    for (i = 0; i < 2; i++) {
        node = task_set_task(field_menu_root, item_panel_run_node);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(payload + 0xBC) = inner;
        state = payload + 0x74;

        descriptor.field_0 = (s8)arg0;
        descriptor.field_4 = 1;
        descriptor.field_8 = 0;
        inventory_query_equipment(&descriptor);

        if (i == 0) {
            command_row_setup_three_layer_state(state, lbl_8034B484);
            field_menu_fill_stat_row(3, *(s16 *)((u8 *)&descriptor + 0x16), 1);
            menu_output_record_init(inner, 0, 3, 1, lbl_8034B484);
        } else {
            command_row_setup_two_layer_state(state);
            field_menu_fill_stat_row(4, *(s16 *)((u8 *)&descriptor + 0x16), 1);
            menu_output_record_init(inner, 0, 4, 1, lbl_8034B484);
        }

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

        *(FieldMenuCreateNodes5d5eNode **)(menu_screen_table + 0x184 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x5D;
    }
}

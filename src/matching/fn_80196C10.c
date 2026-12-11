typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes9596Node {
    u8 pad_0[0x24];
    u8 *payload;
} FieldMenuCreateNodes9596Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern u8 game_progress[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B4FC;
extern const f32 lbl_8034B500;

extern void label_node_callback(void);
extern void item_panel_run_node(void);
extern void label_node_setup_style(void *arg0, s32 arg1);
extern void command_row_setup_three_layer_state(void *state, f32 value);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);
extern void menu_output_record_init(void *output, s8 value, s8 index, s8 active, f32 amount);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes9596Node *task_set_task(void *owner, void (*callback)(void));

/* Creates two task nodes (callbacks label_node_callback / item_panel_run_node, ids 0x95 / 0x96) and publishes them in the
 * menu_screen_table node table slots 0x99/0x9A. Retail loads the table base in the
 * prologue (kept by -opt nopropagation) but uses it only for the second slot. */
void field_menu_create_nodes_95_96(void) {
    FieldMenuCreateNodes9596Node **table = (FieldMenuCreateNodes9596Node **)menu_screen_table;

    {
        FieldMenuCreateNodes9596Node *node;
        u8 *payload;
        u8 *inner;

        node = task_set_task(field_menu_root, label_node_callback);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x1C);
        *(u8 **)(payload + 0xBC) = inner;
        *(s32 *)(inner + 0x00) = 0;
        *(s32 *)(inner + 0x08) = 0;
        *(s32 *)(inner + 0x04) = 0;
        *(s32 *)(inner + 0x0C) = -1;
        *(u8 *)(inner + 0x14) = 0;
        *(s32 *)(inner + 0x18) = 2;

        label_node_setup_style(payload + 0x74, 2);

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
        *(f32 *)(payload + 0x3C) = lbl_8034B484;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;

        ((FieldMenuCreateNodes9596Node **)menu_screen_table)[0x99] = node;
        *(s32 *)(node->payload + 0x04) = 0x95;
    }

    {
        FieldMenuCreateNodes9596Node *node;
        u8 *payload;
        u8 *inner;

        node = task_set_task(field_menu_root, item_panel_run_node);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(payload + 0xBC) = inner;

        command_row_setup_three_layer_state(payload + 0x74, lbl_8034B484);
        field_menu_fill_stat_row(5, *(s16 *)(game_progress + 0x10), 1);
        menu_output_record_init(inner, 0, 5, 1, lbl_8034B4FC);

        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        *(f32 *)(payload + 0x18) = lbl_8034B500;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = lbl_8034B500;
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
        *(f32 *)(payload + 0x3C) = lbl_8034B484;
        *(f32 *)(payload + 0x40) = lbl_8034B484;
        *(s32 *)(payload + 0x44) = 0;
        *(u8 *)(payload + 0x49) = 0;

        table[0x9A] = node;
        *(s32 *)(node->payload + 0x04) = 0x96;
    }
}

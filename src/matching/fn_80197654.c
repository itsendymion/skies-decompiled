typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateNodes5a5cNode {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNodes5a5cNode;

typedef struct CharacterStats {
    u8 pad00[0x10];
    s16 first, second, third;
    u8 pad16[0x46];
} CharacterStats;
extern CharacterStats game_progress[];
extern const f32 lbl_8034B500, lbl_8034B4FC;
extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;

extern void item_panel_run_node(void);
extern void menu_output_record_init(void *output, s8 value, s8 index, s8 active, f32 amount);
extern void command_row_setup_three_layer_state(void *state, f32 value);
extern void command_row_setup_two_layer_state(void *state);
extern void field_menu_fill_stat_row(s8 slot, s32 value, s8 state);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNodes5a5cNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_nodes_5a_5c(s32 arg0) {
    CharacterStats *stats;
    s32 i;
    FieldMenuCreateNodes5a5cNode *node;
    u8 *payload;
    u8 *state;
    u8 *inner;
    s32 value;
    f32 y;

    for (i = 0; i < 3; i++) {
        stats = &game_progress[(s8)arg0];
        node = task_set_task(field_menu_root, item_panel_run_node);
        node->payload = arena_allocate_tracked(0xC0);
        payload = node->payload;
        *(s32 *)(payload + 0x00) = 0;
        inner = arena_allocate_tracked(0x0C);
        *(u8 **)(payload + 0xBC) = inner;
        state = payload + 0x74;

        command_row_setup_three_layer_state(state, lbl_8034B484);
        switch (i) {
        case 0: value = stats->first; break;
        case 1: value = stats->second; break;
        case 2: value = stats->third; break;
        }
        field_menu_fill_stat_row(3, value, i + 1);
        menu_output_record_init(inner, i, 3, i + 1, lbl_8034B4FC);

        *(f32 *)(payload + 0x14) = lbl_8034B4A0;
        y = lbl_8034B500 + (f32)(i * 88);
        *(f32 *)(payload + 0x18) = y;
        *(f32 *)(payload + 0x0C) = lbl_8034B4A0;
        *(f32 *)(payload + 0x10) = y;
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

        *(FieldMenuCreateNodes5a5cNode **)(menu_screen_table + 0x178 + i * 4) = node;
        *(s32 *)(node->payload + 0x04) = i + 0x5A;
    }
}

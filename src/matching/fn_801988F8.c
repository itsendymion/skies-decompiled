typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldMenuCreateNode82Pair {
    s32 first;
    s32 second;
} FieldMenuCreateNode82Pair;

typedef struct FieldMenuCreateNode82Table {
    FieldMenuCreateNode82Pair entries[11];
    u32 mask_first;
    u32 mask_second;
} FieldMenuCreateNode82Table;

typedef struct FieldMenuCreateNode82Node {
    u8 pad0[0x24];
    u8 *payload;
} FieldMenuCreateNode82Node;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;

extern void item_panel_run_list_node(void);
extern void skill_table_copy_pairs(void *state, FieldMenuCreateNode82Pair *source);
extern void item_panel_setup_grouped_state(void *state);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateNode82Node *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_node_82(void) {
    FieldMenuCreateNode82Node *node;
    u8 *payload;
    u8 *inner;
    u8 *base;
    FieldMenuCreateNode82Table table;
    FieldMenuCreateNode82Pair *entry;
    s32 i;

    base = menu_screen_table;
    node = task_set_task(field_menu_root, item_panel_run_list_node);
    node->payload = arena_allocate_tracked(0xC0);
    payload = node->payload;
    *(s32 *)(payload + 0x00) = 0;
    inner = arena_allocate_tracked(0x64);
    *(u8 **)(payload + 0xBC) = inner;
    entry = table.entries;
    for (i = 0; i != 11; i++) {
        entry->first = -1;
        entry->second = -1;
        entry++;
    }
    skill_table_copy_pairs(inner, table.entries);
    item_panel_setup_grouped_state(node->payload + 0x74);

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

    *(FieldMenuCreateNode82Node **)(base + 0x218) = node;
    *(s32 *)(node->payload + 0x04) = 0x82;
}

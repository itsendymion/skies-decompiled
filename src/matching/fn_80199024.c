typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuCreateMemberStatusPanelsNode {
    u8 pad_0[0x24];
    u8 *payload;
} FieldMenuCreateMemberStatusPanelsNode;

extern u8 *field_menu_root;
extern u8 menu_screen_table[];
extern u8 game_progress[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B50C;
extern void status_panel_node_task(void);
extern void status_panel_fill_member_record(void *arg0, u8 flag, s8 row, s8 column, s32 arg4);
extern void status_panel_setup_state_by_mode(void *arg0, s8 row, s8 column, f32 value);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuCreateMemberStatusPanelsNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_create_member_status_panels(void) {
    s32 i;
    s32 j;
    u8 *global;
    global = menu_screen_table;
    for (i = 0; i < (s8)global[0xC]; i++) {
        u8 flag;
        flag = game_progress[0x328 + i];
        for (j = 0; j < 5; j++) {
            FieldMenuCreateMemberStatusPanelsNode *node;
            u8 *payload;
            u8 *inner;
            node = task_set_task(field_menu_root, status_panel_node_task);
            node->payload = arena_allocate_tracked(0xC0);
            payload = node->payload;
            *(s32 *)(payload + 0x00) = 0;
            inner = arena_allocate_tracked(0xB4);
            *(u8 **)(payload + 0xBC) = inner;
            status_panel_fill_member_record(inner, flag, (s8)i, (s8)j, 0);
            status_panel_setup_state_by_mode(payload, (s8)i, (s8)j, lbl_8034B484);
            *(f32 *)(payload + 0x14) = lbl_8034B50C;
            *(f32 *)(payload + 0x18) = (f32)(i * 0x40);
            *(f32 *)(payload + 0x0C) = lbl_8034B50C;
            *(f32 *)(payload + 0x10) = (f32)(i * 0x40);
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
            *(FieldMenuCreateMemberStatusPanelsNode **)(global + 0x10 + (6 + i * 5 + j) * 4) = node;
            *(s32 *)(node->payload + 0x04) = 6 + i * 5 + j;
        }
    }
}

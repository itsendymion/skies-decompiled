typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct FieldMenuBuildPartyPanelGridNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} FieldMenuBuildPartyPanelGridNode;

extern u8 *field_menu_root;
extern FieldMenuBuildPartyPanelGridNode *menu_screen_table[];
extern const f32 lbl_8034B484;
extern const f32 lbl_8034B4A0;
extern const f32 lbl_8034B50C;
extern const f32 lbl_8034B510;

extern void status_panel_node_task(void);
extern void status_panel_fill_member_record(void *inner, void *owner, s8 row, s8 column, s8 mode);
extern void status_panel_setup_state_by_group(void *payload, s8 group, s8 slot, f32 value);
extern void *arena_allocate_tracked(s32 size);
extern FieldMenuBuildPartyPanelGridNode *task_set_task(void *owner, void (*callback)(void));

void field_menu_build_party_panel_grid(void *owner)
{
    FieldMenuBuildPartyPanelGridNode *node;
    s32 offset;
    FieldMenuBuildPartyPanelGridNode **slot;
    s32 column;
    s32 row;
    FieldMenuBuildPartyPanelGridNode **base;
    u8 *payload;
    u8 *inner;
    f32 y;

    base = menu_screen_table;
    for (column = 0; column < 3; column++) {
        slot = base;
        row = 0;
        offset = 0;
        for (; row < 6; row++, offset += 0x40, slot++) {
            switch (column) {
            case 0:
                if (row >= 4) {
                    continue;
                }
                break;
            case 1:
                if (row >= 5) {
                    continue;
                }
                break;
            case 2:
                break;
            }
            node = task_set_task(field_menu_root, status_panel_node_task);
            node->payload_24 = arena_allocate_tracked(0xC0);
            payload = node->payload_24;
            *(s32 *)(payload + 0x00) = 0;
            inner = arena_allocate_tracked(0xB4);
            *(u8 **)(payload + 0xBC) = inner;
            status_panel_fill_member_record(inner, owner, (s8)row, (s8)column, 1);
            status_panel_setup_state_by_group(payload, (s8)column, (s8)row, lbl_8034B484);

            *(f32 *)(payload + 0x14) = lbl_8034B50C;
            y = lbl_8034B510 + (f32)offset;
            *(f32 *)(payload + 0x18) = y;
            *(f32 *)(payload + 0x0C) = lbl_8034B50C;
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
            *(u8 *)(payload + 0x48) = 0;
            *(f32 *)(payload + 0x3C) = lbl_8034B484;
            *(f32 *)(payload + 0x40) = lbl_8034B484;
            *(s32 *)(payload + 0x44) = 0;
            *(u8 *)(payload + 0x49) = 0;

            switch (column) {
            case 0:
                if (row == 3) {
                    *(f32 *)(payload + 0x14) = lbl_8034B50C;
                    y = lbl_8034B510 + (f32)((row + 2) << 6);
                    *(f32 *)(payload + 0x18) = y;
                    *(f32 *)(payload + 0x0C) = lbl_8034B50C;
                    *(f32 *)(payload + 0x10) = y;
                }
                slot[0x9C / 4] = node;
                *(s32 *)(node->payload_24 + 0x04) = row + 0x23;
                break;
            case 1:
                if (row == 4) {
                    *(f32 *)(payload + 0x14) = lbl_8034B50C;
                    y = lbl_8034B510 + (f32)((row + 1) << 6);
                    *(f32 *)(payload + 0x18) = y;
                    *(f32 *)(payload + 0x0C) = lbl_8034B50C;
                    *(f32 *)(payload + 0x10) = y;
                }
                slot[0xAC / 4] = node;
                *(s32 *)(node->payload_24 + 0x04) = row + 0x27;
                break;
            case 2:
                slot[0xC0 / 4] = node;
                *(s32 *)(node->payload_24 + 0x04) = row + 0x2C;
                break;
            }
        }
    }
}

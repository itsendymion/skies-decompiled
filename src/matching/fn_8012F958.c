typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipPartyPanelTaskAsset {
    void *field_0;
} ShipPartyPanelTaskAsset;

typedef struct ShipPartyPanelTaskState {
    unsigned char pad[0x24];
    s8 *field_24;
    ShipPartyPanelTaskAsset *field_28;
} ShipPartyPanelTaskState;

typedef struct ShipPartyPanelTaskObject {
    unsigned char pad[0x18];
    u8 flags;
    u8 state;
} ShipPartyPanelTaskObject;

extern void *ship_hud_sprites0;
extern ShipPartyPanelTaskState *ship_party_panel;
extern const f32 lbl_8034A530;

void *arena_allocate_tracked(int size);
void *sprite_file_find_group(void *arg0, int arg1);
void ship_party_slot_object_place(s8 slot);
void ship_party_slot_marker_draw(s8 slot);
f32 text_style_get_depth(void);
void text_style_set_depth(f32 value);
void text_queue_at_position(int x, int y, void *asset);

static inline void fn_8012F958_update(ShipPartyPanelTaskObject *arg0)
{
    s8 slot;
    f32 saved;
    s32 x;
    s32 y;
    s32 offset;
    s32 i;

    switch (arg0->state) {
        case 0:
        case 0xFE:
            ship_party_panel->field_28 = arena_allocate_tracked(4);
            ship_party_panel->field_28->field_0 = sprite_file_find_group(ship_hud_sprites0, 0x23);
            arg0->state = 1;
            break;
        case 1:
            if (ship_party_panel->field_24[0] == 0) {
                i = 0;
                offset = i;
                for (; i < 8; i++, offset += 4) {
                    if (ship_party_panel->field_24[i + 2] != 0) {
                        continue;
                    }
                    ship_party_slot_object_place((s8)i);
                    if (*(u32 *)(ship_party_panel->field_24 + offset + 0x34) != 0) {
                        slot = (s8)i;

                        if (slot >= 0 && slot < 4) {
                            x = 8;
                            y = (s16)(0x1A8 - (slot << 5));
                        } else {
                            x = 0x1B1;
                            y = (s16)(0x1A8 - ((slot - 4) << 5));
                        }
                        saved = text_style_get_depth();
                        text_style_set_depth(lbl_8034A530);
                        text_queue_at_position(x, y, *(void **)(ship_party_panel->field_24 + slot * 4 + 0x34));
                        text_style_set_depth(saved);
                    }
                    if (ship_party_panel->field_24[i + 0xA] != -1) {
                        ship_party_slot_marker_draw((s8)i);
                    }
                }
            }
            break;
        case 2:
            arg0->state = 0xFF;
            break;
        case 0xFF:
            arg0->flags |= 0x40;
            break;
    }
}

void ship_party_panel_task(ShipPartyPanelTaskObject *arg0)
{
    fn_8012F958_update(arg0);
}

typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct AltitudePanelDrawSprite {
    u8 pad_00[8];
    f32 base_08;
    u8 pad_0C[4];
    f32 y_10;
} AltitudePanelDrawSprite;

typedef struct AltitudePanelDrawItem {
    u8 pad_00[4];
    AltitudePanelDrawSprite *sprite_04;
    u8 pad_08[0x0C];
    f32 x_14;
    f32 y_18;
} AltitudePanelDrawItem;

typedef struct AltitudePanelDrawArg {
    AltitudePanelDrawItem *list;
    f32 x;
    f32 y;
    u32 flags;
    u32 mode;
    f32 scale_x;
    f32 scale_y;
} AltitudePanelDrawArg;

typedef struct AltitudePanelDrawRecord {
    s8 visible_00;
    u8 pad_01[3];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x18];
    f32 height_24;
    f32 span_28;
    u8 pad_2C[4];
    f32 offset_30;
} AltitudePanelDrawRecord;

typedef struct AltitudePanelDrawOwner {
    u8 pad_00[0x24];
    AltitudePanelDrawRecord *record_24;
    AltitudePanelDrawItem **items_28;
} AltitudePanelDrawOwner;

extern AltitudePanelDrawOwner *altitude_panel_node;
extern const f32 lbl_8034ABC8;
extern const f32 lbl_8034ABCC;
extern const f32 lbl_8034ABD0;
extern const f32 lbl_8034ABD4;
extern const f32 lbl_8034ABD8;

extern void sprite_group_draw_slot0(AltitudePanelDrawArg *arg);
extern void sprite_group_draw_slot1(AltitudePanelDrawArg *arg);
extern void sprite_group_draw_slot2(AltitudePanelDrawArg *arg);
extern void sprite_group_draw_slot3(AltitudePanelDrawArg *arg);

void altitude_panel_draw(void)
{
    AltitudePanelDrawArg arg;
    AltitudePanelDrawOwner *owner;
    AltitudePanelDrawRecord *record;
    AltitudePanelDrawSprite *sprite;
    f32 saved_x;
    f32 saved_y;
    f32 scaled;
    f32 amount;
    s32 i;

    for (i = 0; i < 3; i++) {
        owner = altitude_panel_node;
        arg.list = owner->items_28[i];
        saved_x = arg.list->x_14;
        saved_y = arg.list->y_18;
        arg.list->x_14 = owner->record_24->x_04 + saved_x;
        if (i == 1) {
            record = altitude_panel_node->record_24;
            arg.list->y_18 = (record->y_08 + altitude_panel_node->items_28[i]->y_18) -
                             record->height_24 * (record->offset_30 / record->span_28) -
                             record->height_24;
        } else if (i == 2) {
            sprite = arg.list->sprite_04;
            record = altitude_panel_node->record_24;
            scaled = lbl_8034ABC8 * record->span_28;
            amount = scaled * ((record->offset_30 + record->span_28) / scaled) / 2.0f;
            sprite->y_10 = sprite->base_08 - (lbl_8034ABCC + amount);
        } else {
            arg.list->y_18 = altitude_panel_node->record_24->y_08 + altitude_panel_node->items_28[i]->y_18;
        }
        arg.x = lbl_8034ABD8 * (f32)i + lbl_8034ABD4;
        arg.y = lbl_8034ABCC;
        arg.flags = 0;
        arg.mode = 0;
        arg.scale_x = lbl_8034ABCC;
        arg.scale_y = lbl_8034ABCC;
        switch (altitude_panel_node->record_24->visible_00) {
        case 0:
            sprite_group_draw_slot0(&arg);
            break;
        case 1:
            sprite_group_draw_slot1(&arg);
            break;
        case 2:
            sprite_group_draw_slot2(&arg);
            break;
        case 3:
            sprite_group_draw_slot3(&arg);
            break;
        }
        arg.list->x_14 = saved_x;
        arg.list->y_18 = saved_y;
    }
}

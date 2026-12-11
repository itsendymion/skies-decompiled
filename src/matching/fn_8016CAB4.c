typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct SailingPanelDrawSprite {
    u8 pad_00[0x14];
    u32 color_14;
} SailingPanelDrawSprite;

typedef struct SailingPanelDrawItem {
    u8 pad_00[4];
    SailingPanelDrawSprite *sprite_04;
    u8 pad_08[0x0C];
    f32 x_14;
    f32 y_18;
} SailingPanelDrawItem;

typedef struct SailingPanelDrawArg {
    SailingPanelDrawItem *list;
    f32 x;
    f32 y;
    u32 flags;
    u32 mode;
    f32 scale_x;
    f32 scale_y;
} SailingPanelDrawArg;

typedef struct SailingPanelDrawRecord {
    s8 visible_00;
    u8 pad_01[3];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x14];
    f32 position_20;
    u8 pad_24[8];
    f32 speed_2C;
    u8 pad_30[4];
    f32 level_34;
} SailingPanelDrawRecord;

typedef struct SailingPanelDrawOwner {
    u8 pad_00[0x24];
    SailingPanelDrawRecord *record_24;
    SailingPanelDrawItem **items_28;
} SailingPanelDrawOwner;

extern SailingPanelDrawOwner *sailing_panel_node;
extern const f32 lbl_8034AC40;
extern const f32 lbl_8034AC44;
extern const f32 lbl_8034AC48;
extern const f32 lbl_8034AC4C;

extern void sprite_group_draw_slot1(SailingPanelDrawArg *arg);

void sailing_panel_draw(void)
{
    SailingPanelDrawArg arg;
    SailingPanelDrawOwner *owner;
    SailingPanelDrawSprite *sprite;
    f32 saved_x;
    f32 saved_y;
    s32 i;

    for (i = 0; i < 5; i++) {
        owner = sailing_panel_node;
        arg.list = owner->items_28[i];
        saved_x = arg.list->x_14;
        saved_y = arg.list->y_18;
        if (i == 3) {
            arg.list->x_14 = owner->record_24->position_20 + (owner->record_24->x_04 + saved_x);
        } else {
            arg.list->x_14 = owner->record_24->x_04 + saved_x;
        }
        arg.list->y_18 = sailing_panel_node->record_24->y_08 + sailing_panel_node->items_28[i]->y_18;
        arg.x = lbl_8034AC44 * (f32)i + lbl_8034AC40;
        arg.y = lbl_8034AC48;
        arg.flags = 0;
        arg.mode = 0;
        if (i == 1) {
            arg.scale_x = sailing_panel_node->record_24->speed_2C;
            arg.scale_y = lbl_8034AC48;
        } else if (i == 2) {
            arg.scale_x = lbl_8034AC48;
            arg.scale_y = sailing_panel_node->record_24->level_34;
            sprite = arg.list->sprite_04;
            sprite->color_14 &= ~0xFF000000;
            sprite->color_14 |= (u32)(s32)(lbl_8034AC4C * sailing_panel_node->record_24->level_34) << 24;
        } else {
            arg.scale_x = lbl_8034AC48;
            arg.scale_y = lbl_8034AC48;
        }
        switch (sailing_panel_node->record_24->visible_00) {
        case 0:
            break;
        case 1:
            sprite_group_draw_slot1(&arg);
            break;
        case 2:
            break;
        }
        arg.list->x_14 = saved_x;
        arg.list->y_18 = saved_y;
    }
}

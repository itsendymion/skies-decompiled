typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct CameraAnglePanelDisplayItem {
    u8 pad_00[0x14];
    f32 x_14;
    f32 y_18;
} CameraAnglePanelDisplayItem;

typedef struct CameraAnglePanelDisplayArg {
    CameraAnglePanelDisplayItem *list;
    f32 x;
    f32 y;
    u32 flags;
    u32 mode;
    f32 scale_x;
    f32 scale_y;
} CameraAnglePanelDisplayArg;

typedef struct CameraAnglePanelDisplayRecord {
    s8 visible_00;
    u8 pad_01[3];
    f32 x_04;
    f32 y_08;
    u8 pad_0C[0x18];
    s32 rise_24;
    u8 pad_28[0x14];
    s32 drop_3C;
} CameraAnglePanelDisplayRecord;

typedef struct CameraAnglePanelDisplayOwner {
    u8 pad_00[0x24];
    CameraAnglePanelDisplayRecord *record_24;
    CameraAnglePanelDisplayItem **items_28;
} CameraAnglePanelDisplayOwner;

extern CameraAnglePanelDisplayOwner *camera_angle_panel_node;
extern s32 pursuer_ship_marker_angle;
extern void *pursuer_ship_marker_texture;
extern const f32 lbl_8034AC04;
extern const f32 lbl_8034AC18;
extern const f32 lbl_8034AC1C;
extern const f32 lbl_8034AC20;
extern const f32 lbl_8034AC24;
extern const f32 lbl_8034AC28;
extern const f32 lbl_8034AC2C;
extern const f32 lbl_8034AC30;
extern const f32 lbl_8034AC34;

extern void sprite_group_draw_slot0(CameraAnglePanelDisplayArg *arg);
extern void sprite_group_draw_slot1(CameraAnglePanelDisplayArg *arg);
extern void sprite_group_draw_slot2(CameraAnglePanelDisplayArg *arg);
extern void sprite_group_draw_slot3(CameraAnglePanelDisplayArg *arg);
extern void draw_context_init_default(void *context);
extern void draw_context_push(void *context);
extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);
extern void textured_rect_draw_2d(void *resource, u32 color, f32 x, f32 y, f32 depth, f32 width, f32 height,
                        f32 u, f32 v, f32 du, f32 dv);
extern void draw_context_pop(s32 mode);

void camera_angle_panel_display(void)
{
    CameraAnglePanelDisplayArg arg;
    u8 context[0x2C];
    CameraAnglePanelDisplayOwner *owner;
    f32 saved_x;
    f32 saved_y;
    s32 i;

    for (i = 0; i < 5; i++) {
        owner = camera_angle_panel_node;
        arg.list = owner->items_28[i];
        saved_x = arg.list->x_14;
        saved_y = arg.list->y_18;
        arg.list->x_14 = owner->record_24->x_04 + saved_x;
        arg.list->y_18 = camera_angle_panel_node->record_24->y_08 + camera_angle_panel_node->items_28[i]->y_18;
        arg.x = lbl_8034AC1C * (f32)i + lbl_8034AC18;
        arg.y = lbl_8034AC20;
        arg.flags = 0;
        arg.mode = 0;
        arg.scale_x = lbl_8034AC20;
        arg.scale_y = lbl_8034AC20;
        switch (i) {
        case 0:
            arg.y = (f32)camera_angle_panel_node->record_24->drop_3C;
            break;
        case 2:
        case 3:
            arg.y = (f32)-camera_angle_panel_node->record_24->rise_24;
            break;
        }
        switch (camera_angle_panel_node->record_24->visible_00) {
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

    if ((s32)pursuer_ship_marker_texture >= 0) {
        draw_context_init_default(context);
        draw_context_push(context);
        textured_rect_draw_2d(pursuer_ship_marker_texture, 0xFFFFFFFF, lbl_8034AC28 * angle_cosine_16bit(pursuer_ship_marker_angle) + lbl_8034AC24,
                    lbl_8034AC28 * angle_sine_16bit(pursuer_ship_marker_angle) + lbl_8034AC2C, lbl_8034AC30, 24.0f, 24.0f,
                    0.0f, 0.0f, 1.0f, 1.0f);
        draw_context_pop(0);
        pursuer_ship_marker_texture = (void *)-1;
    }
}

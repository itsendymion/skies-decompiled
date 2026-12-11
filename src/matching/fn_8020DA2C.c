typedef signed short s16;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct DiscoveryBannerDrawNode {
    u8 red_00;
    u8 green_01;
    u8 blue_02;
    u8 alpha_03;
    u8 pad_04[0x08];
    f32 scale_0C;
} DiscoveryBannerDrawNode;

typedef struct DiscoveryBannerDrawBanner {
    f32 x_00;
    s16 y_04;
    s16 width_06;
    f32 scale_x_08;
    f32 scale_y_0C;
} DiscoveryBannerDrawBanner;

typedef struct DiscoveryBannerDrawOwner {
    u8 pad_000[0x100];
    void *handle_100;
} DiscoveryBannerDrawOwner;

typedef struct DiscoveryBannerDrawQuest {
    const char *name_00;
    u8 pad_04[0x24];
} DiscoveryBannerDrawQuest;

typedef struct DiscoveryBannerDrawLabel {
    u8 pad_00[0x08];
    const char *text_08;
} DiscoveryBannerDrawLabel;

extern DiscoveryBannerDrawBanner discovery_banner_frame_state;
extern DiscoveryBannerDrawQuest discovery_entries[];
extern DiscoveryBannerDrawLabel item_texts[];

extern DiscoveryBannerDrawOwner *actor_find_by_id(u32 id);
extern f32 discovery_banner_frame_draw(void *record);
extern DiscoveryBannerDrawNode *text_queue_at_position(s32 x, s32 y, const char *text);
extern void screen_rectangle_draw_textured(s32 x, s32 y, s32 x2, s32 y2, void *handle, s32 index, f32 timer, f32 z);

static inline void banner_set(DiscoveryBannerDrawBanner *banner, f32 x, s16 y, s16 width, f32 scale_x, f32 scale_y) {
    banner->x_00 = x;
    banner->y_04 = y;
    banner->width_06 = width;
    banner->scale_x_08 = scale_x;
    banner->scale_y_0C = scale_y;
}

void discovery_banner_draw(f32 y, f32 timer, s32 index) {
    DiscoveryBannerDrawOwner *owner;
    DiscoveryBannerDrawNode *node;
    f32 scale;
    f32 top;

    owner = actor_find_by_id(0x752F);
    if (owner != 0) {
        banner_set(&discovery_banner_frame_state, -1.5f, y, 0x48, 1.0f, 1.0f);
        scale = discovery_banner_frame_draw(&discovery_banner_frame_state);
        node = text_queue_at_position((s32)(330.0f + y), 0x58, discovery_entries[index].name_00);
        node->scale_0C = scale;
        node->red_00 = 0xFF;
        node->green_01 = 0x20;
        node->blue_02 = 0x10;
        node->alpha_03 = 8;
        node = text_queue_at_position((s32)(295.0f + y), 0x79, item_texts[index].text_08);
        node->scale_0C = scale;
        node->red_00 = 0xFF;
        node->green_01 = 0x20;
        node->blue_02 = 0x10;
        node->alpha_03 = 8;
        top = 20.0f + y;
        screen_rectangle_draw_textured((s32)top, 100, (s32)(256.0f + top), 0x164, owner->handle_100, 0, timer, scale);
    }
}

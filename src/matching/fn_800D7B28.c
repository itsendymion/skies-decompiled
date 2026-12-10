typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

/* Menu state (layout shared with the accepted ship_menu_entries_animate). */
typedef struct Pair {
    f32 x;
    f32 y;
} Pair;

typedef struct State {
    s16 remaining_00;
    u8 pad_02[0x06];
    f32 alpha_08;
    s16 enabled_0C[3];
    u8 pad_12[0x02];
    Pair position_14[3];
    Pair offset_2C[3];
} State;

/* Sprite list records consumed by sprite_group_draw_quads_state2_default -> sprite_group_draw_quads_state2. */
typedef struct Source {
    u32 texture;
    f32 u0, v0, u1, v1;
} Source;

typedef struct Corner {
    u32 color;
    u32 unknown_04;
} Corner;

typedef struct Model {
    u32 source;
    f32 x0, y0, x1, y1;
    Corner corners[4];
} Model;

typedef struct List {
    Source *sources;
    Model *models;
    u32 count;
    f32 width_0C;
    f32 height_10;
    f32 x;
    f32 y;
} List;

typedef struct Button {
    List *caption;
    List *panel;
} Button;

typedef struct TextOffset {
    s16 x;
    s16 y;
} TextOffset;

/* Draw-state record copied by text_style_copy (text_style). */
typedef struct DrawState {
    u32 color;
    u32 unknown_04[2];
    f32 depth;
    f32 scale_x;
    f32 scale_y;
    u32 unknown_18[4];
} DrawState;

typedef union ColorWord {
    u32 word;
    u8 bytes[4];
} ColorWord;

static Source s_sources[75] = {
    { 0, 0.956f, 0.189f, 0.981f, 0.203f },
    { 0, 0.956f, 0.189f, 0.981f, 0.203f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.768f, 0.609f, 0.791f, 0.703f },
    { 0, 0.768f, 0.594f, 0.791f, 0.609f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.768f, 0.703f, 0.791f, 0.719f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.838f, 0.609f, 0.861f, 0.703f },
    { 0, 0.838f, 0.594f, 0.861f, 0.609f },
    { 0, 0.838f, 0.703f, 0.861f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.768f, 0.609f, 0.791f, 0.703f },
    { 0, 0.768f, 0.594f, 0.791f, 0.609f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.768f, 0.703f, 0.791f, 0.719f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.838f, 0.609f, 0.861f, 0.703f },
    { 0, 0.838f, 0.594f, 0.861f, 0.609f },
    { 0, 0.838f, 0.703f, 0.861f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.956f, 0.189f, 0.981f, 0.203f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.768f, 0.609f, 0.791f, 0.703f },
    { 0, 0.768f, 0.594f, 0.791f, 0.609f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.768f, 0.703f, 0.791f, 0.719f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0, 0.838f, 0.609f, 0.861f, 0.703f },
    { 0, 0.838f, 0.594f, 0.861f, 0.609f },
    { 0, 0.838f, 0.703f, 0.861f, 0.719f },
    { 0, 0.791f, 0.609f, 0.838f, 0.703f },
    { 0, 0.791f, 0.594f, 0.838f, 0.609f },
    { 0, 0.791f, 0.703f, 0.838f, 0.719f },
    { 0xFFFFFFFF, 0.0f, 0.0f, 0.0f, 0.0f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
    { 0, 0.631f, 0.924f, 0.693f, 0.932f },
    { 0, 0.631f, 0.936f, 0.693f, 0.943f },
};
static Model s_map_panel_models[1] = {
    { 0, 0.0f, 0.0f, 204.0f, 50.0f, { { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 } } },
};
static List s_map_panel_list = { s_sources, s_map_panel_models, 1, 204.0f, 50.0f, 224.0f, 125.0f };
static Model s_bridge_panel_models[1] = {
    { 1, 0.0f, 0.0f, 204.0f, 50.0f, { { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 } } },
};
static List s_bridge_panel_list = { s_sources, s_bridge_panel_models, 1, 204.0f, 50.0f, 224.0f, 196.0f };
static Model s_map_caption_models[21] = {
    { 4, 24.0f, 8.0f, 72.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 5, 0.0f, 8.0f, 24.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 6, 0.0f, 0.0f, 24.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 7, 24.0f, 0.0f, 72.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 8, 0.0f, 32.0f, 24.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 9, 24.0f, 32.0f, 72.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 10, 72.0f, 8.0f, 120.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 11, 72.0f, 0.0f, 120.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 12, 72.0f, 32.0f, 120.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 13, 168.0f, 8.0f, 192.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 14, 168.0f, 0.0f, 192.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 15, 168.0f, 32.0f, 192.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 16, 120.0f, 8.0f, 168.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 17, 120.0f, 0.0f, 168.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 18, 120.0f, 32.0f, 168.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 20, 0.0f, 34.0f, 64.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 21, 0.0f, 2.0f, 64.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 22, 64.0f, 34.0f, 128.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 23, 64.0f, 2.0f, 128.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 24, 128.0f, 34.0f, 192.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 25, 128.0f, 2.0f, 192.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
};
static List s_map_caption_list = { s_sources, s_map_caption_models, 21, 192.0f, 40.0f, 224.0f, 125.0f };
static Model s_bridge_caption_models[21] = {
    { 28, 24.0f, 8.0f, 72.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 29, 0.0f, 8.0f, 24.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 30, 0.0f, 0.0f, 24.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 31, 24.0f, 0.0f, 72.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 32, 0.0f, 32.0f, 24.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 33, 24.0f, 32.0f, 72.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 34, 72.0f, 8.0f, 120.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 35, 72.0f, 0.0f, 120.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 36, 72.0f, 32.0f, 120.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 37, 168.0f, 8.0f, 192.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 38, 168.0f, 0.0f, 192.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 39, 168.0f, 32.0f, 192.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 40, 120.0f, 8.0f, 168.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 41, 120.0f, 0.0f, 168.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 42, 120.0f, 32.0f, 168.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 44, 0.0f, 34.0f, 64.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 45, 0.0f, 2.0f, 64.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 46, 64.0f, 34.0f, 128.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 47, 64.0f, 2.0f, 128.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 48, 128.0f, 34.0f, 192.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 49, 128.0f, 2.0f, 192.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
};
static List s_bridge_caption_list = { s_sources, s_bridge_caption_models, 21, 192.0f, 40.0f, 224.0f, 196.0f };
static Model s_save_panel_models[1] = {
    { 50, 0.0f, 0.0f, 204.0f, 50.0f, { { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 }, { 0xB4000000, 0 } } },
};
static List s_save_panel_list = { s_sources, s_save_panel_models, 1, 204.0f, 50.0f, 224.0f, 267.0f };
static Model s_save_caption_models[21] = {
    { 53, 24.0f, 8.0f, 72.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 54, 0.0f, 8.0f, 24.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 55, 0.0f, 0.0f, 24.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 56, 24.0f, 0.0f, 72.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 57, 0.0f, 32.0f, 24.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 58, 24.0f, 32.0f, 72.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 59, 72.0f, 8.0f, 120.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 60, 72.0f, 0.0f, 120.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 61, 72.0f, 32.0f, 120.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 62, 168.0f, 8.0f, 192.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 63, 168.0f, 0.0f, 192.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 64, 168.0f, 32.0f, 192.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 65, 120.0f, 8.0f, 168.0f, 32.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 66, 120.0f, 0.0f, 168.0f, 8.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 67, 120.0f, 32.0f, 168.0f, 40.0f, { { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 }, { 0xFFFFFFFF, 0 } } },
    { 69, 0.0f, 34.0f, 64.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 70, 0.0f, 2.0f, 64.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 71, 64.0f, 34.0f, 128.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 72, 64.0f, 2.0f, 128.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 73, 128.0f, 34.0f, 192.0f, 38.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
    { 74, 128.0f, 2.0f, 192.0f, 6.0f, { { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 }, { 0xB4C8DCFF, 0 } } },
};
static List s_save_caption_list = { s_sources, s_save_caption_models, 21, 192.0f, 40.0f, 224.0f, 267.0f };
static Button s_buttons[3] = {
    { &s_map_caption_list, &s_map_panel_list },
    { &s_bridge_caption_list, &s_bridge_panel_list },
    { &s_save_caption_list, &s_save_panel_list },
};
static TextOffset s_text_offsets[3] = { { 259, 133 }, { 259, 204 }, { 259, 275 } };
static const char *s_texts[3] = { "Map", "To Bridge", "Save" };

extern const f32 lbl_80349534; /* 1.0f */
extern const f32 lbl_80349538; /* 255.0f */
extern const f32 lbl_8034953C; /* -1.02f */
extern const f32 lbl_80349540; /* 0.5f */
extern const f32 lbl_80349544; /* -3.0f */
extern const f32 lbl_80349548; /* -2.82f */
extern const f32 lbl_8034954C; /* -2.72f */

extern void text_style_copy(DrawState *destination);
extern void text_style_set_colour(u32 color);
extern void text_style_set_depth(f32 depth);
extern void text_style_set_scales(f32 scale_x, f32 scale_y);
extern void text_queue_at_position(s32 x, s32 y, const char *text);
extern void sprite_group_draw_quads_state2_default(List *list, u32 state_flags, u32 mode, u32 flags, f32 depth, f32 auxiliary, f32 rgb, f32 alpha);

static inline void draw_list(List *list, u32 state_flags, f32 depth, const Pair *delta, f32 rgb, f32 alpha)
{
    f32 x = list->x;
    f32 y = list->y;

    list->x += delta->x;
    list->y += delta->y;
    sprite_group_draw_quads_state2_default(list, state_flags, 0, 1, depth, lbl_80349534, rgb, alpha);
    list->x = x;
    list->y = y;
}

void worldmap_ship_menu_draw(State *state)
{
    DrawState saved;
    ColorWord color;
    s32 i;
    f32 shade;

    text_style_copy(&saved);
    color.word = 0xFF100800;
    color.bytes[0] = (s32)(lbl_80349538 * state->alpha_08);
    text_style_set_colour(color.word);
    text_style_set_depth(lbl_8034953C);
    text_style_set_scales(lbl_80349534, lbl_80349534);
    for (i = 0; i < 3; i++) {
        if (state->enabled_0C[i]) {
            text_queue_at_position((s16)((s32)state->position_14[i].x + s_text_offsets[i].x),
                        (s16)((s32)state->position_14[i].y + s_text_offsets[i].y), s_texts[i]);
        }
    }
    text_style_set_colour(saved.color);
    text_style_set_scales(saved.scale_x, saved.scale_y);
    text_style_set_depth(saved.depth);

    for (i = 0; i < 3; i++) {
        if (state->enabled_0C[i]) {
            shade = lbl_80349540 * (state->position_14[i].x / lbl_80349544);
            shade += lbl_80349540;
            draw_list(s_buttons[i].panel, 1, lbl_80349548, &state->offset_2C[i], shade, state->alpha_08);
            draw_list(s_buttons[i].caption, 0, lbl_8034954C, &state->position_14[i], shade, state->alpha_08);
        }
    }
}

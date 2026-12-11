typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct DrawArg {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} DrawArg;

typedef struct DrawObject {
    u8 pad00[0x14];
    f32 field14;
    f32 field18;
} DrawObject;

typedef struct TextArg {
    s16 x;
    s16 y;
    s32 value;
    f32 scale;
    f32 zero;
    u32 color;
} TextArg;

typedef struct ShipPartySlotMarkerDrawInfo {
    u8 pad_00[0x0A];
    s8 category_0A[8];
    u8 pad_12[0x02];
    s32 value_14[8];
} ShipPartySlotMarkerDrawInfo;

typedef struct ShipPartySlotMarkerDrawGlobal {
    u8 pad_00[0x24];
    ShipPartySlotMarkerDrawInfo *info_24;
} ShipPartySlotMarkerDrawGlobal;

extern ShipPartySlotMarkerDrawGlobal *ship_party_panel;
extern void *ship_hud_sprites0;

extern void *sprite_file_find_group(void *, s32);
extern void ship_draw_sprite_group_context_f4(DrawArg *);
extern void ship_draw_right_aligned_number(TextArg *, s32);

void ship_party_slot_marker_draw(s8 arg0) {
    s16 x;
    u32 index;
    s16 y;
    s32 category;
    s16 text_x;
    s16 text_y;
    s32 offset;
    DrawArg draw;
    TextArg text;

    if (arg0 >= 0 && arg0 < 4) {
        x = 0x90;
        y = 0x1A3 - (arg0 << 5);
    } else {
        x = 0x23E;
        y = 0x1A3 - ((arg0 - 4) << 5);
    }

    draw.list = sprite_file_find_group(ship_hud_sprites0, 0x24);
    ((DrawObject *)draw.list)->field14 = (f32)x;
    ((DrawObject *)draw.list)->field18 = (f32)y;
    draw.field04 = -1.098f;
    draw.field08 = 1.0f;
    draw.flags = 0;
    draw.mode = 0;
    draw.field14 = 1.0f;
    draw.field18 = 1.0f;
    ship_draw_sprite_group_context_f4(&draw);

    draw.list = 0;
    index = arg0;
    category = ship_party_panel->info_24->category_0A[index];
    switch (category) {
    case 0:
        draw.list = sprite_file_find_group(ship_hud_sprites0, 0x25);
        break;
    case 1:
        draw.list = sprite_file_find_group(ship_hud_sprites0, 0x26);
        break;
    case 2:
        draw.list = 0;
        text.color = 0xFFE62020;
        break;
    case 3:
        draw.list = 0;
        text.color = 0xFF20FA20;
        break;
    }

    if (draw.list != 0) {
        if (arg0 >= 0 && arg0 < 4) {
            x = 0xA1;
            y = 0x1A7 - (arg0 << 5);
        } else {
            x = 0x24F;
            y = 0x1A7 - ((arg0 - 4) << 5);
        }
        ((DrawObject *)draw.list)->field14 = (f32)x;
        ((DrawObject *)draw.list)->field18 = (f32)y;
        draw.field04 = -1.097f;
        draw.field08 = 1.0f;
        draw.flags = 0;
        draw.mode = 0;
        draw.field14 = 1.0f;
        draw.field18 = 1.0f;
        ship_draw_sprite_group_context_f4(&draw);
    } else {
        s32 value = ship_party_panel->info_24->value_14[index];

        if (value < 10) {
            offset = 0x16;
        } else if (value < 100) {
            offset = 0x1C;
        } else if (value < 1000) {
            offset = 0x21;
        } else if (value < 10000) {
            offset = 0x26;
        } else {
            offset = 0x2C;
        }

        if (arg0 >= 0 && arg0 < 4) {
            text_x = 0x96;
            text_y = 0x1A7 - (arg0 << 5);
        } else {
            text_x = 0x244;
            text_y = 0x1A7 - ((arg0 - 4) << 5);
        }
        text.x = text_x + offset;
        text.y = text_y;
        text.value = ship_party_panel->info_24->value_14[index];
        text.scale = -1.097f;
        text.zero = 1.0f;
        ship_draw_right_aligned_number(&text, 0xB);
    }
}

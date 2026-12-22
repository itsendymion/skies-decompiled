/* Party status panel renderer. The record views below all address the same
 * retail 14-byte row; ordinary inline accessors preserve its two stat groups. */
typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SpritePart {
    u8 pad_00[4];
    f32 base_y;
    u8 pad_08[4];
    f32 y;
    u8 pad_10[4];
    u32 color_14;
} SpritePart;

typedef struct Resource {
    u32 field_00;
    SpritePart *part;
    u32 field_08;
    f32 field_0C;
    f32 field_10;
    f32 x;
    f32 y;
} Resource;
typedef Resource Sprite;

typedef struct StatusRecord {
    s16 field_00;
    s16 number_02;
    s16 current_04;
    s16 maximum_06;
    s16 current_08;
    s16 maximum_0A;
    s16 status_0C;
} StatusRecord;

extern const f32 lbl_80348340;
extern const f32 lbl_80348344;
extern const f32 lbl_80348360;
extern const f32 lbl_80348364;
extern const f32 lbl_80348368;
extern const f32 lbl_80348378;
extern const f32 lbl_8034837C;
extern const f32 lbl_80348380;
extern const f32 lbl_80348384;
extern const f32 lbl_80348388;
extern const f32 lbl_8034838C;
extern const f32 lbl_80348390;
extern const f32 lbl_80348394;
extern const f32 lbl_80348398;
extern const f32 lbl_8034839C;
extern const f32 lbl_803483A0;
extern const f32 lbl_803483A4;
extern const f32 lbl_803483A8;
extern const f32 lbl_803483AC;
extern const f32 lbl_803483B0;
extern const f32 lbl_803483B4;
extern const f32 lbl_803483B8;

extern void *party_window_sprites;

extern void battle_hud_draw_number4(s16 value, f32 x, f32 y);
extern void sprite_group_emit_party_window(void *sprite, u32 arg1, u32 arg2, f32 arg3,
                        f32 arg4, f32 arg5, f32 arg6);
extern Resource *sprite_file_find_group(void *table, u32 index);
extern void packed_colour_scale_bytes(u32 packed_color, u8 *color, f32 x, f32 y);

static inline StatusRecord *get_record(u8 *records, s32 offset) {
    return (StatusRecord *)(records + offset);
}

static inline s32 get_column_offset(s8 column) {
    return column * 150;
}

void battle_status_draw_member_row(u8 *records, Sprite **sprites, s8 row, s8 column) {
    Sprite **entry;
    s32 limit;
    s32 row_base = row * 28;
    StatusRecord *ratio_record;
    s32 column_offset = get_column_offset(column);
    s32 i;
    s32 enabled_index;
    s32 y_offset;
    s32 x_offset;
    u8 color[4];
    StatusRecord *record;
    Sprite *sprite;
    Resource *resource;
    f32 display_value;
    f32 amount;

    entry = sprites + row_base;
    limit = row_base + 7;
    for (i = row_base; i < limit; i++) {
        sprite = *entry;
        sprite->x += (f32)column_offset;
        sprite_group_emit_party_window(sprite, 0, 0,
                    lbl_80348344 + lbl_80348364 * (f32)(i - row_base),
                    lbl_80348340, lbl_80348360, lbl_80348360);
        sprite->x -= (f32)column_offset;
        entry++;
    }

    /* The sprite-row index is dead; the next phase uses the record byte offset. */
    row_base = row * 14;
    record = (StatusRecord *)(records + row_base);
    battle_hud_draw_number4(record->number_02,
                lbl_80348378 + (f32)column_offset, lbl_8034837C);

    /* Retail re-derives this address after the number draw (0x800236A0). */
    record = (StatusRecord *)(records + row_base);
    display_value = lbl_80348380 + (f32)column_offset;
    battle_hud_draw_number4(record->maximum_06, display_value, lbl_80348384);
    battle_hud_draw_number4(-1, lbl_80348388 + (f32)column_offset, lbl_80348384);
    ratio_record = (StatusRecord *)(records + row_base);
    battle_hud_draw_number4(ratio_record->current_04, lbl_8034838C + (f32)column_offset,
                lbl_80348384);
    battle_hud_draw_number4(get_record(records, row_base)->maximum_0A, display_value,
                lbl_8034837C);
    battle_hud_draw_number4(-1, lbl_80348390 + (f32)column_offset, lbl_8034837C);
    battle_hud_draw_number4(get_record(records, row_base)->current_08,
                lbl_80348394 + (f32)column_offset, lbl_8034837C);
    display_value = (f32)ratio_record->current_04 / (f32)record->maximum_06;
    resource = sprite_file_find_group(party_window_sprites, 0x21);
    resource->part->y =
        resource->part->base_y + lbl_80348398 * display_value;
    packed_colour_scale_bytes(resource->part->color_14, color, lbl_80348360,
                lbl_80348360);

    if (display_value > lbl_80348368) {
        color[0] = 250;
        color[1] = (s32)(lbl_8034839C * (amount = lbl_80348360 - display_value)) + 32;
        color[2] = 250 - (s32)(lbl_803483A0 * amount);
        color[3] = 32;
    } else {
        color[0] = 250;
        color[1] = (s32)(lbl_803483A4 *
                         (amount = lbl_80348360 - lbl_803483A8 * display_value)) + 220;
        color[2] = 200 - (s32)(lbl_803483AC * amount);
        color[3] = 32;
    }

    resource->part->color_14 =
        ((u32)color[0] << 24) + ((u32)color[1] << 16) +
        ((u32)color[2] << 8) + color[3];
    resource->x += (f32)column_offset;
    display_value = lbl_803483B0 + lbl_803483B4 * (f32)row;
    sprite_group_emit_party_window(resource, 0, 1, display_value,
                lbl_80348340, lbl_80348360, lbl_80348360);
    resource->x -= (f32)column_offset;

    resource = sprite_file_find_group(party_window_sprites, 0x28);
    switch ((s8)records[row_base + 14]) {
    case 0:
        resource->part->color_14 = 0xFF20FF0A;
        break;
    case 1:
        resource->part->color_14 = 0xFFFF4020;
        break;
    case 2:
        resource->part->color_14 = 0xFFC800FF;
        break;
    case 3:
        resource->part->color_14 = 0xFF0096FF;
        break;
    case 4:
        resource->part->color_14 = 0xFFFFC800;
        break;
    case 5:
        resource->part->color_14 = 0xFFDCDCDC;
        break;
    default:
        resource->part->color_14 = 0xFFDCDCDC;
        break;
    }
    resource->x += (f32)column_offset;
    sprite_group_emit_party_window(resource, 0, 0, display_value, lbl_80348340,
                lbl_80348360, lbl_80348360);
    resource->x -= (f32)column_offset;

    for (i = 0, enabled_index = 0; i < 11; i++) {
        s16 flags = ((StatusRecord *)(records + row_base))->status_0C;
        if (flags & (1 << i)) {
            switch (i) {
            case 0: resource = sprite_file_find_group(party_window_sprites, 0x15); break;
            case 1: resource = sprite_file_find_group(party_window_sprites, 0x16); break;
            case 2: resource = sprite_file_find_group(party_window_sprites, 0x1A); break;
            case 3: resource = sprite_file_find_group(party_window_sprites, 0x18); break;
            case 4: resource = sprite_file_find_group(party_window_sprites, 0x19); break;
            case 5: resource = sprite_file_find_group(party_window_sprites, 0x1B); break;
            case 6: resource = sprite_file_find_group(party_window_sprites, 0x17); break;
            case 7: resource = sprite_file_find_group(party_window_sprites, 0x1E); break;
            case 8: resource = sprite_file_find_group(party_window_sprites, 0x20); break;
            case 9: resource = sprite_file_find_group(party_window_sprites, 0x1C); break;
            case 10: resource = sprite_file_find_group(party_window_sprites, 0x1D); break;
            }

            {
                s32 cell_x = (enabled_index % 4) * 30;
                x_offset = cell_x + column_offset;
            }
            resource->x += (f32)x_offset;
            y_offset = (enabled_index / 4) * 26;
            resource->y += (f32)y_offset;
            sprite_group_emit_party_window(resource, 0, 0, lbl_803483B8,
                        lbl_80348340, lbl_80348360, lbl_80348360);
            resource->x -= (f32)x_offset;
            resource->y -= (f32)y_offset;
            enabled_index++;
        }
    }
}

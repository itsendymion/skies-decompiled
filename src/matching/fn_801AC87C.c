typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn801AC87CPayload24 {
    u8 pad_00[0x08];
    u32 field_08;
} Fn801AC87CPayload24;

typedef struct Fn801AC87CPayload28 {
    f32 field_00;
    f32 x_04;
    f32 y_08;
} Fn801AC87CPayload28;

typedef struct Fn801AC87CPayload30 {
    u8 pad_00[0x18];
    u16 page_18;
} Fn801AC87CPayload30;

typedef struct Fn801AC87CTask {
    u8 pad_00[0x24];
    Fn801AC87CPayload24 *payload_24;
    Fn801AC87CPayload28 *payload_28;
    u8 pad_2c[0x04];
    Fn801AC87CPayload30 *payload_30;
} Fn801AC87CTask;

typedef struct Fn801AC87CSlot {
    s8 kind_00;
    s8 flag_01;
    s16 index_02;
    u8 pad_04[0x02];
} Fn801AC87CSlot;

typedef struct Fn801AC87CState {
    u8 pad_00[0x06];
    u16 count_06;
    Fn801AC87CSlot slots_08[1];
} Fn801AC87CState;

typedef struct Fn801AC87CRoot {
    u8 pad_00[0x2c];
    Fn801AC87CState *state_2c;
} Fn801AC87CRoot;

typedef struct Fn801AC87CEntry {
    u8 pad_00[0x04];
    void *text_04;
    u8 pad_08[0x20];
} Fn801AC87CEntry;

extern Fn801AC87CRoot *shop_screen_task;
extern void *lbl_802EC04C[];
extern Fn801AC87CEntry discovery_entries[];
extern const f32 lbl_8034B8D4;
extern const f32 lbl_8034B8D8;
extern const f32 lbl_8034B8DC;
extern const f32 lbl_8034B8E0;

extern void text_style_set_colour(s32 value);
extern void text_queue_at_position(s32 x, s32 y, void *text);
extern void text_queue_number(s32 x, s32 y, s32 value, s32 format);
extern void *discovery_choose_description(u16 index);
extern s32 discovery_entry_text(u16 index, u16 kind);

void discovery_list_draw_page(Fn801AC87CTask *self)
{
    s32 index;
    s32 i;

    if (self->payload_24->field_08 == 0) {
        if (shop_screen_task->state_2c->count_06 == 0) {
            text_style_set_colour(0xff201008);
            text_queue_at_position((s32)(lbl_8034B8D4 + self->payload_28->x_04),
                        (s32)(lbl_8034B8D8 + self->payload_28->y_08), lbl_802EC04C[11]);
        } else {
            for (i = 0; i < 6; i++) {
                index = shop_screen_task->state_2c->slots_08[i + self->payload_30->page_18 * 6].index_02;
                if (index != -1) {
                    if (shop_screen_task->state_2c->slots_08[i + self->payload_30->page_18 * 6].flag_01 != 0 ||
                        shop_screen_task->state_2c->slots_08[i + self->payload_30->page_18 * 6].kind_00 == 3) {
                        text_style_set_colour(0x40201008);
                    } else {
                        text_style_set_colour(0xff201008);
                    }
                    text_queue_at_position((s32)(lbl_8034B8DC + self->payload_28->x_04),
                                (s32)((lbl_8034B8D8 + self->payload_28->y_08) + (f32)(i * 0x18)),
                                discovery_choose_description(index));
                    text_queue_number((s32)(lbl_8034B8E0 + self->payload_28->x_04),
                                (s32)((lbl_8034B8D8 + self->payload_28->y_08) + (f32)(i * 0x18)),
                                discovery_entry_text(index, 0), 0xc008);
                }
            }
        }
    } else {
        if (shop_screen_task->state_2c->count_06 == 0) {
            text_style_set_colour(0xff201008);
            text_queue_at_position((s32)(lbl_8034B8D4 + self->payload_28->x_04),
                        (s32)(lbl_8034B8D8 + self->payload_28->y_08), lbl_802EC04C[12]);
        } else {
            text_style_set_colour(0xff201008);
            for (i = 0; i < 6; i++) {
                index = shop_screen_task->state_2c->slots_08[i + self->payload_30->page_18 * 6].index_02;
                if (index != -1) {
                    text_queue_at_position((s32)(lbl_8034B8DC + self->payload_28->x_04),
                                (s32)((lbl_8034B8D8 + self->payload_28->y_08) + (f32)(i * 0x18)),
                                discovery_entries[index].text_04);
                    text_queue_number((s32)(lbl_8034B8E0 + self->payload_28->x_04),
                                (s32)((lbl_8034B8D8 + self->payload_28->y_08) + (f32)(i * 0x18)),
                                discovery_entry_text(index, 1), 0xc008);
                }
            }
        }
    }
}

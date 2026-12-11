typedef unsigned char u8;

typedef struct ShipNameCaptionTaskPayload {
    u8 field_00;
    u8 pad_01;
    signed char field_02;
    u8 pad_03;
    void *field_04;
} ShipNameCaptionTaskPayload;

typedef struct ShipNameCaptionTaskRecord {
    void *field_00;
} ShipNameCaptionTaskRecord;

typedef struct ShipNameCaptionTaskState {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0xA];
    ShipNameCaptionTaskPayload *field_24;
    ShipNameCaptionTaskRecord *field_28;
} ShipNameCaptionTaskState;

extern void *ship_hud_sprites2;
extern ShipNameCaptionTaskState *ship_name_caption;

extern void *arena_allocate_tracked(int size);
extern void *sprite_file_find_group(void *arg0, int arg1);
extern void ship_name_caption_draw_frame(void);
extern void text_queue_at_position(int arg0, int arg1, void *arg2);

void ship_name_caption_task(ShipNameCaptionTaskState *arg0) {
    int state = arg0->state_19;

    switch (state) {
    case 0:
    case 0xFE:
        ship_name_caption->field_28 = arena_allocate_tracked(4);
        ship_name_caption->field_28->field_00 = sprite_file_find_group(ship_hud_sprites2, 0x35);
        ship_name_caption->field_24->field_04 = 0;
        ship_name_caption->field_24->field_02 = 0;
        arg0->state_19 = 1;
        break;
    case 1:
        if ((signed char)ship_name_caption->field_24->field_00 == 0) {
            ship_name_caption_draw_frame();
            if (ship_name_caption->field_24->field_04 != 0) {
                signed char value = ship_name_caption->field_24->field_02 == 1;
                text_queue_at_position(0x20, (short)(value * -0x64 + 0x18D), ship_name_caption->field_24->field_04);
            }
        }
        break;
    case 2:
        arg0->state_19 = 0xFF;
        break;
    case 0xFF:
        arg0->flags_18 |= 0x40;
        break;
    }
}

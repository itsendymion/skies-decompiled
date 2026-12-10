typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn801B277CPayload24 {
    u8 mode;
    u8 field_01;
    u8 field_02;
    u8 field_03;
    u16 field_04;
    u16 field_06;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
} Fn801B277CPayload24;

typedef struct Fn801B277CPayload28 {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    u32 field_1c;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2c;
    u32 field_30;
    u32 field_34;
    u32 field_38;
    u32 field_3c;
    u32 field_40;
    u32 field_44;
    u32 field_48;
    u16 field_4c;
    u16 field_4e;
    u16 field_50;
    u16 field_52;
    u16 field_54;
    u16 field_56;
} Fn801B277CPayload28;

typedef struct Fn801B277C {
    u32 field_00;
    u32 field_04;
    u32 field_08;
    u32 field_0c;
    u32 field_10;
    u32 field_14;
    u8 flags18;
    u8 state19;
    u8 field_1a[0x0a];
    Fn801B277CPayload24 *payload24;
    Fn801B277CPayload28 *payload28;
} Fn801B277C;

extern int reset_in_progress;

extern void panel_record_update_corners(Fn801B277CPayload28 *payload);
extern void panel_record_step(Fn801B277CPayload28 *payload);
extern void shop_stat_comparison_page(Fn801B277C *self);
extern int menu_input_fires(void *manager, int slot);
extern void *menu_sound_play(int index);
extern void panel_record_empty_stub(Fn801B277C *self);

void shop_stat_comparison_task(Fn801B277C *self) {
    if (reset_in_progress != 0) {
        self->state19 = 0xff;
    }

    switch (self->state19) {
    case 0:
    case 0xfe:
        if (self->payload24->mode == 1) {
            break;
        }

        panel_record_update_corners(self->payload28);
        panel_record_step(self->payload28);

        if (self->payload28->field_52 != 4) {
            shop_stat_comparison_page(self);
        }

        if (self->payload28->field_52 == 0) {
            if (menu_input_fires(0, 10) != 0) {
                self->payload24->field_10 += 1;
                if (self->payload24->field_10 == 3) {
                    self->payload24->field_10 = 0;
                }
                menu_sound_play(4);
            }
        } else if (self->payload28->field_52 == 1 ||
                   self->payload28->field_52 == 2) {
            if (menu_input_fires(0, 10) != 0) {
                self->payload24->field_10 += 1;
                self->payload24->field_10 =
                    (self->payload24->field_10 & 1) != 0;
                menu_sound_play(4);
            }
        }
        break;
    case 0xff:
        panel_record_empty_stub(self);
        self->flags18 |= 0x40;
        break;
    }
}

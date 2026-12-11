typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipListCursorPairDrawOwner {
    u8 pad[0x24];
    u8 *field_24;
} ShipListCursorPairDrawOwner;

typedef struct ShipListCursorPairDrawEvent {
    void *list;
    f32 field04;
    f32 field08;
    u32 flags;
    u32 mode;
    f32 field14;
    f32 field18;
} ShipListCursorPairDrawEvent;

extern ShipListCursorPairDrawOwner *ship_battle_list;
extern void *ship_hud_sprites2;
extern const f32 lbl_8034A4D0;
extern const f32 lbl_8034A4D4;
extern const f32 lbl_8034A4D8;
extern const f32 lbl_8034A4DC;
extern const f32 lbl_8034A4E0;

extern void *sprite_file_find_group(void *, int);
extern void ship_draw_sprite_group_context_f0(ShipListCursorPairDrawEvent *);

void ship_list_cursor_pair_draw(void) {
    *(f32 *)(ship_battle_list->field_24 + 0x34) +=
        (s8)ship_battle_list->field_24[0x33] / lbl_8034A4D0;
    if (*(f32 *)(ship_battle_list->field_24 + 0x34) < lbl_8034A4D4 ||
        lbl_8034A4D8 < *(f32 *)(ship_battle_list->field_24 + 0x34)) {
        ship_battle_list->field_24[0x33] *= -1;
        *(f32 *)(ship_battle_list->field_24 + 0x34) +=
            (s8)ship_battle_list->field_24[0x33] / lbl_8034A4D0;
    }

    if ((s8)ship_battle_list->field_24[0x32] == 1) {
        int i;
        int base;
        switch ((s8)ship_battle_list->field_24[2]) {
        case 0:
            base = 0;
            break;
        case 1:
            base = 6;
            break;
        }

        {
            for (i = 0; i < 2; i++) {
                ShipListCursorPairDrawEvent event;
                int mode;
                int offset;
                f32 opacity;

                if (i == 0) {
                    u8 *state;
                    event.list = sprite_file_find_group(ship_hud_sprites2, 0x6D);
                    state = ship_battle_list->field_24;
                    *(f32 *)((u8 *)event.list + 0x14) =
                        (f32)(((s8)state[6] - base) * 0x30 + 0x113);
                    mode = 0;
                    offset = 0;
                    opacity = lbl_8034A4D8;
                } else {
                    u8 *state;
                    event.list = sprite_file_find_group(ship_hud_sprites2, 0x6E);
                    state = ship_battle_list->field_24;
                    opacity = *(f32 *)(state + 0x34);
                    *(f32 *)((u8 *)event.list + 0x14) =
                        (f32)(((s8)state[6] - base) * 0x30 + 0x10E);
                    mode = 1;
                    offset = 2;
                }

                event.field04 = lbl_8034A4E0 * (f32)(offset + 2) +
                                 lbl_8034A4DC;
                event.field08 = lbl_8034A4D8;
                event.flags = 0;
                event.mode = mode;
                event.field14 = lbl_8034A4D8;
                event.field18 = opacity;
                ship_draw_sprite_group_context_f0(&event);
            }
        }
    }
}

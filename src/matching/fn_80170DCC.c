typedef signed short s16;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct CharacterScreenOpenConfirmRowsRecord {
    u8 pad_00[4];
    int field_04;
    u8 pad_08[4];
    u32 field_0C;
    u8 pad_10[0x14];
    int field_24;
    u8 pad_28[0x1C];
    int field_44;
} CharacterScreenOpenConfirmRowsRecord;

typedef struct CharacterScreenOpenConfirmRowsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} CharacterScreenOpenConfirmRowsNode;

typedef struct CharacterScreenOpenConfirmRowsOwner {
    u8 pad_00[0x24];
    u8 *holder_24;
} CharacterScreenOpenConfirmRowsOwner;

extern CharacterScreenOpenConfirmRowsNode *menu_screen_table[];
extern CharacterScreenOpenConfirmRowsOwner *field_menu_root;
extern u8 game_progress[];

extern const f32 lbl_8034ADA8;
extern const f32 lbl_8034ADAC;
extern const f32 lbl_8034ADB0;
extern const f32 lbl_8034ADC0;
extern const f32 lbl_8034ADC8;
extern const f32 lbl_8034ADD8;
extern const f32 lbl_8034ADB8;

extern void panel_record_start_two_axis(void *record, u16 duration, s16 field_48,
                        f32 field_0c, f32 field_10);
extern void panel_record_set_animation_state(s16 *record, s16 field_42, u16 field_48);
extern int field_menu_feature_always_on(void);

static inline CharacterScreenOpenConfirmRowsRecord *Fn80170DCCRecordFromNode(CharacterScreenOpenConfirmRowsNode *node)
{
    return (CharacterScreenOpenConfirmRowsRecord *)(node->payload_24 + 8);
}

static inline CharacterScreenOpenConfirmRowsRecord *Fn80170DCCRecordFromFirstNode(
    CharacterScreenOpenConfirmRowsNode *node)
{
    return (CharacterScreenOpenConfirmRowsRecord *)(node->payload_24 + 8);
}

void character_screen_open_confirm_rows(void)
{
    int i;
    int position;
    CharacterScreenOpenConfirmRowsOwner *owner = field_menu_root;
    CharacterScreenOpenConfirmRowsRecord *record = *(CharacterScreenOpenConfirmRowsRecord **)(owner->holder_24);

    for (i = 0; i < 4; i++) {
        if ((record->field_0C & (1u << i)) != 0) {
            if (i == record->field_04) {
                CharacterScreenOpenConfirmRowsRecord *entry =
                    Fn80170DCCRecordFromFirstNode(menu_screen_table[0x23 + i]);
                panel_record_start_two_axis(entry, 6, -1, lbl_8034ADC8,
                            lbl_8034ADD8);
                panel_record_set_animation_state((s16 *)entry, 0xF, i + 2);
            } else {
                CharacterScreenOpenConfirmRowsRecord *entry =
                    Fn80170DCCRecordFromFirstNode(menu_screen_table[0x23 + i]);
                position = (i + 1) * 0x40 + 0x3D;
                panel_record_start_two_axis(entry, 6, -1, lbl_8034ADC0,
                            (f32)position);
                panel_record_set_animation_state((s16 *)entry, 0xF, i + 2);
            }
        }
    }

    switch (record->field_44) {
    case 0:
        for (position = 0, i = 0x3D; position < 4;
             position++, i += 0x40) {
            CharacterScreenOpenConfirmRowsRecord *entry =
                Fn80170DCCRecordFromNode(menu_screen_table[0x27 + position]);

            if (position == 3) {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADA8);
                panel_record_set_animation_state((s16 *)entry, 0xF, 6);
            } else {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0,
                            (f32)i);
                panel_record_set_animation_state((s16 *)entry, 0xF, position + 1);
            }
        }

        if ((s8)game_progress[record->field_24 + 0x328] == 0 &&
            field_menu_feature_always_on() != 0) {
            CharacterScreenOpenConfirmRowsRecord *entry =
                Fn80170DCCRecordFromNode(menu_screen_table[0x36]);
            panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADAC);
            panel_record_set_animation_state((s16 *)entry, 0xF, 5);
        }
        break;

    case 1:
        for (position = 0, i = 0x3D; position < 5;
             position++, i += 0x40) {
            CharacterScreenOpenConfirmRowsRecord *entry =
                Fn80170DCCRecordFromNode(menu_screen_table[0x2B + position]);

            if (position == 4) {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, lbl_8034ADA8);
                panel_record_set_animation_state((s16 *)entry, 0xF, 6);
            } else {
                panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0,
                            (f32)i);
                panel_record_set_animation_state((s16 *)entry, 0xF, position + 1);
            }
        }
        break;

    case 2:
        for (position = 0, i = 0x3D; position < 6;
             position++, i += 0x40) {
            CharacterScreenOpenConfirmRowsRecord *entry =
                Fn80170DCCRecordFromNode(menu_screen_table[0x30 + position]);
            panel_record_start_two_axis(entry, 6, 5, lbl_8034ADB0, (f32)i);
            panel_record_set_animation_state((s16 *)entry, 0xF, position + 1);
        }
        break;
    }
}

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct SelectionEditorAnimateOpeningRecordsNode {
    u8 pad_00[0x24];
    u8 *payload_24;
} SelectionEditorAnimateOpeningRecordsNode;

typedef struct SelectionEditorAnimateOpeningRecordsRecord {
    u8 pad_00[0x1C];
    u32 flags_1C;
} SelectionEditorAnimateOpeningRecordsRecord;

typedef struct SelectionEditorAnimateOpeningRecordsOwner {
    u8 pad_00[0x24];
    SelectionEditorAnimateOpeningRecordsRecord **records_24;
} SelectionEditorAnimateOpeningRecordsOwner;

extern SelectionEditorAnimateOpeningRecordsNode *menu_screen_table[];
extern SelectionEditorAnimateOpeningRecordsOwner *field_menu_root;

extern const float lbl_8034AF44;
extern const float lbl_8034AF60;
extern const float lbl_8034AF6C;
extern const float lbl_8034AF70;

extern void panel_record_start_two_axis(void *record, int duration, int mode,
                        float first, float second);
extern void panel_record_set_animation_state(void *record, int field_42, int field_48);

void selection_editor_animate_opening_records(void)
{
    int i;
    SelectionEditorAnimateOpeningRecordsRecord *state;
    void *record;

    state = field_menu_root->records_24[0];

    record = menu_screen_table[0x37]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, 4, lbl_8034AF6C, lbl_8034AF60);
    panel_record_set_animation_state(record, 0xF, 0);

    for (i = 0; i < 6; i++) {
        if ((state->flags_1C & (1u << i)) != 0) {
            record = menu_screen_table[0x38 + i]->payload_24 + 8;
            panel_record_start_two_axis(record, 6, -1, lbl_8034AF6C, lbl_8034AF60);
            panel_record_set_animation_state(record, 0xF, 0);
        }
    }

    record = menu_screen_table[0x64]->payload_24 + 8;
    panel_record_start_two_axis(record, 6, -1, lbl_8034AF44, lbl_8034AF70);
    panel_record_set_animation_state(record, 0xF, 0);
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

/* Window transition record; layout as read by panel_record_start_two_axis. */
typedef struct MemberWindowPageAnimateRecord {
    u8 pad_00[0x04];
    f32 start_x_04;
    f32 start_y_08;
    f32 end_x_0C;
    f32 end_y_10;
    f32 step_x_14;
    f32 step_y_18;
    u8 pad_1C[0x42 - 0x1C];
    u16 duration_42;
    u8 pad_44[0x48 - 0x44];
    u16 target_48;
} MemberWindowPageAnimateRecord;

typedef struct MemberWindowPageAnimatePanel {
    u8 pad_00[0x5C];
    u32 mask_5C;
} MemberWindowPageAnimatePanel;

typedef struct MemberWindowPageAnimatePayload {
    u8 pad_00[0x08];
    MemberWindowPageAnimateRecord record_08;
    u8 pad_54[0xBC - 0x54];
    MemberWindowPageAnimatePanel *view_BC;
} MemberWindowPageAnimatePayload;

typedef struct MemberWindowPageAnimateNode {
    u8 pad_00[0x24];
    MemberWindowPageAnimatePayload *payload_24;
} MemberWindowPageAnimateNode;

typedef struct MemberWindowPageAnimateConfig {
    u8 pad_000[0x61C];
    u32 member_61C;
} MemberWindowPageAnimateConfig;

extern MemberWindowPageAnimateNode *menu_screen_table[];
extern MemberWindowPageAnimateConfig menu_page_records;

extern const f32 lbl_8034ADE4;
extern const f32 lbl_8034ADF8;
extern const f32 lbl_8034ADFC;
extern const f32 lbl_8034AE00;
extern const f32 lbl_8034AE04;
extern const f32 lbl_8034AE08;
extern const f32 lbl_8034AE0C;
extern const f32 lbl_8034AE10;
extern const f32 lbl_8034AE14;
extern const f32 lbl_8034AE18;

extern void panel_record_finish_animation(MemberWindowPageAnimateRecord *record);
extern void panel_record_set_animation_state(MemberWindowPageAnimateRecord *record, s16 duration, s16 selector);
extern void panel_record_start_two_axis(MemberWindowPageAnimateRecord *record, u16 duration, s16 target,
                        f32 end_x, f32 end_y);
extern void panel_record_reset_to_lower(MemberWindowPageAnimateRecord *record);

/*
 * Start the member-window slide transition. Mode 0 resets and opens the four
 * member windows (0x89/0x87 always, 0x8A/0x88 when the current member's bit is
 * set in the panel mask) toward their mode-0 endpoints; mode 1 slides them
 * from the mode-1 column. Window 0x64 always follows. Other modes leave the
 * endpoints unset (retail behaviour; the caller only passes 0 or 1).
 */
void member_window_page_animate(s8 member, s8 mode)
{
    MemberWindowPageAnimateConfig *config;
    s16 target;
    MemberWindowPageAnimatePanel *panel;
    MemberWindowPageAnimateRecord *record;
    f32 start0;
    f32 end0;
    f32 start1;
    f32 end1;
    f32 start2;
    f32 end2;
    f32 start3;
    f32 end3;
    f32 start4;
    f32 end4;

    config = &menu_page_records;
    panel = menu_screen_table[0x86]->payload_24->view_BC;

    switch (mode) {
    case 0:
        panel_record_reset_to_lower(&menu_screen_table[0x89]->payload_24->record_08);
        panel_record_reset_to_lower(&menu_screen_table[0x87]->payload_24->record_08);
        panel_record_reset_to_lower(&menu_screen_table[0x8A]->payload_24->record_08);
        panel_record_reset_to_lower(&menu_screen_table[0x88]->payload_24->record_08);
        start0 = lbl_8034ADF8;
        target = 4;
        end0 = lbl_8034ADFC;
        start1 = start0;
        end1 = lbl_8034AE00;
        start2 = start0;
        end2 = lbl_8034AE04;
        start3 = start0;
        end3 = lbl_8034AE08;
        start4 = lbl_8034ADE4;
        end4 = lbl_8034AE0C;
        break;
    case 1:
        start0 = lbl_8034AE10;
        target = 5;
        end0 = lbl_8034ADFC;
        start1 = start0;
        end1 = lbl_8034AE00;
        start2 = start0;
        end2 = lbl_8034AE04;
        start3 = start0;
        end3 = lbl_8034AE08;
        start4 = lbl_8034AE14;
        end4 = lbl_8034AE18;
        break;
    }

    record = &menu_screen_table[0x89]->payload_24->record_08;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, target, start0, end0);
    panel_record_set_animation_state(record, 0xA, 1);

    record = &menu_screen_table[0x87]->payload_24->record_08;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, start1, end1);
    panel_record_set_animation_state(record, 0xA, 1);

    if (panel->mask_5C & (1 << config->member_61C)) {
        record = &menu_screen_table[0x8A]->payload_24->record_08;
        panel_record_finish_animation(record);
        panel_record_start_two_axis(record, 6, target, start2, end2);
        panel_record_set_animation_state(record, 0xF, 2);

        record = &menu_screen_table[0x88]->payload_24->record_08;
        panel_record_finish_animation(record);
        panel_record_start_two_axis(record, 6, -1, start3, end3);
        panel_record_set_animation_state(record, 0xF, 2);
    }

    record = &menu_screen_table[0x64]->payload_24->record_08;
    panel_record_finish_animation(record);
    panel_record_start_two_axis(record, 6, -1, start4, end4);
    panel_record_set_animation_state(record, 0xF, 1);
}

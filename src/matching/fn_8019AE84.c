typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct SequencePanelDrawGaugeInner {
    u8 pad_00[0xC];
    f32 width_0C;
    u8 pad_10[4];
    u32 color_14;
    u8 pad_18[0x28];
    f32 width_40;
    u8 pad_44[4];
    u32 color_48;
} SequencePanelDrawGaugeInner;

typedef struct SequencePanelDrawGaugeHandle {
    u8 pad_00[4];
    SequencePanelDrawGaugeInner *inner_04;
    u8 pad_08[0xC];
    f32 x_14;
    f32 y_18;
} SequencePanelDrawGaugeHandle;

typedef struct SequencePanelDrawGaugeTask {
    u8 pad_00[0x2C];
    f32 x_2C;
    f32 y_30;
    u8 pad_34[0x40];
    f32 base_x_74;
    f32 base_y_78;
    void *slot_7C;
    void *owner_80;
    u8 pad_84[8];
    f32 depth_8C;
    f32 lift_90;
    u8 pad_94[0x28];
    s32 *state_BC;
} SequencePanelDrawGaugeTask;

typedef struct SequencePanelDrawGaugeRecord {
    u8 pad_00[0xC];
    u32 current_0C;
    u32 total_10;
    s32 kind_14;
    u8 pad_18[0x38];
} SequencePanelDrawGaugeRecord;

typedef struct SequencePanelDrawGaugeRow {
    s32 first;
    s32 second;
} SequencePanelDrawGaugeRow;

extern void *field_menu_sprites3;
extern void *field_menu_sprites2;
extern s32 sequence_gauge_row_choice;
extern s32 active_pad_index;
extern SequencePanelDrawGaugeRow sequence_gauge_rows[];
extern SequencePanelDrawGaugeRecord card_channel_records[];
extern s16 sequence_gauge_offsets[][8];
extern s8 sequence_panel_pulse_direction;
extern const f32 lbl_8034B53C;
extern f32 sequence_panel_pulse;

extern SequencePanelDrawGaugeHandle *sprite_file_find_group(void *table, s32 index);
extern void sprite_group_draw_quads_state2_default(void *arg0, f32 value0, f32 value1, void *arg1, void *arg2, f32 value2, f32 value3, s32 mode);
extern void sprite_group_emit_menu_fourth(void *arg0, f32 value0, f32 value1, void *arg1, void *arg2, f32 value2, f32 value3);

void sequence_panel_draw_gauge(SequencePanelDrawGaugeTask *task)
{
    SequencePanelDrawGaugeHandle *handles[4];
    s16 x;
    s16 y;
    SequencePanelDrawGaugeRecord *record;
    f32 ratio;
    f32 width;
    u32 color;
    s32 row;
    s16 i;
    s32 *state;
    s16 sx;
    s16 sy;

    x = (s16)task->x_2C;
    y = (s16)task->y_30;
    state = task->state_BC;
    handles[0] = sprite_file_find_group(field_menu_sprites3, 0x50);
    handles[1] = sprite_file_find_group(field_menu_sprites3, 0x51);
    switch (*state) {
    case 0:
        handles[2] = sprite_file_find_group(field_menu_sprites2, 0x69);
        handles[3] = sprite_file_find_group(field_menu_sprites3, 0x4F);
        break;
    case 1:
        handles[2] = sprite_file_find_group(field_menu_sprites3, 0x4F);
        handles[3] = sprite_file_find_group(field_menu_sprites2, 0x69);
        break;
    }
    sx = x + sequence_gauge_offsets[*state][0];
    sy = y + sequence_gauge_offsets[*state][1];
    handles[0]->x_14 = sx;
    handles[0]->y_18 = sy;
    sx = x + sequence_gauge_offsets[*state][2];
    sy = y + sequence_gauge_offsets[*state][3];
    handles[1]->x_14 = sx;
    handles[1]->y_18 = sy;
    if (sequence_gauge_row_choice == 0) {
        row = sequence_gauge_rows[active_pad_index].first;
    } else {
        row = sequence_gauge_rows[active_pad_index].second;
    }
    record = &card_channel_records[row];
    /* Empty then-arm: retail reuses the 0x30/0x28 conversion slots (frame 0x60). */
    if (record->total_10 == 0) {
    } else {
        ratio = (f32)record->current_0C / (f32)record->total_10;
    }
    switch (record->kind_14) {
    case 11:
        color = 0xFF0080FF;
        break;
    case 12:
    case 13:
        color = 0xFFFF8000;
        break;
    case 9:
        sequence_panel_pulse = 0.06666667f * (f32)sequence_panel_pulse_direction + sequence_panel_pulse;
        if (sequence_panel_pulse < 0.0f || 1.0 < sequence_panel_pulse) {
            sequence_panel_pulse_direction *= -1;
            sequence_panel_pulse += 0.06666667f * (f32)sequence_panel_pulse_direction;
        }
        ratio = sequence_panel_pulse;
        color = 0xFFFF80FF;
        break;
    default:
        color = 0;
        break;
    }
    width = 200.0f * ratio + lbl_8034B53C;
    handles[1]->inner_04->width_0C = width;
    handles[1]->inner_04->width_40 = width;
    handles[1]->inner_04->color_14 = color;
    handles[1]->inner_04->color_48 = color;
    sx = x + sequence_gauge_offsets[*state][4];
    sy = y + sequence_gauge_offsets[*state][5];
    handles[2]->x_14 = sx;
    handles[2]->y_18 = sy;
    sx = x + sequence_gauge_offsets[*state][6];
    sy = y + sequence_gauge_offsets[*state][7];
    handles[3]->x_14 = sx;
    handles[3]->y_18 = sy;
    for (i = 0; i < 4; i++) {
        if (*state + 2 == i) {
            sprite_group_draw_quads_state2_default(handles[i], 10.0f * (f32)(i + 1) + task->base_x_74, task->base_y_78, task->owner_80, task->slot_7C, 1.0f, task->depth_8C + task->lift_90, 1);
        } else {
            sprite_group_emit_menu_fourth(handles[i], 10.0f * (f32)(i + 1) + task->base_x_74, task->base_y_78, task->owner_80, task->slot_7C, 1.0f, task->depth_8C + task->lift_90);
        }
    }
}

typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct ShipRecordUpdateFromInputRow {
    s32 mode_00;
    s32 slot_04;
    u8 pad_08[8];
    s32 byte_10;
    u8 pad_14[8];
} ShipRecordUpdateFromInputRow;

typedef struct ShipRecordUpdateFromInputInput {
    s32 kind_00;
    s32 index_04;
    s32 value_08;
    u8 pad_0C[8];
    ShipRecordUpdateFromInputRow rows_14[4];
} ShipRecordUpdateFromInputInput;

typedef struct ShipRecordUpdateFromInputEntry {
    s16 mode_00;
    u8 pad_02[2];
    s32 field_04;
    s32 field_08;
    u8 pad_0C[4];
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
    u8 pad_28[8];
    s8 byte_30;
    u8 pad_31[3];
} ShipRecordUpdateFromInputEntry;

typedef struct ShipRecordUpdateFromInputFrame {
    ShipRecordUpdateFromInputEntry entries[4];
} ShipRecordUpdateFromInputFrame;

/* Per-row view of the ship's 0xA00-byte battle record (rows 0/1 are the
 * main/sub cannons): the four 0xA8-byte row records are addressed from the
 * record base, so the fields keep their record offsets. */
typedef struct ShipRecordUpdateFromInputSlot {
    u8 pad_00[0x3A];
    s16 state_3A;
    u8 pad_3C[6];
    s16 mode_42;
    void *pointer_44;
    s16 count_48;
    s16 timer_4A;
    u8 pad_4C[0x5C];
} ShipRecordUpdateFromInputSlot;

typedef struct ShipRecordUpdateFromInputMark {
    u8 flag_00;
    u8 value_01;
} ShipRecordUpdateFromInputMark;

typedef struct ShipRecordUpdateFromInputShip {
    u32 owner_00;
    u8 pad_04[4];
    ShipRecordUpdateFromInputInput *input_08;
    u8 pad_0C[2];
    s16 side_0E;
    s16 kind_10;
    s16 index_12;
    s16 kind_changed_14;
    s16 index_changed_16;
    u8 pad_18[4];
    s32 handle_1C;
    u8 pad_20[4];
    s16 flag_24;
    u8 pad_26[2];
    s32 handle_28;
    s16 field_2C;
    s16 timer_2E;
    s16 flag_30;
    u8 pad_32[0x2AA];
    ShipRecordUpdateFromInputFrame frames_2DC[8];
    u8 pad_95C[0x4C];
    s32 timer_9A8;
    s32 handle_9AC;
    s32 timer_9B0;
    s32 handle_9B4;
    s32 timer_9B8;
    s32 value_9BC;
    ShipRecordUpdateFromInputMark marks_9C0[10];
    f32 field_9D4;
    f32 field_9D8;
} ShipRecordUpdateFromInputShip;

extern char ship_no_main_cannon_message[];
extern char ship_no_sub_cannon_message[];
extern f32 lbl_8034A7D8;

extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void ship_record_classify_slots(ShipRecordUpdateFromInputMark *marks);
extern void ship_impact_spell_spawn_effect(s32 handle, u32 owner, s32 side);
extern s32 ship_impact_spell_pcm_number(s32 slot);
extern s32 ship_impact_spell_effect_number(s32 handle);
extern void ship_attachment_attach_resource(void *target, s32 value);
extern void ship_smode_effect_spawn(s32 kind, u32 owner, s32 side);
extern void ship_smode_read_bytes(s32 index, s32 *values, s32 *second, s32 *third);
extern s32 ship_smode_enabled_effect_number(s32 index);
extern s32 ship_smode_effect_number(s32 kind, s32 value);
extern void ship_model_loader_start(s32 handle);
extern void ship_numbered_effect_spawn(s32 handle, u32 owner, s32 side);
extern void ship_pcm_stream_prepare(s32 handle);
extern void ship_sound_bank_select(s32 kind, s32 value);
extern void ship_aim_relative_angles(f32 amount, s32 side, s32 other, f32 *first, f32 *second);
extern void ship_diagnostic_format(char *message, s32 value);

void ship_record_update_from_input(void *arg)
{
    ShipRecordUpdateFromInputInput *input;
    s32 any_changed;
    ShipRecordUpdateFromInputShip *ship;
    s32 k;
    ShipRecordUpdateFromInputSlot *slot;
    ShipRecordUpdateFromInputInput *cursor;
    ShipRecordUpdateFromInputEntry *previous;
    s32 i;
    ShipRecordUpdateFromInputEntry *entry;
    s32 result_a;
    s32 result_b;
    s32 chosen;
    s32 changed;
    s16 previous_kind;
    s16 previous_index;
    s32 handle;
    s32 values[4];
    s32 second;
    s32 third;
    s32 mark;

    ship = arg;
    result_a = 0;
    result_b = 0;
    chosen = 0;
    any_changed = 0;
    entry = ship->frames_2DC[0].entries;
    input = ship->input_08;
    for (k = 7; k >= 1; k--) {
        memcpy(&ship->frames_2DC[k], &ship->frames_2DC[k - 1], sizeof(ShipRecordUpdateFromInputFrame));
    }

    previous_kind = ship->kind_10;
    previous_index = ship->index_12;
    ship->kind_10 = input->kind_00;
    ship->index_12 = input->index_04;
    if (ship->flag_30 != 0 && ship->timer_2E == 0) {
        ship->field_2C = 1;
        ship->timer_2E = 12;
    }
    ship->flag_30 = 0;
    ship->kind_changed_14 = 0;
    ship->index_changed_16 = 0;
    if (ship->kind_10 != previous_kind) {
        ship->kind_changed_14 = 1;
    }
    if (ship->index_12 != previous_index) {
        ship->index_changed_16 = 1;
    }

    if (ship->kind_changed_14 != 0 && (input->kind_00 == 4 || input->kind_00 == 5 || input->kind_00 == 6) &&
        input->index_04 >= 7 && input->index_04 <= 0x1A) {
        ship->marks_9C0[0].flag_00 = 1;
        handle = ship_smode_enabled_effect_number(input->index_04);
        if (handle != 0) {
            ship->handle_9AC = handle;
            ship->timer_9A8 = 1;
        }
        ship_smode_read_bytes(input->index_04, values, &second, &third);
        if (second >= 0) {
            ship->value_9BC = second + 3000000;
            ship->timer_9B8 = 9;
        }
        if (values[0] >= 0) {
            ship->handle_9B4 = values[0];
            ship->timer_9B0 = 9;
        }
    }
    if ((ship->kind_changed_14 != 0 || ship->index_changed_16 != 0) && input->kind_00 == 1 &&
        (input->index_04 == 3 || input->index_04 == 2)) {
        ship->marks_9C0[0].flag_00 = 1;
    }
    if (ship->kind_changed_14 != 0) {
        result_a = ship_smode_effect_number(input->kind_00, input->value_08);
    }

    memset(entry, 0, sizeof(ShipRecordUpdateFromInputFrame));
    slot = (ShipRecordUpdateFromInputSlot *)ship;
    /* The row cursor walks the input in whole-row steps and reads the row
     * through the header's first row slot. */
    cursor = input;
    previous = entry;
    for (i = 0; i < 4; i++) {
        entry->mode_00 = cursor->rows_14[0].mode_00;
        changed = 0;
        if (entry->mode_00 != previous[4].mode_00) {
            changed = 1;
        }
        switch (entry->mode_00) {
        case 1:
            entry->field_04 = 1;
            if (i == 0 || i == 1) {
                switch (slot->mode_42) {
                case 1:
                    if (slot->state_3A == 0 && slot->pointer_44 == 0) {
                        if (i == 0) {
                            ship_diagnostic_format(ship_no_main_cannon_message, ship->side_0E);
                        }
                        if (i == 1) {
                            ship_diagnostic_format(ship_no_sub_cannon_message, ship->side_0E);
                        }
                    }
                    slot->mode_42 = 2;
                    break;
                case 2:
                    slot->mode_42 = 0;
                    break;
                }
            }
            if (changed) {
                any_changed = 1;
                entry->field_08 = 1;
                slot->mode_42 = 1;
                if (cursor->rows_14[0].slot_04 != -1) {
                    ship->handle_9AC = ship_impact_spell_effect_number(cursor->rows_14[0].slot_04);
                    ship->timer_9A8 = 1;
                    ship->handle_9B4 = ship_impact_spell_pcm_number(cursor->rows_14[0].slot_04);
                    ship->timer_9B0 = 9;
                    mark = 1;
                } else {
                    mark = i + 2;
                }
                ship->marks_9C0[mark].flag_00 = 1;
                ship->marks_9C0[mark].value_01 = cursor->rows_14[0].byte_10;
            }
            break;
        case 2:
            if (previous[4].field_18 == 0) {
                entry->field_10 = 1;
                if (changed) {
                    entry->field_14 = 1;
                }
                if (slot->count_48 != 0) {
                    if (slot->timer_4A != 0) {
                        slot->timer_4A--;
                        if (slot->timer_4A == 0) {
                            entry->field_18 = 1;
                            entry->field_1C = 1;
                        }
                    }
                    if (entry->field_14 != 0) {
                        slot->timer_4A = slot->count_48;
                    }
                }
            } else {
                entry->field_18 = 1;
            }
            break;
        case 3:
            entry->field_20 = 1;
            if (changed) {
                entry->field_24 = 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            entry->byte_30 = entry->mode_00 - 3;
            if (entry->field_20 == 0) {
                entry->field_04 = 1;
                if (changed) {
                    entry->field_08 = 1;
                    any_changed = 1;
                    slot->mode_42 = 1;
                }
            }
            break;
        case 8:
        case 9:
        case 10:
        case 11:
            entry->byte_30 = entry->mode_00 - 7;
            entry->field_10 = 1;
            if (changed) {
                entry->field_14 = 1;
            }
            break;
        }
        slot++;
        cursor = (ShipRecordUpdateFromInputInput *)((u8 *)cursor + sizeof(ShipRecordUpdateFromInputRow));
        previous++;
        entry++;
    }

    if (ship->timer_9B0 != 0) {
        ship->timer_9B0--;
        if (ship->timer_9B0 == 0) {
            ship_pcm_stream_prepare(ship->handle_9B4);
            ship->handle_9B4 = -1;
        }
    }
    if (ship->timer_9B8 != 0) {
        ship->timer_9B8--;
        if (ship->timer_9B8 == 0) {
            ship_sound_bank_select(3, ship->value_9BC);
            ship->value_9BC = 0;
        }
    }
    if (ship->timer_9A8 != 0) {
        ship->timer_9A8--;
        if (ship->timer_9A8 == 0) {
            ship_model_loader_start(ship->handle_9AC);
            ship->handle_9AC = 0;
        }
    }
    if (ship->flag_24 != 0 && ship->handle_28 != -1) {
        result_b = ship_impact_spell_effect_number(ship->handle_28);
        ship_impact_spell_spawn_effect(ship->handle_28, ship->owner_00, ship->side_0E);
    }
    if (ship->handle_1C != 0) {
        ship_numbered_effect_spawn(ship->handle_1C, ship->owner_00, ship->side_0E);
    }
    if (result_b != 0) {
        chosen = result_b;
    }
    if (result_a != 0) {
        chosen = result_a;
    }
    if (chosen != 0) {
        ship_attachment_attach_resource(&ship->pad_95C, chosen);
    }
    if (ship->kind_changed_14 != 0) {
        ship_smode_effect_spawn(input->kind_00, ship->owner_00, ship->side_0E);
    }
    if (any_changed) {
        ship_aim_relative_angles(lbl_8034A7D8, ship->side_0E, ship->side_0E ^ 1, &ship->field_9D4, &ship->field_9D8);
    }
    ship_record_classify_slots(ship->marks_9C0);
}

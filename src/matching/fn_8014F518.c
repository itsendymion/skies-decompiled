typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipRecordClassifySlotsSelf {
    s8 slots[0xE];
    char pad_0E[0x2];
    s16 side;
    char pad_12[0x2];
    s32 angle;
    s32 value18;
    s32 out0;
    s32 out1;
    s16 direction;
    s16 result;
    s8 pending;
    s8 flag;
    char pad_2A[0x2];
    s32 selected;
} ShipRecordClassifySlotsSelf;

extern const f32 lbl_8034A7DC;

extern void ship_aim_relative_angles(s32 arg0, s32 index, s32 *out0, s32 *out1, f32 value);
extern void ship_records_clear_pending_flags(void);
extern s32 ship_pick_slot_facing_farthest(s32 arg0, s32 arg1);
extern void ship_owner_mark_output_pending(s32 arg0, s32 arg1);
extern void ship_hit_cells_set_selector(s32 arg0, s32 arg1);

void ship_record_classify_slots(ShipRecordClassifySlotsSelf *self) {
    s32 i;
    s32 first;
    s32 count;
    s8 *slot;
    s32 angle;

    first = -1;
    count = 0;
    ship_aim_relative_angles(self->side, self->side ^ 1, &self->out0, &self->out1, lbl_8034A7DC);

    if (self->flag == 0) {
        return;
    }
    if (self->pending != 0) {
        return;
    }

    self->pending = 1;
    slot = self->slots;
    for (i = 0; i < 7; i++) {
        if (*slot != 0) {
            if (first < 0) {
                first = i;
            }
            count++;
        }
        slot += 2;
    }

    if (count == 0) {
        self->selected = 6;
        return;
    }

    angle = self->angle;
    if (angle >= 0x1555) {
        if (angle <= 0x6AAA) {
            self->direction = 0;
        } else {
            self->direction = 3;
        }
    } else {
        if (angle <= -0x1555) {
            if (angle <= -0x6AAA) {
                self->direction = 3;
            } else {
                self->direction = 1;
            }
        } else {
            self->direction = 2;
        }
    }

    ship_records_clear_pending_flags();
    self->result = ship_pick_slot_facing_farthest(self->side ^ 1, self->value18);
    ship_owner_mark_output_pending(self->side ^ 1, self->result);
    ship_hit_cells_set_selector(self->side ^ 1, self->result);

    if (count == 1) {
        self->selected = first;
    } else {
        self->selected = 7;
    }
}

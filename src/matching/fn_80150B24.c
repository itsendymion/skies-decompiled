typedef signed int s32;

extern const float lbl_8034A810;
extern const float lbl_8034A814;
extern const float lbl_8034A818;
extern const float lbl_8034A81C;

typedef struct ShipCameraArmFollowUpShotEntry {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    signed char *field_18;
} ShipCameraArmFollowUpShotEntry;

typedef struct ShipCameraArmFollowUpShotState {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    char pad_10[0x0C];
    s32 field_1C;
    ShipCameraArmFollowUpShotEntry entries[2];
    s32 field_58;
    s32 field_5C;
    s32 field_60;
    s32 field_64;
    s32 field_68;
} ShipCameraArmFollowUpShotState;

extern float ship_direction_negated_submit(void *first, void *second, float first_angle,
                         float second_angle);

void ship_camera_arm_follow_up_shot(ShipCameraArmFollowUpShotState *state, s32 index, s32 first, s32 second)
{
    ShipCameraArmFollowUpShotEntry *entry;
    float limit;
    float distance;
    s32 ticks;

    state->field_58 = 0;
    state->field_5C = 0;
    entry = &state->entries[index];

    switch (entry->field_04) {
    case 0:
    case 4:
    case 6:
        return;
    }

    distance = ship_direction_negated_submit((void *)0, (void *)1, lbl_8034A810,
                           lbl_8034A814);

    switch (entry->field_04) {
    case 1:
    case 2:
    case 3:
    case 7:
        limit = lbl_8034A814;
        break;
    case 5:
        limit = lbl_8034A818;
    }

    ticks = (s32)(lbl_8034A81C * distance / limit / lbl_8034A818);
    state->field_58 = ticks;
    state->field_58 = state->field_58 > 10 ? state->field_58 : 10;
    state->field_58 = state->field_58 < 44 ? state->field_58 : 44;

    if (entry->field_04 == 7) {
        entry->field_18[entry->field_04 * 2 + 1] = 1;
    }

    if (entry->field_18[entry->field_04 * 2 + 1] != 0) {
        state->field_60 = first;
    } else {
        state->field_60 = second;
    }
    state->field_68 = (s32)entry;
}

typedef signed int s32;

typedef struct ShipCameraStateRegisterInput {
    s32 field_00;
    s32 field_04;
    s32 field_08;
    s32 field_0C;
    s32 field_10;
    s32 field_14;
    s32 field_18;
    s32 field_1C;
    s32 field_20;
    s32 field_24;
} ShipCameraStateRegisterInput;

extern char ship_camera_state_error[];
extern void ship_diagnostic_format(char *message, s32 value);

void ship_camera_state_register(s32 *state, ShipCameraStateRegisterInput *input)
{
    s32 *entry;

    if (input->field_00 >= 0x80) {
        ship_diagnostic_format(ship_camera_state_error, input->field_00);
        return;
    }
    if (input->field_00 <= 0) {
        return;
    }

    entry = state + input->field_00 * 13 + 1;
    entry[1] = input->field_00;
    entry[0] = 1;
    entry[4] = input->field_04;
    entry[5] = input->field_08;
    entry[6] = input->field_0C;
    entry[7] = input->field_10;
    entry[8] = input->field_14;
    entry[9] = input->field_18;
    entry[10] = input->field_1C;
    entry[11] = input->field_20;
    entry[12] = input->field_24;

    if (entry[5] != 0) {
        entry[2]++;
    }
    if (entry[6] != 0) {
        entry[2]++;
    }
    if (entry[7] != 0) {
        entry[2]++;
    }
    if (entry[8] != 0) {
        entry[2]++;
    }
    if (entry[9] != 0) {
        entry[2]++;
    }
    if (entry[10] != 0) {
        entry[2]++;
    }
    if (entry[11] != 0) {
        entry[2]++;
    }
    if (entry[12] != 0) {
        entry[2]++;
    }
}

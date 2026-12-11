typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ShipAutoCameraCommandValueInput {
    char pad_00[0x24];
    s16 index_24;
    s16 index_26;
} ShipAutoCameraCommandValueInput;

typedef struct ShipAutoCameraCommandValueRecord {
    char pad_000[0xC];
    s32 active_0C;
    char pad_010[0x214 - 0x10];
} ShipAutoCameraCommandValueRecord;

extern char ship_camera_command_error[];
extern char ship_camera_value_error[];
extern void ship_diagnostic_format(char *message, s32 value);
extern s32 game_rand(void);

/*
 * state word 0 points at an array of 0x214-byte records; words 1..0x680 are
 * 128 thirteen-word entries (see ship_camera_state_register), followed by the cached command
 * (0x1A04), selection mode (0x1A08), selection index (0x1A0C) and selected
 * value (0x1A10).  Entry word 4 is the selection mode, words 5..12 the values.
 */
s32 ship_auto_camera_command_value(s32 *state, s32 command, ShipAutoCameraCommandValueInput *input)
{
    s32 index = 0;
    s32 *entry;
    s32 value;

    state[0x682] = 0;
    state[0x683] = 0;

    if (command == 0) {
        return 0;
    }
    if (command >= 0x80) {
        ship_diagnostic_format(ship_camera_command_error, command);
        return 0;
    }

    state[0x681] = command;
    entry = state + command * 13 + 1;
    if (entry[0] == 0) {
        return 0;
    }

    value = entry[5];
    switch (entry[4]) {
    case 1:
        index = 0;
        break;
    case 2:
        index = input->index_24;
        break;
    case 4:
        index = input->index_26;
        break;
    case 3: {
        s32 repeats = 0;
        s32 i;

        for (i = 0; i < 8; ++i) {
            if (value == entry[i + 5]) {
                ++repeats;
            }
            value = entry[i + 5];
        }
        if (repeats != 0) {
            index = (s32)((f32)repeats * ((1.0f / 32768.0f) * (f32)game_rand()));
        } else {
            index = 0;
        }
        break;
    }
    }

    value = entry[index + 5];
    state[0x682] = entry[4];
    state[0x683] = index;
    if (value != 0 &&
        ((ShipAutoCameraCommandValueRecord *)(void *)state[0])[value].active_0C == 0) {
        ship_diagnostic_format(ship_camera_value_error, value);
        return 0;
    }
    state[0x684] = value;
    return value;
}

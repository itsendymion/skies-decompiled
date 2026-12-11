typedef signed short s16;
typedef unsigned int u32;

typedef struct StatusWindowChooseBlinkColoursRecord {
    unsigned char pad_00[0x1C];
    u32 flags_1C;
} StatusWindowChooseBlinkColoursRecord;

extern StatusWindowChooseBlinkColoursRecord *battle_members[];
extern void status_window_blend_blink_colours(u32 *colors, s16 value, u32 alpha);

void status_window_choose_blink_colours(u32 *colors, s16 index, s16 value, u32 alpha)
{
    StatusWindowChooseBlinkColoursRecord *record;
    u32 values[5];
    u32 mask;
    s16 count;
    int i;

    count = 0;
    record = battle_members[index];
    if ((record->flags_1C & 0x10) != 0) {
        status_window_blend_blink_colours(colors, value, alpha);
        return;
    }

    values[0] = 0;
    if ((record->flags_1C & 0x4) != 0) {
        count++;
        values[count] = 0x0000FF00;
    }
    if ((record->flags_1C & 0x8) != 0) {
        count++;
        values[count] = 0x00FFFF00;
    }
    if ((record->flags_1C & 0x40) != 0) {
        count++;
        values[count] = 0x000064FF;
    }
    if ((record->flags_1C & 0x1) != 0) {
        count++;
        values[count] = 0x00FF00FF;
    }

    mask = alpha << 24;
    for (i = 0; i <= count; i++) {
        values[i] |= mask;
    }

    if (count == 1) {
        colors[0] = values[1];
        colors[1] = values[1];
        colors[2] = values[1];
        colors[3] = values[1];
    } else if (count == 2) {
        colors[0] = values[1];
        colors[1] = values[1];
        colors[2] = values[2];
        colors[3] = values[2];
    } else if (count == 3) {
        colors[0] = values[1];
        colors[1] = values[2];
        colors[2] = values[3];
        colors[3] = values[0];
    } else if (count == 4) {
        colors[0] = values[1];
        colors[1] = values[2];
        colors[2] = values[3];
        colors[3] = values[4];
    } else {
        colors[0] = values[0];
        colors[1] = values[0];
        colors[2] = values[0];
        colors[3] = values[0];
    }
}

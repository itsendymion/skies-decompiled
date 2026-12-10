typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct Record8024E788 {
    s32 flags;
    u16 field_04;
    u16 field_06;
    u16 field_08;
    u16 field_0A;
    u16 field_0C;
    u16 field_0E;
    u16 field_10;
    u16 field_12;
    s32 field_14;
    u32 field_18;
    u32 field_1C;
    u32 field_20;
    u32 field_24;
    u32 field_28;
    u32 field_2C;
    u32 field_30;
    u32 field_34;
    u32 field_38;
} Record8024E788;

void fn_8024E788(Record8024E788 *source, Record8024E788 *destination,
                 u16 horizontal, u16 vertical)
{
    u16 horizontal2 = horizontal * 2;
    u16 vertical2 = vertical * 2;

    if (source != destination) {
        *destination = *source;
    }

    destination->field_04 = source->field_04 - horizontal2;
    destination->field_06 = source->field_06 -
                            ((u32)vertical2 * source->field_06) /
                            source->field_08;

    if (source->field_14 == 0 && (source->flags & 2) != 2) {
        destination->field_08 = source->field_08 - vertical;
    } else {
        destination->field_08 = source->field_08 - vertical2;
    }

    destination->field_0E = source->field_0E - horizontal2;
    destination->field_10 = source->field_10 - vertical2;
    destination->field_0A = source->field_0A + horizontal;
    destination->field_0C = source->field_0C + vertical;
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct Fn800CC3D4Entry {
    u16 value_00;
    u16 duration_02;
    u8 pad_04[4];
} Fn800CC3D4Entry;

typedef struct Fn800CC3D4Sequence {
    s16 count_00;
    s16 mode_02;
    Fn800CC3D4Entry entries_04[1];
} Fn800CC3D4Sequence;

typedef struct Fn800CC3D4Owner {
    u8 pad_000[0x180];
    s32 field_180;
    u8 pad_184[0x78];
    s16 field_1FC;
} Fn800CC3D4Owner;

extern s32 game_rand(void);
extern f32 lbl_80349270;

s32 spawner_burst_advance(Fn800CC3D4Owner *owner, Fn800CC3D4Sequence *sequence) {
    s32 result = 1;
    s16 index;
    Fn800CC3D4Entry *entry;

    owner->field_1FC++;
    index = owner->field_1FC;

    if (sequence->count_00 <= index) {
        switch (sequence->mode_02) {
        case 0:
            owner->field_1FC = sequence->count_00 - 1;
            break;
        case 1:
            owner->field_1FC = 0;
            break;
        default:
            owner->field_1FC = sequence->count_00 - 1;
            result = 0;
            break;
        }
    }

    entry = sequence->entries_04;
    entry += owner->field_1FC;
    owner->field_180 = entry->value_00;

    if (entry->duration_02 != 0) {
        owner->field_180 +=
            (s32)(entry->duration_02 * (lbl_80349270 * game_rand()));
    }

    return result;
}

typedef signed int s32;
typedef signed short s16;
typedef unsigned short u16;
typedef float f32;

typedef struct StickSectorRelativeToActorObj {
    unsigned char pad_00[0x48];
    s32 angle_48;
} StickSectorRelativeToActorObj;

typedef struct StickSectorRelativeToActorController {
    unsigned char pad_00[0x14];
    s16 field_14;
    s16 field_16;
} StickSectorRelativeToActorController;

extern StickSectorRelativeToActorController *pad_record_table[];
extern f32 lbl_80349D6C;
extern f32 lbl_80349D70;

extern double fn_802629B0(f32 y, f32 x);
extern f32 math_signed_sqrt(double value);

/*
 * Classify controller 0's stick direction relative to the actor heading and the
 * camera angle into four 90-degree sectors (0..3); -1 inside the dead zone.
 */
s32 stick_sector_relative_to_actor(StickSectorRelativeToActorObj *arg0, s32 arg1) {
    s32 angle;
    s32 heading;

    /* atan2 in radians * 65536/2pi = 16-bit angle; +0x14/+0x16 are the stick x/y. */
    angle = (s32)(lbl_80349D6C * (f32)fn_802629B0(-pad_record_table[0]->field_16, pad_record_table[0]->field_14));
    heading = (u16)((arg0->angle_48 - arg1 - 0x4000) - angle);

    /* Stick magnitude must exceed 10.0. */
    if (math_signed_sqrt(((f32)pad_record_table[0]->field_14 * (f32)pad_record_table[0]->field_14) +
                   ((f32)-pad_record_table[0]->field_16 * (f32)-pad_record_table[0]->field_16)) > lbl_80349D70) {
        if (heading < 0x2000 || heading >= 0xE000) {
            return 0;
        }
        if (heading >= 0x2000 && heading < 0x6000) {
            return 1;
        }
        if (heading >= 0x6000 && heading < 0xA000) {
            return 2;
        }
        if (heading >= 0xA000 && heading < 0xE000) {
            return 3;
        }
    }

    return -1;
}

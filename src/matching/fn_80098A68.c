typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;
typedef struct MotionRecord {
    u8 pad00[2];
    s16 accumulator;
    u8 pad04[0x88];
    f32 value8C;
    f32 value90;
    u8 pad94[0x20];
} MotionRecord;

extern const f32 lbl_80348BEC;
extern const f32 lbl_80348BF0;
extern const f32 lbl_80348C18;
extern const f32 lbl_80348C1C;
extern const f32 lbl_80348C24;
extern s32 game_rand(void);

void effect_records_advance_angle(MotionRecord *records, s32 count, f32 *config)
{
    f32 rateZ;
    f32 rateX;
    f32 randomZ;
    f32 randomX;
    f32 sign;
    s32 i;

    rateX = config[0];
    rateZ = config[2];
    randomZ = config[3];
    randomX = config[1];
    sign = lbl_80348C18;
    if (rateX < lbl_80348BF0) {
        sign = lbl_80348C1C;
        rateX = -rateX;
    }
    if (rateZ < lbl_80348BF0) {
        sign = lbl_80348C1C;
        rateZ = -rateZ;
    }
    for (i = 0; i < count; i++, records++) {
        if (rateZ != lbl_80348BF0) {
            records->accumulator += (s32)((lbl_80348C18 * records->value90 + lbl_80348C24) / rateZ);
        }
        if (randomZ != lbl_80348BF0) {
            records->accumulator += (short)(randomZ * (lbl_80348BEC * (f32)game_rand()));
        }
        if (rateX != lbl_80348BF0) {
            records->accumulator += (s32)((sign * records->value8C + lbl_80348C24) / rateX);
        }
        if (randomX != lbl_80348BF0) {
            records->accumulator += (short)(randomX * (lbl_80348BEC * (f32)game_rand()));
        }
    }
}

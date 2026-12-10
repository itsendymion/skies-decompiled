typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct Record {
    u8 pad_000[0x1FC];
    s16 countdown_1FC;
    u8 pad_1FE[2];
    s16 first_200;
    s16 second_202;
    u8 pad_204[0x22E - 0x204];
    u16 remaining_22E;
    u16 delay_230;
} Record;

typedef struct Output {
    u8 pad_000[0x48];
    f32 speed_48;
    f32 value_4C;
    u8 pad_050[0x5C - 0x50];
    s16 frame_5C;
    u8 pad_05E[0x68 - 0x5E];
    u16 frame_limit_68;
    u8 pad_06A[2];
    s16 finish_6C;
    u8 pad_06E;
    s8 state_6F;
    u8 pad_070[0x108 - 0x70];
    void *source_108;
    u8 pad_10C[4];
    void *current_110;
} Output;

extern const double lbl_80348EC8;
extern const f32 lbl_80348ED8;
extern f32 angle_cosine_16bit(s32 angle);

#pragma fp_contract on
void radial_mesh_pulse_step(Record *record, Output *output) {
    s32 first;
    s32 second;
    s16 frame;
    f32 cosine;
    f32 delta;

    output->frame_5C++;
    first = record->first_200;
    second = record->second_202;
    if (output->frame_5C >= output->frame_limit_68 * 2) {
        output->frame_5C = 0;
    }

    frame = output->frame_5C;
    cosine = angle_cosine_16bit((s32)(lbl_80348EC8 * (output->speed_48 * frame)));
    delta = lbl_80348ED8 * (f32)(first - second);
    cosine = delta * cosine;
    output->value_4C = lbl_80348ED8 * (f32)(first + second) + cosine;

    if (output->finish_6C != 0) {
        if (record->countdown_1FC == 0) {
            output->frame_5C = 0;
            record->delay_230 = 0;
            output->state_6F = 2;
            output->current_110 = output->source_108;
            record->countdown_1FC = 0;
            record->remaining_22E = 1;
        } else {
            record->countdown_1FC--;
        }
    }
}

#include "src/matching/CARDTypes.h"

typedef struct DecodeParameters {
    u8 *input_address;
    u32 input_length;
    u32 aram_address;
    u8 *output_address;
} DecodeParameters;

s32 fn_80245D34(s32 channel, u32 data, void *buffer, s32 length,
                s32 mode);
s32 fn_80245E78(void);
s32 EXIUnlock(s32 channel);
void fn_80248C94(s32 channel, s32 result);
s32 fn_80244CF8(s32 channel, u8 *status);
s32 fn_80263E80(s32 channel);

static inline u32 exnor(u32 data, u32 shift)
{
    u32 feedback;
    u32 value;
    u32 index;

    value = data;
    for (index = 0; index < shift; index++) {
        feedback = ~(value ^ (value << 7) ^ (value << 15)
                     ^ (value << 23));
        value = (value << 1) | ((feedback >> 30) & 2);
    }
    return value;
}

void fn_80246B04(void *task_pointer)
{
    u8 read_buffer[64];
    u32 data;
    s32 dummy;
    s32 read_length;
    u32 shift;
    u8 status;
    u32 value;
    u32 feedback;
    u32 answer;
    s32 channel;
    CARDControl *card;
    s32 result;
    DSPTaskInfo *task;
    DecodeParameters *parameters;
    u8 *input;
    u8 *output;

    task = task_pointer;
    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80318360[channel];
        if (&card->task == task) {
            break;
        }
    }

    parameters = (DecodeParameters *)card->work_area;
    input = (u8 *)parameters + sizeof(DecodeParameters);
    input = (u8 *)(((u32)input + 31) & ~31);
    output = input + 32;

    answer = *(u32 *)output;
    dummy = fn_80245E78();
    read_length = dummy;
    data = (answer ^ card->scramble) & 0xFFFF0000;
    if (fn_80245D34(channel, data, read_buffer, read_length, 1) < 0) {
        EXIUnlock(channel);
        fn_80248C94(channel, -3);
        return;
    }

    shift = (dummy + 4 + card->latency) * 8 + 1;
    value = exnor(card->scramble, shift);
    feedback = ~(value ^ (value << 7) ^ (value << 15)
                 ^ (value << 23));
    card->scramble = value | ((feedback >> 31) & 1);

    dummy = fn_80245E78();
    read_length = dummy;
    data = ((answer << 16) ^ card->scramble) & 0xFFFF0000;
    if (fn_80245D34(channel, data, read_buffer, read_length, 1) < 0) {
        EXIUnlock(channel);
        fn_80248C94(channel, -3);
        return;
    }

    result = fn_80244CF8(channel, &status);
    if (!fn_80263E80(channel)) {
        EXIUnlock(channel);
        fn_80248C94(channel, -3);
        return;
    }
    if (result == 0 && !(status & 0x40)) {
        EXIUnlock(channel);
        result = -5;
    }
    fn_80248C94(channel, result);
}

typedef unsigned int u32;
typedef union StreamWord { u32 word; float value; } StreamWord;
typedef struct Frame { u32 unknown; float *values; } Frame;
extern StreamWord *shape_morph_output;
extern float lbl_8034D410;
extern void motion_find_keys_32bit(void *, u32, u32, Frame **, Frame **, float *, float);
#pragma fp_contract on
void shape_morph_between_keys(void *positionTrack, u32 positionTime, void *normalTrack,
                 u32 normalTime, StreamWord *input, StreamWord **output, float scale)
{
    float positionWeight;
    Frame *positionFirst, *positionSecond;
    float normalWeight;
    Frame *normalFirst, *normalSecond;
    float inversePosition, inverseNormal;
    float *positionA, *normalA, *positionB, *normalB;
    u32 header;
    StreamWord *stream;
    StreamWord *dest;
    StreamWord *source;
    u32 length, kind;
    int count, position, normal, color, extra;
    int i;
    if (positionTrack) {
        motion_find_keys_32bit(positionTrack, 8, positionTime, &positionFirst, &positionSecond, &positionWeight, scale);
        inversePosition = lbl_8034D410 - positionWeight;
        positionA = positionFirst->values;
        positionB = positionSecond->values;
    }
    if (normalTrack) {
        motion_find_keys_32bit(normalTrack, 8, normalTime, &normalFirst, &normalSecond, &normalWeight, scale);
        inverseNormal = lbl_8034D410 - normalWeight;
        normalA = normalFirst->values;
        normalB = normalSecond->values;
    }
    stream = input;
    *output = dest = shape_morph_output;
    for (;;) {
        header = stream->word;
        kind = header & 255;
        if (kind == 255) { dest->word = header; break; }
        length = header >> 16;
        count = stream[1].word >> 16;
        source = stream;
        switch (kind) {
        case 0x22: position=1; normal=0; color=0; extra=0; break;
        case 0x23: position=1; normal=0; color=1; extra=0; break;
        case 0x24: position=1; normal=0; color=0; extra=1; break;
        case 0x29: position=1; normal=1; color=0; extra=0; break;
        case 0x2A: position=1; normal=1; color=1; extra=0; break;
        case 0x2B: position=1; normal=1; color=0; extra=1; break;
        case 0x2C: position=1; normal=1; color=0; extra=1; break;
        default: position=0; normal=0; color=0; extra=0; break;
        }
        dest[0].word = header;
        dest[1].word = stream[1].word;
        source += 2;
        dest += 2;
        for (i = 0; i < count; ++i) {
            if (position) {
                if (positionTrack) {
                    dest[0].value = positionA[0] * inversePosition + positionB[0] * positionWeight;
                    dest[1].value = positionA[1] * inversePosition + positionB[1] * positionWeight;
                    dest[2].value = positionA[2] * inversePosition + positionB[2] * positionWeight;
                    positionA += 3; positionB += 3;
                } else {
                    dest[0].value = source[0].value;
                    dest[1].value = source[1].value;
                    dest[2].value = source[2].value;
                }
                dest += 3; source += 3;
            }
            if (normal) {
                if (normalTrack) {
                    dest[0].value = normalA[0] * inverseNormal + normalB[0] * normalWeight;
                    dest[1].value = normalA[1] * inverseNormal + normalB[1] * normalWeight;
                    dest[2].value = normalA[2] * inverseNormal + normalB[2] * normalWeight;
                    normalA += 3; normalB += 3;
                } else {
                    dest[0].value = source[0].value;
                    dest[1].value = source[1].value;
                    dest[2].value = source[2].value;
                }
                dest += 3; source += 3;
            }
            if (color) { dest->word = source->word; ++source; ++dest; }
            if (extra) { dest->word = source->word; ++source; ++dest; }
        }
        stream += length + 1;
    }
}
#pragma fp_contract reset

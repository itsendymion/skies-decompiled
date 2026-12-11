typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct TexcoordRecordNinjaTreeSequence {
    u32 value_00;
    s16 *data_04;
} TexcoordRecordNinjaTreeSequence;

typedef struct TexcoordRecordNinjaTreeObject TexcoordRecordNinjaTreeObject;

struct TexcoordRecordNinjaTreeObject {
    u32 flags_00;
    TexcoordRecordNinjaTreeSequence *sequence_04;
    char pad_08[0x24];
    TexcoordRecordNinjaTreeObject *child_2c;
    TexcoordRecordNinjaTreeObject *child_30;
};

extern s32 ninja_chunk_length_words(s32 code);

typedef struct OffsetRecord {
    s32 count;
    s16 *sequence;
    s16 *offsets;
} OffsetRecord;

void texcoord_record_ninja_tree(TexcoordRecordNinjaTreeObject *object, OffsetRecord **record, s16 **offsets) {
    s32 opcode;
    s32 stride;
    s16 *command;
    s32 totalOffsets;
    s16 *start;
    s16 *cursor;
    s16 *output;

    if (object->sequence_04 != 0 && (object->flags_00 & 8) == 0) {
        s32 payloadCount;
        s32 step;

        cursor = object->sequence_04->data_04;
        totalOffsets = 0;
        output = *offsets;
        start = cursor;
        do {
            command = cursor;
            opcode = *cursor & 0xFF;
            cursor++;
            step = ninja_chunk_length_words(opcode);
            if (step >= 0) {
                payloadCount = *cursor;
                cursor++;
            } else {
                payloadCount = step & 0xFFFF;
            }

            if (step > 0 && opcode != 0x46) {
                if (opcode < 0x46) {
                    if (opcode == 0x43) {
                        goto skip_handler;
                    }
                    if (opcode >= 0x43) {
                        goto process_handler;
                    }
                    if (opcode >= 0x41) {
                        goto process_handler;
                    }
                    goto skip_handler;
                } else if (opcode >= 0x49) {
                    goto skip_handler;
                }

            process_handler:
                {
                    s16 *block;
                    s32 blockCount;
                    stride = step * 2;
                    block = cursor + 1;

                    *output = (u32)((char *)command - (char *)start) >> 1;
                    totalOffsets++;
                    output++;
                    blockCount = *cursor & ~0xC000;
                    do {
                        s32 count;
                        count = *block++;

                        if (count >= 0) {
                        } else {
                            count = -count;
                        }
                        totalOffsets += count * 2;
                        do {
                            output[0] = block[1];
                            output[1] = block[2];
                            block = (s16 *)((char *)block + stride);
                            output += 2;
                            count--;
                        } while (count > 0);
                        blockCount--;
                    } while (blockCount > 0);
                }
            }

        skip_handler:
            cursor += payloadCount;
        } while (opcode != 0xFF);

        if (totalOffsets != 0) {
            *output = -1;
            (*record)->count = totalOffsets + 1;
            (*record)->sequence = start;
            (*record)->offsets = *offsets;
            *offsets = output + 1;
            (*record)++;
        }
    }

    if (object->child_2c != 0 && (object->flags_00 & 0x10) == 0) {
        texcoord_record_ninja_tree(object->child_2c, record, offsets);
    }
    if (object->child_30 != 0) {
        texcoord_record_ninja_tree(object->child_30, record, offsets);
    }
}

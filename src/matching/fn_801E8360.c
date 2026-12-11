typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct TexcoordCountNinjaTreeSequence {
    u32 value_00;
    s16 *data_04;
} TexcoordCountNinjaTreeSequence;

typedef struct TexcoordCountNinjaTreeObject TexcoordCountNinjaTreeObject;

struct TexcoordCountNinjaTreeObject {
    u32 flags_00;
    TexcoordCountNinjaTreeSequence *sequence_04;
    char pad_08[0x24];
    TexcoordCountNinjaTreeObject *child_2c;
    TexcoordCountNinjaTreeObject *child_30;
};

extern s32 ninja_chunk_length_words(s32 code);

void texcoord_count_ninja_tree(TexcoordCountNinjaTreeObject *object, s32 *recordCount, s32 *offsetCount) {
    s32 opcode;
    s32 totalOffsets;
    s16 *cursor;

    if (object->sequence_04 != 0 && (object->flags_00 & 8) == 0) {
        s32 payloadCount;
        s32 step;

        cursor = object->sequence_04->data_04;
        totalOffsets = 0;
        do {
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
                    s32 blockCount = *cursor & ~0xC000;
                    s16 *block = cursor + 1;

                    totalOffsets++;
                    do {
                        s32 count = *block;

                        if (count >= 0) {
                        } else {
                            count = -count;
                        }
                        totalOffsets += count * 2;
                        block += step * count + 1;
                        blockCount--;
                    } while (blockCount > 0);
                }
            }

        skip_handler:
            cursor += payloadCount;
        } while (opcode != 0xFF);

        if (totalOffsets != 0) {
            *offsetCount += totalOffsets + 1;
            *recordCount += 1;
        }
    } else {
        totalOffsets = 0;
    }

    if (object->child_2c != 0 && (object->flags_00 & 0x10) == 0) {
        texcoord_count_ninja_tree(object->child_2c, recordCount, offsetCount);
    }
    if (object->child_30 != 0) {
        texcoord_count_ninja_tree(object->child_30, recordCount, offsetCount);
    }
}

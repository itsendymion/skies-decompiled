typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn8009D294Sequence {
    u32 value_00;
    s16 *data_04;
} Fn8009D294Sequence;

typedef struct Fn8009D294Object Fn8009D294Object;

struct Fn8009D294Object {
    u32 flags_00;
    Fn8009D294Sequence *sequence_04;
    char pad_08[0x24];
    Fn8009D294Object *child_2c;
    Fn8009D294Object *child_30;
};

extern s32 ninja_chunk_length_words(s32 code);

typedef struct Record { s32 count; s16 *source; s16 *offsets; } Record;

void ninja_tree_record_uvs(Fn8009D294Object *object, Record **records, s16 **offsets) {
    s32 opcode;
    s32 blockCount;
    s32 stride;
    s16 *block;
    s32 totalOffsets;
    s16 *cursor, *start, *write;

    if (object->sequence_04 != 0 && (object->flags_00 & 8) == 0 &&
        object->sequence_04->data_04 != 0) {
        s32 payloadCount;
        s32 step;

        start = object->sequence_04->data_04;
        write = *offsets;
        cursor = start;
        totalOffsets = 0;
        do {
            s16 *command = cursor;
            opcode = *cursor & 0xFF;
            cursor++;
            step = ninja_chunk_length_words(opcode);
            if (step >= 0) {
                blockCount = *cursor;
                cursor++;
            } else {
                blockCount = step & 0xFFFF;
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
                    stride = step * 2;
                    block = cursor + 1;
                    *write = (u32)((char *)command - (char *)start) >> 1;
                    totalOffsets++;
                    write++;
                    payloadCount = *cursor & ~0xC000;
                    do {
                        s32 count = *block++;

                        if (count >= 0) {
                        } else {
                            count = -count;
                        }
                        totalOffsets += count * 2;
                        do {
                            write[0] = block[1];
                            write[1] = block[2];
                            write += 2;
                            block = (s16 *)((char *)block + stride);
                            count--;
                        } while (count > 0);
                        payloadCount--;
                    } while (payloadCount > 0);
                }
            }

        skip_handler:
            cursor += blockCount;
        } while (opcode != 0xFF);

        if (totalOffsets != 0) {
            *write = -1;
            (*records)->count = totalOffsets + 1;
            (*records)->source = start;
            (*records)->offsets = *offsets;
            *offsets = write + 1;
            (*records)++;
        }
    }

    if (object->child_2c != 0 && (object->flags_00 & 0x10) == 0) {
        ninja_tree_record_uvs(object->child_2c, records, offsets);
    }
    if (object->child_30 != 0) {
        ninja_tree_record_uvs(object->child_30, records, offsets);
    }
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct TexcoordTranslateNinjaTreeSequence {
    u32 value_00;
    s16 *data_04;
} TexcoordTranslateNinjaTreeSequence;

typedef struct TexcoordTranslateNinjaTreeObject TexcoordTranslateNinjaTreeObject;

struct TexcoordTranslateNinjaTreeObject {
    u32 flags_00;
    TexcoordTranslateNinjaTreeSequence *sequence_04;
    char pad_08[0x24];
    TexcoordTranslateNinjaTreeObject *child_2c;
    TexcoordTranslateNinjaTreeObject *child_30;
};

extern s32 ninja_chunk_length_words(s32 code);
extern void fn_80232EF0(void *address, u32 length);

void texcoord_translate_ninja_tree(TexcoordTranslateNinjaTreeObject *object, s32 x, s32 y) {
    s32 opcode;
    s16 *cursor;
    s16 overflowX, overflowY;

    if (object->sequence_04 != 0 && (object->flags_00 & 8) == 0 &&
        object->sequence_04->data_04 != 0) {
        cursor = object->sequence_04->data_04;
        overflowY = 0;
        overflowX = 0;
        do {
            s32 step, payloadCount;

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
                        goto skip_translate;
                    }
                    if (opcode >= 0x43) {
                        goto translate;
                    }
                    if (opcode >= 0x41) {
                        goto translate;
                    }
                    goto skip_translate;
                } else if (opcode >= 0x49) {
                    goto skip_translate;
                }

            translate:
                {
                    s32 stride;
                    s32 blocks, count;
                    s16 *record;

                    blocks = *cursor & ~0xC000;
                    stride = (step - 1) * 2;
                    record = cursor + 1;
                    do {
                        count = *record;
                        if (count >= 0) {
                        } else {
                            count = -count;
                        }
                        record += 2;
                        do {
                            *record += x;
                            if (*record <= -0x4000 || *record >= 0x4000) {
                                overflowX = *record;
                            }
                            record++;
                            *record += y;
                            if (*record <= -0x4000 || *record >= 0x4000) {
                                overflowY = *record;
                            }
                            count--;
                            record = (s16 *)((char *)record + stride);
                        } while (count > 0);
                        blocks--;
                        record--;
                    } while (blocks > 0);
                }
            }

        skip_translate:
            cursor += payloadCount;
        } while (opcode != 0xFF);

        fn_80232EF0(object->sequence_04->data_04,
                    (char *)cursor - (char *)object->sequence_04->data_04);

        if (overflowX != 0 || overflowY != 0) {
            cursor = object->sequence_04->data_04;
            if (overflowX != 0) {
                overflowX = overflowX < 0x4000 ? 0x4000 : -0x4000;
            }
            if (overflowY != 0) {
                overflowY = overflowY < 0x4000 ? 0x4000 : -0x4000;
            }
            do {
                s32 step, payloadCount;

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
                            goto skip_correct;
                        }
                        if (opcode >= 0x43) {
                            goto correct;
                        }
                        if (opcode >= 0x41) {
                            goto correct;
                        }
                        goto skip_correct;
                    } else if (opcode >= 0x49) {
                        goto skip_correct;
                    }

                correct:
                    {
                        s32 stride;
                        s32 blocks;
                        s16 *record;
                        s32 count;

                        blocks = *cursor & ~0xC000;
                        stride = (step - 1) * 2;
                        record = cursor + 1;
                        do {
                            count = *record;
                            if (count >= 0) {
                            } else {
                                count = -count;
                            }
                            record += 2;
                            do {
                                *record += overflowX;
                                record++;
                                *record += overflowY;
                                count--;
                                record = (s16 *)((char *)record + stride);
                            } while (count > 0);
                            blocks--;
                            record--;
                        } while (blocks > 0);
                    }
                }

            skip_correct:
                cursor += payloadCount;
            } while (opcode != 0xFF);
        }

        fn_80232EF0(object->sequence_04->data_04,
                    (char *)cursor - (char *)object->sequence_04->data_04);
    }

    if (object->child_2c != 0 && (object->flags_00 & 0x10) == 0) {
        texcoord_translate_ninja_tree(object->child_2c, x, y);
    }
    if (object->child_30 != 0) {
        texcoord_translate_ninja_tree(object->child_30, x, y);
    }
}

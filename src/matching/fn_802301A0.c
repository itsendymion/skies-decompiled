typedef signed short s16;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;

typedef struct Fn802301A0Input {
    u8 pad_00[4];
    void* data_04;
} Fn802301A0Input;

typedef struct Fn802301A0Descriptor {
    s16 kind;
    s16 count;
    s16 field_04;
    u8 pad_06[2];
    void* values;
} Fn802301A0Descriptor;

extern s32 chunk_edit_find_chunk(u8 kind, const Fn802301A0Input* input, s16** cursor);

s32 chunk_edit_describe_vertex_chunk(const Fn802301A0Input* input,
                Fn802301A0Descriptor* descriptor) {
    u16 kind;
    s16* cursor;

    if (input->data_04 == 0) {
        return 0;
    }

    for (kind = 0x20; kind < 0x38; kind++) {
        if (chunk_edit_find_chunk((u8)kind, input, &cursor) != 0) {
            kind = 0x39;
        }
    }
    if (kind == 0x38) {
        return 0;
    }

    descriptor->field_04 = *cursor++;
    descriptor->kind = *cursor++;
    descriptor->count = *cursor++;
    cursor++;
    descriptor->values = cursor;
    return 1;
}

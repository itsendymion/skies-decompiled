typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn802300F0Input {
    u8 pad_00[4];
    void *data_04;
} Fn802300F0Input;

typedef struct Fn802300F0Descriptor {
    s16 kind;
    s16 count;
    s16 field_04;
    u8 pad_06[2];
    f32 *values;
} Fn802300F0Descriptor;

typedef struct Fn802300F0Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn802300F0Vec3;

extern u8 vertex_chunk_stride_words[];

extern s32 chunk_edit_describe_vertex_chunk(const Fn802300F0Input *input, Fn802300F0Descriptor *descriptor);

s32 chunk_edit_read_vertex_position(Fn802300F0Vec3 *out, const Fn802300F0Input *input, s16 index)
{
    Fn802300F0Descriptor descriptor;
    const f32 *point;

    if (chunk_edit_describe_vertex_chunk(input, &descriptor) == 0) {
        return 0;
    }
    if (descriptor.count <= index) {
        return 0;
    }
    point = descriptor.values;
    point += vertex_chunk_stride_words[(u8)descriptor.kind - 0x20] * index;
    out->x = point[0];
    out->y = point[1];
    out->z = point[2];
    return 1;
}

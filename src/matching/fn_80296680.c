typedef unsigned int u32;
typedef signed int s32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct VertexStreamBlendAttributeChunkTrack {
    u8 field_00[6];
    u16 stream;
} VertexStreamBlendAttributeChunkTrack;

typedef struct VertexStreamBlendAttributeChunkState {
    u32 field_00;
    f32 field_04;
    u32 field_08;
    s32 field_0C;
    VertexStreamBlendAttributeChunkTrack *track;
    u32 generation;
    u32 index;
} VertexStreamBlendAttributeChunkState;

typedef struct VertexStreamBlendAttributeChunkBlend {
    u32 generation;
    u32 first;
    u32 second;
    f32 weight;
} VertexStreamBlendAttributeChunkBlend;

typedef struct VertexStreamBlendAttributeChunkResource {
    u16 **streams;
    u32 metadata;
} VertexStreamBlendAttributeChunkResource;

extern VertexStreamBlendAttributeChunkState *vertex_stream_active;
extern VertexStreamBlendAttributeChunkBlend *vertex_stream_work_area;
extern VertexStreamBlendAttributeChunkResource **vertex_blend_resource;

extern void vertex_stream_blend_between_keys(u8 *dst, u8 *src0, u8 *src1, f32 weight, s32 format_count);

void vertex_stream_blend_attribute_chunk(void *destination, u8 format)
{
    s32 flags;
    s32 stride;
    s32 count;
    s32 packed;
    VertexStreamBlendAttributeChunkBlend *blend = &vertex_stream_work_area[vertex_stream_active->index];
    s32 sourceFormat;
    u32 stream = vertex_stream_active->track->stream;
    u16 *first = (*vertex_blend_resource)[blend->first].streams[stream];
    u16 *second = (*vertex_blend_resource)[blend->second].streams[stream];

    switch (format) {
    case 0x22: flags = 1; break;
    case 0x23: flags = 5; break;
    case 0x24: flags = 9; break;
    case 0x29: flags = 3; break;
    case 0x2A: flags = 7; break;
    case 0x2B: flags = 11; break;
    case 0x2C: flags = 11; break;
    default: return;
    }

    count = *first++;
    sourceFormat = *first++ & 0xFF;
    switch (sourceFormat) {
    case 0x22: flags |= 0x10; stride = 3; break;
    case 0x23: flags |= 0x50; stride = 4; break;
    case 0x29: flags |= 0x30; stride = 6; break;
    case 0x2A: flags |= 0x70; stride = 7; break;
    case 0x82: flags |= 0x40; stride = 1; break;
    case 0x80: flags |= 0x20; stride = 3; break;
    case 0x81: flags |= 0x60; stride = 4; break;
    default: return;
    }

    packed = count / stride;
    packed |= flags << 16;
    vertex_stream_blend_between_keys(destination, (u8 *)first, (u8 *)(second + 2), blend->weight, packed);
}

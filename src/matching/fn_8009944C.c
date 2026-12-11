typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned long size_t;

typedef struct EffectStripsSplitVertex {
    float values[6];
} EffectStripsSplitVertex;

/* One 0x180-byte strip output record; the caller passes an array of them. */
typedef struct EffectStripsSplitContext {
    int active_00;
    char pad_04[0x4C];
    char *vertex_buffer_50;
    char *index_buffer_54;
    char pad_58[0x100];
    EffectStripsSplitVertex *vertex_cursor_158;
    EffectStripsSplitVertex *vertex_base_15C;
    u16 *strip_header_160;
    u16 *index_cursor_164;
    int vertex_count_168;
    int strip_count_16C;
    int index_count_170;
    s16 winding_174;
    char pad_176[2];
    float average_x_178;
    float average_y_17C;
} EffectStripsSplitContext;

typedef struct EffectStripsSplitModel {
    char *vertices_00;
    char *indices_04;
} EffectStripsSplitModel;

typedef struct EffectStripsSplitOwner {
    void *unknown_00;
    EffectStripsSplitModel *model_04;
} EffectStripsSplitOwner;

extern s16 strip_chunk_length;
extern void *memcpy(void *destination, const void *source, size_t size);
extern void effect_batch_recentre(EffectStripsSplitContext *context);

static inline void begin_strip(EffectStripsSplitContext *out, int winding) {
    out->vertex_cursor_158 = (EffectStripsSplitVertex *)(out->vertex_buffer_50 + 8);
    out->vertex_base_15C = out->vertex_cursor_158;
    out->index_cursor_164 = (u16 *)(out->index_buffer_54 + 0x16);
    out->strip_header_160 = out->index_cursor_164;
    out->index_cursor_164++;
    out->vertex_count_168 = 0;
    out->strip_count_16C = 0;
    out->index_count_170 = 0;
    out->winding_174 = winding;
}

static inline void end_strip(EffectStripsSplitContext *out) {
    s16 count;

    out->strip_count_16C++;
    count = out->index_count_170;
    if (out->winding_174 < 0) {
        count = -count;
    }
    *out->strip_header_160 = count;
    *(u16 *)(out->vertex_buffer_50 + 4) = out->vertex_count_168;
    *(u32 *)out->vertex_cursor_158 = 0xFF;
    *(u16 *)out->vertex_buffer_50 = out->vertex_count_168 * 6 + 1;
    if ((u32)out->index_cursor_164 & 2) {
        *out->index_cursor_164++ = 0;
    }
    *(u16 *)(out->index_buffer_54 + 0x12) =
        ((u32)((char *)out->index_cursor_164 - (out->index_buffer_54 + 0x16)) >> 1) + 1;
    *(u16 *)(out->index_buffer_54 + 0x14) = out->strip_count_16C;
    *out->index_cursor_164++ = 0xFF;
}

/*
 * Splits the owner's model triangle strips into fixed-length output strips of strip_chunk_length
 * vertices each, filling consecutive output contexts. Returns the number of contexts written,
 * stopping at 0x600.
 */
int effect_strips_split(EffectStripsSplitContext *out, EffectStripsSplitOwner *owner) {
    EffectStripsSplitVertex *vertices;
    u16 *cursor;
    u16 *start;
    u16 *input;
    int emitted;
    int strips;
    int strip;
    int chunk;
    int i;
    int chunks;
    int winding;
    s16 index;
    EffectStripsSplitModel *model;
    char *indices;
    int raw;
    int length;
    int reversed;
    int count;

    emitted = 0;
    model = owner->model_04;
    indices = model->indices_04;
    vertices = (EffectStripsSplitVertex *)(model->vertices_00 + 8);
    strips = *(u16 *)(indices + 0x14);
    cursor = (u16 *)(indices + 0x16);
    for (strip = 0; strip < strips; strip++) {
        raw = *cursor++;
        reversed = raw & 0x8000;
        count = raw;
        if (reversed) {
            count = -raw;
        }
        length = strip_chunk_length;
        chunks = count - 2;
        chunks /= length - 2;
        start = cursor;
        cursor += count * 3;
        if (reversed) {
            length = -length;
        }
        winding = length;
        for (chunk = 0; chunk < chunks; chunk++) {
            input = start;
            index = 0;
            begin_strip(out, winding);
            for (i = 0; i < strip_chunk_length; i++) {
                u16 vertex, second, first;

                vertex = input[0];
                first = input[1];
                second = input[2];
                input += 3;
                *out->index_cursor_164++ = index;
                *out->index_cursor_164++ = first;
                *out->index_cursor_164++ = second;
                out->index_count_170++;
                memcpy(out->vertex_cursor_158, &vertices[(s16)vertex], sizeof(EffectStripsSplitVertex));
                out->vertex_cursor_158++;
                out->vertex_count_168++;
                winding = -winding;
                index++;
            }
            effect_batch_recentre(out);
            end_strip(out);
            out->active_00 = 1;
            out++;
            emitted++;
            if (emitted >= 0x600) {
                return emitted;
            }
            start += (strip_chunk_length - 2) * 3;
        }
    }
    return emitted;
}

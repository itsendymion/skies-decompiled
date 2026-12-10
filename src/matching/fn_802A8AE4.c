typedef signed int s32;
typedef unsigned int u32;

typedef struct NgHeader {
    u32 tag;
    u32 field_04;
    u32 offset_08;
    u32 offset_0C;
} NgHeader;

typedef struct NgChunk {
    u32 tag;
    u32 field_04;
    u32 field_08;
    u32 field_0C;
    u32 word_10;
    u32 word_14;
} NgChunk;

typedef struct CacheState {
    unsigned char pad_00[0x48];
    s32 field_48;
    s32 field_4C;
} CacheState;

extern s32 loaded_projection;
extern s32 loaded_position_matrix;
extern CacheState render_state_current;

extern void view_load_projection_lit(void);
extern void fn_80251F1C(u32 arg0, u32 arg1);

void display_list_play_block(NgHeader *header) {
    NgChunk *chunk;

    if (header->tag == 0x4E47444C) {
        view_load_projection_lit();

        if (header->offset_08 != 0xFFFFFFFF) {
            chunk = (NgChunk *)((char *)header + header->offset_08);
            if (chunk->tag != 0x4E474744) {
                return;
            }
            fn_80251F1C(chunk->word_10, chunk->word_14);
        }

        if (header->offset_0C != 0xFFFFFFFF) {
            chunk = (NgChunk *)((char *)header + header->offset_0C);
            if (chunk->tag != 0x4E474744) {
                return;
            }
            fn_80251F1C(chunk->word_10, chunk->word_14);
        }

        loaded_projection = 2;
        loaded_position_matrix = 5;
        render_state_current.field_48 = -1;
        render_state_current.field_4C = -1;
    }
}

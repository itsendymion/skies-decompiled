typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct ModelFileResolveChunkKind {
    u32 tag_00;
    u32 field_04;
    s16 type_08;
    s16 pad_0A;
} ModelFileResolveChunkKind;

typedef struct ModelFileResolveChunkChunk {
    u32 tag_00;
    s32 flags_04;
    u32 next_08;
    u32 extra_0C;
    u8 body_10[1];
} ModelFileResolveChunkChunk;

extern ModelFileResolveChunkKind model_chunk_kinds[];

extern void model_file_relocate_block_tree(void *body);
extern void model_file_relocate_packed_tables(void *body);
extern void model_file_relocate_linked_tree(u32 next);
extern void model_chunk_apply_pof0(u32 ptr);

static inline s16 fn_801DA51C_kind(u32 tag)
{
    s32 count = 8;
    ModelFileResolveChunkKind *kind = model_chunk_kinds;

    do {
        if (tag == kind->tag_00) {
            return kind->type_08;
        }
        kind++;
    } while (--count > 0);
    return -1;
}

s16 model_file_resolve_chunk(ModelFileResolveChunkChunk *chunk)
{
    s16 type;
    u32 offset;
    u32 target;
    ModelFileResolveChunkChunk *next;

    type = fn_801DA51C_kind(chunk->tag_00);
    if (type >= 0) {
        switch (type) {
        case 4:
            model_file_relocate_block_tree(chunk->body_10);
            offset = chunk->next_08;
            if (offset != 0) {
                next = (ModelFileResolveChunkChunk *)((u32)chunk + offset);
                chunk->next_08 = (u32)&next->next_08;
                model_file_relocate_linked_tree(chunk->next_08);
            }
            *(u8 *)chunk = 'g';
            break;
        case 6:
            model_file_relocate_packed_tables(chunk->body_10);
            offset = chunk->next_08;
            if (offset != 0) {
                next = (ModelFileResolveChunkChunk *)((u32)chunk + offset);
                chunk->next_08 = (u32)&next->next_08;
                model_file_relocate_linked_tree(chunk->next_08);
            }
            *(u8 *)chunk = 'g';
            break;
        case 7:
            break;
        }
    } else if ((chunk->flags_04 & 0x80000000) == 0) {
        chunk->flags_04 = -1;
        chunk->tag_00 = chunk->tag_00 + (u32)chunk;
        if (chunk->next_08 != 0) {
            next = (ModelFileResolveChunkChunk *)(chunk->next_08 + (u32)chunk);
            model_chunk_apply_pof0((u32)next);
            chunk->next_08 = next->next_08;
            chunk->extra_0C = next->extra_0C;
        }
        model_chunk_apply_pof0(chunk->tag_00);
    }
    return type;
}

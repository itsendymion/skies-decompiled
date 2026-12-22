typedef int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleModelSkipChunkHeadersCursor {
    u8 *ptr;
} BattleModelSkipChunkHeadersCursor;

typedef struct BattleModelSkipChunkHeadersChild {
    char pad_0[4];
    BattleModelSkipChunkHeadersCursor *cursor;
} BattleModelSkipChunkHeadersChild;

typedef struct BattleModelSkipChunkHeadersRecord {
    char pad_0[0x14];
    BattleModelSkipChunkHeadersChild *child;
    char pad_18[0x50];
} BattleModelSkipChunkHeadersRecord;

typedef struct BattleModelSkipChunkHeadersList {
    u32 count;
    BattleModelSkipChunkHeadersRecord *records;
} BattleModelSkipChunkHeadersList;

typedef struct BattleModelSkipChunkHeadersRoot {
    char pad_0[8];
    BattleModelSkipChunkHeadersList *list;
} BattleModelSkipChunkHeadersRoot;

/* "NJCM" */
extern const u8 chunk_header_magic_a;
/* "NJBM" */
extern const u8 chunk_header_magic_b;

extern s32 fn_8025EF48(const u8 *left, const u8 *right, u32 count);
extern void ninja_tree_apply_mask_forward(u8 *arg0, u32 arg1, u8 arg2);

/* For each record of the node's payload list, skips an 8-byte Ninja "NJCM"
   or "NJBM" header on the model data pointer; chunk models also get flag
   0x80000000 ORed into every object of their hierarchy. */
void battle_model_skip_chunk_headers(BattleModelSkipChunkHeadersRoot *root) {
    u8 i;
    BattleModelSkipChunkHeadersRecord *records;
    BattleModelSkipChunkHeadersList *list;

    i = 0;
    list = root->list;
    records = list->records;

    while (i < list->count) {
        BattleModelSkipChunkHeadersCursor *cursor;

        cursor = records[i].child->cursor;
        if (cursor != 0) {
            if (fn_8025EF48(cursor->ptr, &chunk_header_magic_a, 4) == 0) {
                cursor->ptr += 8;
                /* Operation 0 = OR the mask into each object's word 0. */
                ninja_tree_apply_mask_forward(cursor->ptr, 0x80000000, 0);
            } else if (fn_8025EF48(cursor->ptr, &chunk_header_magic_b, 4) == 0) {
                cursor->ptr += 8;
            }
        }
        i++;
    }
}

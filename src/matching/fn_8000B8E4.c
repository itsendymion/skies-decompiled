typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleModelTreeBuildAlphaTableOut {
    u8 *bytes_00;
    struct BattleModelTreeBuildAlphaTableOut *child_04;
    struct BattleModelTreeBuildAlphaTableOut *next_08;
} BattleModelTreeBuildAlphaTableOut;

typedef struct BattleModelTreeBuildAlphaTableNode {
    u8 pad_00[4];
    s16 **data_04;
    u8 pad_08[0x24];
    struct BattleModelTreeBuildAlphaTableNode *child_2C;
    struct BattleModelTreeBuildAlphaTableNode *next_30;
} BattleModelTreeBuildAlphaTableNode;

extern u8 battle_stage_vertex_strides[20];

extern void *arena_allocate_tracked(u32 size);
extern s32 arena_allocate_filled(void **out, s32 size, u8 value);

void battle_model_tree_build_alpha_table(BattleModelTreeBuildAlphaTableOut *out, BattleModelTreeBuildAlphaTableNode *node)
{
    s16 *header;
    u32 *cursor;
    s16 stride;
    s32 count;
    s16 processed;
    s16 written;
    u32 word;

    if (node->data_04 != 0) {
        header = *node->data_04;
        cursor = (u32 *)(header + 4);
        stride = battle_stage_vertex_strides[(s16)(header[0] - 0x20)];
        count = header[1] / stride;
        out->bytes_00 = arena_allocate_tracked(count);
        written = 0;
        processed = 0;
        if ((s16)count > 0) {
            /* Retail 8000BA3C/8000BA44 order the bulk increments differently
               from 8000BAA8/8000BAB0 in the scalar tail.
               Process eight records per batch, leaving one to eight for the tail. */
            s32 batch_limit = (s16)count - 8;
            if ((s16)count > 8) {
                for (; processed < (s16)batch_limit;) {
                    processed += 8;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    word = cursor[stride - 1];
                    cursor += stride;
                    out->bytes_00[written] = word >> 24;
                    written++;
                    /* Finish the batch before advancing to its successor. */
                    word = cursor[stride - 1];
                    out->bytes_00[written] = word >> 24;
                    written++;
                    cursor += stride;
                }
            }
            for (; processed < (s16)count; processed++) {
                word = cursor[stride - 1];
                cursor += stride;
                out->bytes_00[written] = word >> 24;
                written++;
            }
        }
    }
    if (node->child_2C != 0) {
        arena_allocate_filled((void **)&out->child_04, 0xC, 0);
        battle_model_tree_build_alpha_table(out->child_04, node->child_2C);
    }
    if (node->next_30 != 0) {
        arena_allocate_filled((void **)&out->next_08, 0xC, 0);
        battle_model_tree_build_alpha_table(out->next_08, node->next_30);
    }
}

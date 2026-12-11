typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct RadialMeshResetNodesVec3 {
    f32 x;
    f32 y;
    f32 z;
} RadialMeshResetNodesVec3;

typedef struct RadialMeshResetNodesNode RadialMeshResetNodesNode;
struct RadialMeshResetNodesNode {
    u32 flags_00;
    u8 pad_04[0x40];
    f32 scale_44;
    f32 low_48;
    f32 high_4C;
    u8 pad_50[4];
    s16 frame_54;
    u8 pad_56[2];
    s32 slot_58;
    f32 value_5C;
    f32 value_60;
    f32 value_64;
    s32 field_68;
    s32 field_6C;
    s32 field_70;
    RadialMeshResetNodesNode *parent_74;
    RadialMeshResetNodesNode *child_78;
    RadialMeshResetNodesNode *next_7C;
};

typedef struct RadialMeshResetNodesOutput {
    u32 flags_00;
    RadialMeshResetNodesVec3 position_04;
    RadialMeshResetNodesVec3 rotation_10;
    u8 pad_1C[0x30];
    f32 delay_4C;
    u8 pad_50[0x0C];
    s16 frame_5C;
    s16 end_frame_5E;
    u8 pad_60[2];
    s16 field_62;
    u8 pad_64[2];
    s16 count_66;
    u8 pad_68[4];
    s16 depth_6C;
    u8 pad_6E;
    s8 state_6F;
    u8 pad_70[0x1C];
    u8 delay_8C;
    u8 pad_8D[0x7B];
    RadialMeshResetNodesNode *nodes_108;
    RadialMeshResetNodesNode *current_10C;
    RadialMeshResetNodesNode *node_110;
} RadialMeshResetNodesOutput;

typedef struct RadialMeshResetNodesRecord {
    u8 pad_000[8];
    s32 mode_08;
    f32 x_0C;
    f32 y_10;
    u8 pad_14[0x1E8];
    s16 depth_1FC;
    u8 pad_1FE[0x0E];
    RadialMeshResetNodesVec3 rotation_20C;
    u8 pad_218[0x16];
    u16 remaining_22E;
    u16 delay_230;
    u8 pad_232[0x1A];
    RadialMeshResetNodesVec3 position_24C;
} RadialMeshResetNodesRecord;

extern const f32 lbl_80348E88;
extern const f32 lbl_80348F20;
extern const f32 lbl_80348F24;
extern const f32 lbl_80348EF4;
extern const f32 lbl_80348E70;

/*
 * Whole body in a static inline helper (whole-body wrapper precedent, e.g.
 * collision_pool_table_reset): its `slot = 0` is then an inlined local whose zero the
 * true-arm `stb` reuses (retail `li r5, 0` ... `stb r5, 0x6f(r4)`).
 * The spawn depth/total are named locals updated in place, so the depth chain
 * (lha/subi/sth/lha/mulli/sth, retail r6) is coloured as locals after `slot`
 * (r5) instead of as expression temporaries; needs -opt nopropagation.
 */
static inline void reset_node_chain(RadialMeshResetNodesRecord *record, RadialMeshResetNodesOutput *output)
{
    RadialMeshResetNodesNode *node;
    s16 depth;
    s32 total;
    s32 slot;

    slot = 0;
    node = output->nodes_108;
    if (output->flags_00 & 1) {
        output->state_6F = 0;
    } else {
        output->state_6F = 1;
    }
    if (record->mode_08 == 1 && record->x_0C == lbl_80348E88 && record->y_10 == lbl_80348E88) {
        record->x_0C = lbl_80348F20;
        record->y_10 = lbl_80348F24;
    }
    depth = output->count_66;
    depth--;
    record->depth_1FC = depth;
    total = record->depth_1FC;
    total *= 6;
    record->remaining_22E = total;
    record->delay_230 = 0;
    while (node != 0) {
        if (node->next_7C != 0) {
            node->field_70 = 0;
            node->field_6C = 0;
            node->field_68 = 0;
            node->value_64 = lbl_80348E88;
            node->value_60 = lbl_80348E88;
            node->value_5C = lbl_80348E88;
            if (node->child_78 != 0) {
                node->slot_58 = slot;
                slot += 6;
            }
            node->flags_00 = 0;
            node->frame_54 = 0;
            node->low_48 = lbl_80348EF4;
            node->high_4C = lbl_80348E70;
            if (output->state_6F == 0) {
                node->scale_44 = lbl_80348EF4;
            } else {
                node->scale_44 = lbl_80348E70;
                record->depth_1FC = output->depth_6C;
            }
        }
        node = node->next_7C;
    }
    output->nodes_108->slot_58 = 1;
    output->frame_5C = 0;
    output->field_62 = 0;
    output->end_frame_5E = 0;
    output->node_110 = output->current_10C;
    output->delay_4C = (f32)output->delay_8C;
    output->position_04 = record->position_24C;
    output->rotation_10 = record->rotation_20C;
}

void radial_mesh_reset_nodes(RadialMeshResetNodesRecord *record, RadialMeshResetNodesOutput *output)
{
    reset_node_chain(record, output);
}

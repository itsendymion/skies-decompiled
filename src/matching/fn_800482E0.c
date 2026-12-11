typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleFragmentsBuildFromModelVec3f {
    f32 x;
    f32 y;
    f32 z;
} BattleFragmentsBuildFromModelVec3f;

typedef struct BattleFragmentsBuildFromModelNode {
    u32 count;
    void *records;
} BattleFragmentsBuildFromModelNode;

extern void battle_fragments_count_in_tree(void *source, BattleFragmentsBuildFromModelNode *node);
extern void *arena_allocate_counted_flagged_list0(s32 count, s32 size);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_set_identity(s32 matrix);
extern void render_matrix_multiply(s32 matrix, void *callback);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, u32 x, u32 y, u32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void battle_fragments_fill_from_tree(BattleFragmentsBuildFromModelNode *node, void *source, s32 *done);
extern void render_matrix_pop(void);

s32 battle_fragments_build_from_model(BattleFragmentsBuildFromModelNode *node, void *source,
                BattleFragmentsBuildFromModelVec3f *position, u32 *rotation,
                BattleFragmentsBuildFromModelVec3f *scale, void *callback)
{
    s32 done;

    node->count = 0;
    battle_fragments_count_in_tree(source, node);
    node->records = 0;
    if ((node->records = arena_allocate_counted_flagged_list0(node->count, 0x3C)) == 0) {
        for (;;) {
        }
    }

    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    if (callback != 0) {
        render_matrix_multiply(0, callback);
    }
    render_matrix_translate(0, position->x, position->y, position->z);
    render_matrix_rotate_zyx(0, rotation[0], rotation[1], rotation[2]);
    render_matrix_scale(0, scale->x, scale->y, scale->z);

    done = 0;
    battle_fragments_fill_from_tree(node, source, &done);
    if (done != node->count) {
        for (;;) {
        }
    }
    render_matrix_pop();
    return 1;
}

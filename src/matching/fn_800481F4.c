typedef float f32;
typedef signed int s32;
typedef unsigned int u32;

typedef struct BattleFragmentsFillFromTreeNode BattleFragmentsFillFromTreeNode;

struct BattleFragmentsFillFromTreeNode {
    void *unk00;
    BattleFragmentsFillFromTreeNode *child_04;
    f32 x;
    f32 y;
    f32 z;
    u32 value_14;
    u32 value_18;
    u32 value_1C;
    f32 x2;
    f32 y2;
    f32 z2;
    BattleFragmentsFillFromTreeNode *child_2C;
    BattleFragmentsFillFromTreeNode *child_30;
};

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_translate(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(s32 matrix, u32 x, u32 y, u32 z);
extern void render_matrix_scale(s32 matrix, f32 x, f32 y, f32 z);
extern void render_matrix_pop(void);
extern void battle_fragments_fill_from_strips(void *arg0, BattleFragmentsFillFromTreeNode *arg1, void *arg2);

void battle_fragments_fill_from_tree(void *arg0, BattleFragmentsFillFromTreeNode *node, void *arg2)
{
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_translate(0, node->x, node->y, node->z);
    render_matrix_rotate_zyx(0, node->value_14, node->value_18, node->value_1C);
    render_matrix_scale(0, node->x2, node->y2, node->z2);

    if (node->child_04 != 0) {
        battle_fragments_fill_from_strips(arg0, node, arg2);
    }
    if (node->child_2C != 0) {
        battle_fragments_fill_from_tree(arg0, node->child_2C, arg2);
    }
    if (node->child_30 != 0) {
        render_matrix_pop();
        battle_fragments_fill_from_tree(arg0, node->child_30, arg2);
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
    }
    render_matrix_pop();
}

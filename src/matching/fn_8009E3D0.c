typedef float f32;
typedef struct Vector { f32 x, y, z; } Vector;
extern const f32 lbl_80348D70;
extern void *arena_allocate_counted_list0(unsigned int,unsigned int);
extern void render_matrix_set_identity(void *);
extern void matrix_stack_push(const void *);
extern void render_matrix_scale(void *,f32,f32,f32);
extern f32 ninja_tree_extent(f32,void *,void *,void *,const Vector *);
extern void matrix_stack_pop(void *);
extern void arena_free_list0(void *);
f32 model_extent_scaled(void *owner, void *root, const Vector *scale) {
    void *matrix;
    f32 result;
    if (root == 0) {
        return lbl_80348D70;
    }
    matrix = arena_allocate_counted_list0(1, 0x40);
    render_matrix_set_identity(matrix);
    matrix_stack_push(matrix);
    render_matrix_scale(matrix, scale->x, scale->y, scale->z);
    result = ninja_tree_extent(lbl_80348D70, owner, matrix, root, scale);
    matrix_stack_pop(0);
    if (matrix != 0) {
        arena_free_list0(matrix);
    }
    return result;
}

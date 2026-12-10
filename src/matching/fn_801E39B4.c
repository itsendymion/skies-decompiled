typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f801E39B4 {
    f32 x;
    f32 y;
    f32 z;
} Vec3f801E39B4;

typedef struct Fn801E39B4Node {
    u32 flags;
    char pad_04[4];
    Vec3f801E39B4 position;
    s32 rotation[3];
    Vec3f801E39B4 scale;
    struct Fn801E39B4Node *child;
    struct Fn801E39B4Node *next;
} Fn801E39B4Node;

extern s32 model_walk_node_index;
extern s32 anim_interpolator_index;
extern s32 anim_node_cursor_kind;
extern u32 anim_kind4_node_cursor;
extern u32 anim_kind3_node_cursor;
extern u32 anim_kind2_node_cursor;
extern u32 anim_kind1_node_cursor;

extern void model_anim_sample_scale(Vec3f801E39B4 *out, s32 value);
extern void model_anim_advance_track_base(void);
extern void model_anim_sample_selected_track(s32 *out, s32 value);
extern void model_anim_sample_first_track(Vec3f801E39B4 *out, s32 value);
extern s32 model_anim_component_has_data(void *descriptor, s32 mask, s32 index);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_get_translation(s32 arg0, Vec3f801E39B4 *out);
extern void render_matrix_pop(void);
extern void render_matrix_push(void);
extern void render_matrix_current_rotate_euler(s32 *angles, s32 repeat_z);
extern void render_matrix_current_scale(Vec3f801E39B4 *scale);
extern void render_matrix_current_translate(Vec3f801E39B4 *position);

void model_walk_node_tree(Fn801E39B4Node *node, void *descriptor, f32 value,
                 Vec3f801E39B4 *out) {
    Vec3f801E39B4 position;
    s32 rotation[3];
    Vec3f801E39B4 scale;

    do {
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();

        if (model_anim_component_has_data(descriptor, 1, 0)) {
            model_anim_sample_first_track(&position, anim_interpolator_index);
        } else {
            position.x = node->position.x;
            position.y = node->position.y;
            position.z = node->position.z;
        }

        if (model_anim_component_has_data(descriptor, 2, 1)) {
            model_anim_sample_selected_track(rotation, anim_interpolator_index);
        } else {
            rotation[0] = node->rotation[0];
            rotation[1] = node->rotation[1];
            rotation[2] = node->rotation[2];
        }

        if (model_anim_component_has_data(descriptor, 4, 2)) {
            model_anim_sample_scale(&scale, anim_interpolator_index);
        } else {
            scale.x = node->scale.x;
            scale.y = node->scale.y;
            scale.z = node->scale.z;
        }

        render_matrix_current_translate(&position);
        render_matrix_current_rotate_euler(rotation, 0);
        render_matrix_current_scale(&scale);

        if (model_walk_node_index == 0x17) {
            render_matrix_get_translation(0, out);
        }

        if (descriptor != 0) {
            model_anim_advance_track_base();
            switch (anim_node_cursor_kind) {
            case 1:
                anim_kind1_node_cursor += 8;
                break;
            case 2:
                anim_kind2_node_cursor += 0x10;
                break;
            case 3:
                anim_kind3_node_cursor += 0x18;
                break;
            case 4:
                anim_kind4_node_cursor += 0x20;
                break;
            }
        }

        model_walk_node_index++;
        if (node->child != 0) {
            model_walk_node_tree(node->child, descriptor, value, out);
        }

        render_matrix_pop();
        node = node->next;
    } while (node != 0);
}

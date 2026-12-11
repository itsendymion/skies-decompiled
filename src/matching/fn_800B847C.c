typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct RibbonTrailAdvanceNode {
    Vec3 origin_00;
    Vec3 left_0C;
    Vec3 right_18;
    u8 pad_24[0x1C];
    u8 alpha_40;
    u8 pad_41[7];
    s32 step_48;
    s32 frame_4C;
    s16 phase_50;
    s16 field_52;
    u8 pad_54[4];
    struct RibbonTrailAdvanceNode *next_58;
} RibbonTrailAdvanceNode;

typedef struct RibbonTrailAdvanceConfig {
    u8 pad_00[0x54];
    u32 loop_54;
    u8 pad_58[0x10];
    Vec3 left_68;
    Vec3 right_74;
    u32 count_80;
    u32 limit_84;
    u32 fade_88;
    u32 divisor_8C;
} RibbonTrailAdvanceConfig;

typedef struct RibbonTrailAdvanceResource {
    u8 pad_00[0x10];
    RibbonTrailAdvanceConfig *config_10;
} RibbonTrailAdvanceResource;

typedef struct RibbonTrailAdvanceOwner {
    u8 pad_000[0x1C8];
    RibbonTrailAdvanceResource *resource_1C8;
    u8 pad_1CC[0x40];
    u32 rotation_20C;
    u32 rotation_210;
    u32 rotation_214;
    u8 pad_218[0x34];
    Vec3 position_24C;
    u8 pad_258[4];
    RibbonTrailAdvanceNode *trail_25C;
} RibbonTrailAdvanceOwner;

extern const f32 lbl_80348E70;
extern const f32 lbl_80348E9C;

extern RibbonTrailAdvanceNode *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *block);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_rotate_zyx(void *matrix, u32 x, u32 y, u32 z);
extern void render_matrix_transform_point(void *matrix, Vec3 *in, Vec3 *out);
extern s32 effect_param_pairs_count(RibbonTrailAdvanceOwner *owner, s32 kind);
extern void *effect_parameter_address(RibbonTrailAdvanceOwner *owner, s32 kind);
extern s32 pair_table_second_word(void *table, s32 frame, s32 count);

void ribbon_trail_advance(RibbonTrailAdvanceOwner *owner)
{
    RibbonTrailAdvanceNode *node;
    RibbonTrailAdvanceNode *head;
    RibbonTrailAdvanceNode *prev;
    RibbonTrailAdvanceConfig *config;
    u32 index;
    u32 count;
    u32 remaining;
    s32 divisor;
    f32 scale;
    u8 matrix[0x40];
    Vec3 offset_left;
    Vec3 offset_right;
    Vec3 left;
    Vec3 right;

    node = owner->trail_25C;
    head = arena_allocate_counted_list0(1, 0x5C);
    head->origin_00 = owner->position_24C;
    head->left_0C = head->origin_00;
    head->right_18 = head->origin_00;
    config = owner->resource_1C8->config_10;
    left.x = config->left_68.x;
    left.y = config->left_68.y;
    left.z = config->left_68.z;
    right.x = config->right_74.x;
    right.y = config->right_74.y;
    right.z = config->right_74.z;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, owner->rotation_20C, owner->rotation_210, owner->rotation_214);
    render_matrix_transform_point(matrix, &left, &offset_left);
    render_matrix_transform_point(matrix, &right, &offset_right);
    head->left_0C.x = head->left_0C.x + offset_left.x;
    head->left_0C.y = head->left_0C.y + offset_left.y;
    head->left_0C.z = head->left_0C.z + offset_left.z;
    head->right_18.x = head->right_18.x + offset_right.x;
    head->right_18.y = head->right_18.y + offset_right.y;
    head->right_18.z = head->right_18.z + offset_right.z;
    count = owner->resource_1C8->config_10->count_80;
    if (count > 1) {
        scale = lbl_80348E9C / (f32)count;
        head->alpha_40 = (s32)(scale * lbl_80348E70);
    } else {
        head->alpha_40 = 0xFF;
    }
    head->frame_4C = 0;
    head->step_48 = pair_table_second_word(effect_parameter_address(owner, 0x26), 0, effect_param_pairs_count(owner, 0x26)) - 1;
    index = 2;
    head->field_52 = 0;
    head->phase_50 = 0;
    head->next_58 = node;
    owner->trail_25C = head;
    prev = head;
    while (node != 0) {
        config = owner->resource_1C8->config_10;
        if (index > config->limit_84) {
            prev->next_58 = 0;
            while (node != 0) {
                prev = node;
                node = node->next_58;
                if (prev != 0) {
                    arena_free_list0(prev);
                    prev = 0;
                }
            }
        } else {
            count = config->count_80;
            if (count > index) {
                scale = lbl_80348E9C / (f32)count;
                node->alpha_40 = (s32)(scale * (f32)(s32)index);
            } else {
                node->alpha_40 = 0xFF;
            }
            config = owner->resource_1C8->config_10;
            remaining = config->limit_84 - config->fade_88;
            if (remaining <= index) {
                scale = lbl_80348E9C / (f32)config->fade_88;
                node->alpha_40 = (s32)(scale * (f32)(config->fade_88 - (index - remaining)));
            }
            divisor = 1;
            if (owner->resource_1C8->config_10->divisor_8C != 0) {
                divisor = owner->resource_1C8->config_10->divisor_8C;
            }
            node->phase_50 = (((s32)(index - 1) % divisor) * 0xFF) / divisor;
            if (node->step_48 == 0 && node->frame_4C < effect_param_pairs_count(owner, 0x26)) {
                node->frame_4C++;
                if (node->frame_4C == effect_param_pairs_count(owner, 0x26) &&
                    owner->resource_1C8->config_10->loop_54 == 1) {
                    node->frame_4C = 0;
                }
                if (node->frame_4C < effect_param_pairs_count(owner, 0x26)) {
                    node->step_48 = pair_table_second_word(effect_parameter_address(owner, 0x26), node->frame_4C,
                                                effect_param_pairs_count(owner, 0x26)) - 1;
                }
            } else {
                if (node->frame_4C != effect_param_pairs_count(owner, 0x26)) {
                    node->step_48--;
                }
            }
            if (node->frame_4C == effect_param_pairs_count(owner, 0x26) && node->frame_4C > 0) {
                node->frame_4C = effect_param_pairs_count(owner, 0x26) - 1;
            }
            prev = node;
            node = node->next_58;
            index++;
        }
    }
}

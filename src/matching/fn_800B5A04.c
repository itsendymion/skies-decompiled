typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;
typedef float Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct TrailSettings {
    u8 pad_00[0x54];
    u32 wrap_frames_54;
    u32 pad_58;
    s32 primary_r_5c;
    s32 primary_g_60;
    s32 primary_b_64;
    u32 primary_mode_68;
    s32 primary_target_r_6c;
    s32 primary_target_g_70;
    s32 primary_target_b_74;
    u32 width_78;
    u32 alternate_mode_7c;
    u32 pad_80;
    s32 alternate_r_84;
    s32 alternate_g_88;
    s32 alternate_b_8c;
    s32 alternate_target_r_90;
    s32 alternate_target_g_94;
    s32 alternate_target_b_98;
    Vec3 first_offset_9c;
    Vec3 second_offset_a8;
    u32 fade_in_b4;
    u32 max_nodes_b8;
    u32 fade_out_bc;
    u32 sequence_period_c0;
    s32 ramp_in_c4;
    s32 ramp_out_c8;
    s32 lifetime_cc;
} TrailSettings;

typedef struct TrailContainer {
    u8 pad_00[0x10];
    TrailSettings *settings_10;
} TrailContainer;

typedef struct TrailNode TrailNode;

struct TrailNode {
    Vec3 base_00;
    Vec3 edge_a_0c;
    Vec3 edge_b_18;
    Vec3 inner_a_24;
    Vec3 inner_b_30;
    u32 flags_3c;
    union {
        u8 c[4];
        u32 word;
    } primary_40;
    union {
        u8 c[4];
        u32 word;
    } alternate_44;
    s32 frame_timer_48;
    s32 frame_4c;
    s16 sequence_50;
    s16 field_52;
    s16 blend_54;
    s16 blend_56;
    TrailNode *next_58;
};

typedef struct TrailOwner {
    u8 pad_000[0x1c];
    f32 fade_01c;
    u8 pad_020[0x1c8 - 0x20];
    TrailContainer *container_1c8;
    u8 pad_1cc[0x1fc - 0x1cc];
    s16 delay_1fc;
    u8 pad_1fe[0x20c - 0x1fe];
    s32 rotation_20c[3];
    u8 pad_218[0x24c - 0x218];
    Vec3 position_24c;
    u8 pad_258[4];
    TrailNode *nodes_25c;
} TrailOwner;


extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void arena_free_list0(void *resource);
extern s32 effect_param_pairs_count(TrailOwner *owner, s32 kind);
extern void *effect_parameter_address(TrailOwner *owner, s32 kind);
extern s32 pair_table_second_word(void *frames, s32 frame, s32 count);
extern void render_matrix_set_identity(Matrix4x4 matrix);
extern void render_matrix_rotate_zyx(Matrix4x4 matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(Matrix4x4 matrix, const void *input, void *output);

static inline TrailSettings *trail_settings(TrailOwner *owner)
{
    return owner->container_1c8->settings_10;
}

static inline s32 trail_age(s32 lifetime, s16 delay)
{
    s32 age = lifetime - delay;

    if (delay < 0) {
        age = -1 - delay;
    }
    return age;
}

void trail_push_node(TrailOwner *owner)
{
    s32 index;
    TrailSettings *settings;
    s16 delay;
    s32 age;
    TrailNode *next;
    TrailNode *node;
    s32 frame_count;
    s32 ramp_in;
    s32 primary_b;
    s32 primary_g;
    s32 ramp_out;
    s32 primary_r;
    s32 lifetime;
    s32 alternate_r;
    s32 alternate_g;
    s32 alternate_b;
    TrailNode *prev;
    f32 position;
    f32 primary_dr;
    f32 primary_dg;
    f32 primary_db;
    f32 alternate_dr;
    f32 alternate_dg;
    f32 alternate_db;
    f32 spacing;
    f32 count;
    f32 one;
    f32 width;
    s32 blend;
    f32 t;
    f32 scale;
    s32 period;
    Matrix4x4 matrix;
    s32 target_r;
    s32 target_g;
    Vec3 first_delta;
    Vec3 second_delta;
    Vec3 first;
    Vec3 second;

    settings = trail_settings(owner);
    delay = owner->delay_1fc;
    lifetime = settings->lifetime_cc;
    ramp_in = settings->ramp_in_c4;
    ramp_out = settings->ramp_out_c8;
    age = trail_age(lifetime, delay);

    one = count = 1.0f;
    for (next = owner->nodes_25c; next != 0; next = next->next_58) {
        count += one;
    }
    next = owner->nodes_25c;
    spacing = (f32)settings->max_nodes_b8 / count;

    node = arena_allocate_counted_list0(1, sizeof(TrailNode));
    node->flags_3c = 0;
    frame_count = effect_param_pairs_count(owner, 0x3d);

    if (age < ramp_in) {
        owner->fade_01c = 1.0f / ramp_in * age + -1.0f;
    } else if (age == ramp_in) {
        owner->fade_01c = 0.0f;
    } else if (age > 0) {
        if (age > lifetime - ramp_out && lifetime > 0) {
            owner->fade_01c = 1.0f / ramp_out * (lifetime - age) + -1.0f;
        } else if (age == lifetime) {
            owner->fade_01c = -1.0f;
        }
    }

    node->base_00 = owner->position_24c;
    node->edge_a_0c = node->base_00;
    node->edge_b_18 = node->base_00;
    first.x = settings->first_offset_9c.x;
    first.y = settings->first_offset_9c.y;
    first.z = settings->first_offset_9c.z;
    second.x = settings->second_offset_a8.x;
    second.y = settings->second_offset_a8.y;
    second.z = settings->second_offset_a8.z;
    render_matrix_set_identity(matrix);
    render_matrix_rotate_zyx(matrix, owner->rotation_20c[0], owner->rotation_20c[1],
                owner->rotation_20c[2]);
    render_matrix_transform_point(matrix, &first, &first_delta);
    render_matrix_transform_point(matrix, &second, &second_delta);
    node->edge_a_0c.x += first_delta.x;
    node->edge_a_0c.y += first_delta.y;
    node->edge_a_0c.z += first_delta.z;
    node->edge_b_18.x += second_delta.x;
    node->edge_b_18.y += second_delta.y;
    node->edge_b_18.z += second_delta.z;

    if (settings->width_78 != 0) {
        width = 0.005f * (f32)settings->width_78;
        width = width > 0.5f ? 0.5f : width;
        first.x = node->edge_b_18.x - node->edge_a_0c.x;
        first.y = node->edge_b_18.y - node->edge_a_0c.y;
        first.z = node->edge_b_18.z - node->edge_a_0c.z;
        blend = (s16)(255.0f * width);
        node->blend_54 = blend;
        node->blend_56 = 0xff - blend;
        first.x *= width;
        first.y *= width;
        first.z *= width;
        node->inner_a_24.x = node->edge_a_0c.x + first.x;
        node->inner_a_24.y = node->edge_a_0c.y + first.y;
        node->inner_a_24.z = node->edge_a_0c.z + first.z;
        node->inner_b_30.x = node->edge_b_18.x - first.x;
        node->inner_b_30.y = node->edge_b_18.y - first.y;
        node->inner_b_30.z = node->edge_b_18.z - first.z;
        node->flags_3c |= 1;
    } else {
        node->inner_a_24 = node->edge_a_0c;
        node->inner_b_30 = node->edge_b_18;
    }

    if (settings->fade_in_b4 != 0) {
        node->primary_40.c[0] = 0;
    } else {
        node->primary_40.c[0] = 0xff;
    }
    node->primary_40.c[1] = settings->primary_r_5c;
    node->primary_40.c[2] = settings->primary_g_60;
    node->primary_40.c[3] = settings->primary_b_64;
    if ((node->primary_40.word & 0xffffff) == 0) {
        node->primary_40.word |= 0xffffffu;
    }

    if (settings->alternate_mode_7c != 1 && settings->alternate_mode_7c != 2) {
        node->alternate_44.word = node->primary_40.word;
    } else {
        node->alternate_44.c[1] = settings->alternate_r_84;
        node->alternate_44.c[2] = settings->alternate_g_88;
        node->alternate_44.c[3] = settings->alternate_b_8c;
        if ((node->alternate_44.word & 0xffffff) == 0) {
            node->alternate_44.word = node->primary_40.word;
        }
    }

    primary_r = settings->primary_r_5c;
    primary_g = settings->primary_g_60;
    primary_b = settings->primary_b_64;
    alternate_r = settings->alternate_r_84;
    alternate_g = settings->alternate_g_88;
    alternate_b = settings->alternate_b_8c;
    target_r = settings->primary_target_r_6c;
    target_g = settings->primary_target_g_70;
    primary_dr = target_r - primary_r;
    primary_dg = target_g - primary_g;
    primary_db = settings->primary_target_b_74 - primary_b;
    target_r = settings->alternate_target_r_90;
    target_g = settings->alternate_target_g_94;
    alternate_dr = target_r - alternate_r;
    alternate_dg = target_g - alternate_g;
    alternate_db = settings->alternate_target_b_98 - alternate_b;

    node->frame_4c = 0;
    node->frame_timer_48 =
        pair_table_second_word(effect_parameter_address(owner, 0x3d), 0, effect_param_pairs_count(owner, 0x3d)) - 1;
    node->field_52 = 0;
    node->sequence_50 = 0;
    node->next_58 = next;
    owner->nodes_25c = node;

    position = spacing + spacing;
    index = 2;
    prev = node;
    while (next != 0) {
        if (index > settings->max_nodes_b8) {
            prev->next_58 = 0;
            while (next != 0) {
                prev = next;
                next = next->next_58;
                if (prev != 0) {
                    arena_free_list0(prev);
                    prev = 0;
                }
            }
        } else {
            if ((f32)settings->fade_in_b4 > position) {
                scale = 255.0f /
                    (f32)trail_settings(owner)->fade_in_b4;
                next->primary_40.c[0] = scale * position;
            } else {
                next->primary_40.c[0] = 0xff;
            }
            if ((f32)(settings->max_nodes_b8 - settings->fade_out_bc) <= position) {
                next->primary_40.c[0] = 255.0f / (f32)settings->fade_out_bc *
                    ((f32)settings->fade_out_bc -
                     (position - (s32)(settings->max_nodes_b8 - settings->fade_out_bc)));
            }

            t = (f32)(index - 1) / (f32)settings->max_nodes_b8;
            if (settings->primary_mode_68 == 1) {
                next->primary_40.c[1] = primary_r + primary_dr * t;
                next->primary_40.c[2] = primary_g + primary_dg * t;
                next->primary_40.c[3] = primary_b + primary_db * t;
            }
            if (settings->alternate_mode_7c == 2) {
                next->alternate_44.c[1] = alternate_r + alternate_dr * t;
                next->alternate_44.c[2] = alternate_g + alternate_dg * t;
                next->alternate_44.c[3] = alternate_b + alternate_db * t;
            }

            period = 1;
            if (settings->sequence_period_c0 != 0) {
                period = settings->sequence_period_c0;
            }
            next->sequence_50 = (index - 1) % period * 0xff / period;

            if (next->frame_timer_48 == 0 && next->frame_4c < frame_count) {
                next->frame_4c++;
                if (next->frame_4c == frame_count && settings->wrap_frames_54 == 1) {
                    next->frame_4c = 0;
                }
                if (next->frame_4c < frame_count) {
                    next->frame_timer_48 = pair_table_second_word(effect_parameter_address(owner, 0x3d),
                                                       next->frame_4c, frame_count) - 1;
                }
            } else if (next->frame_4c != frame_count) {
                next->frame_timer_48--;
            }
            if (next->frame_4c == frame_count && next->frame_4c > 0) {
                next->frame_4c = frame_count - 1;
            }

            position += spacing;
            prev = next;
            next = next->next_58;
            index++;
        }
    }
}

typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec {
    f32 x;
    f32 y;
    f32 z;
} Vec;

typedef struct Payload {
    void *geometry;
    s16 *attributes;
} Payload;

typedef struct Node {
    u32 flags;
    Payload *payload;
    Vec position;
    s32 rotation_x;
    s32 rotation_y;
    s32 rotation_z;
    Vec scale;
    struct Node *child;
    struct Node *next;
} Node;

typedef struct Header {
    u8 pad_00[0xC];
    s16 count_0C;
    u8 pad_0E[8];
    s16 size_16;
    u8 pad_18[0x1C];
} Header;

typedef struct Sphere {
    s32 kind;
    Vec center;
    f32 radius;
    u8 pad_14[0x10];
} Sphere;

typedef struct Capsule {
    s32 kind;
    Vec first;
    Vec second;
    f32 radius;
    u8 pad_20[0x1C];
} Capsule;

typedef struct Box {
    s32 kind;
    Vec corners[8];
    u8 pad_64[0x60];
} Box;

extern s32 ninja_count_vertices(void *geometry);
extern s32 ninja_gather_distinct_positions(Vec *points, void *geometry, s32 count);
extern s32 ninja_copy_positions(Vec *points, void *geometry, s32 count);
extern s16 *ninja_find_chunk_in_range(s16 *attributes, s16 minimum, s16 maximum);
extern void *arena_allocate_counted_flagged_list0(s32 heap, s32 size);
extern void *memset(void *destination, s32 value, u32 size);
extern void box_corners_sort_twin(Vec *points);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_pop(void);
extern void render_matrix_set_identity(void *matrix);
extern void render_matrix_clear_translation(void *matrix);
extern void render_matrix_clear_rotation(void *matrix);
extern void render_matrix_translate(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_scale(void *matrix, f32 x, f32 y, f32 z);
extern void render_matrix_rotate_zyx(void *matrix, s32 x, s32 y, s32 z);
extern void render_matrix_transform_point(void *matrix, Vec *in, Vec *out);
extern const f32 lbl_8034BC20;
extern const f32 lbl_8034BC24;
extern double __fabs(double value);

static inline void fn_801C7D0C_box(Box *box, Vec *points)
{
    s32 i;

    box->kind = i = 0;
    for (; i < 8; i++) {
        render_matrix_transform_point(0, &points[i], &box->corners[i]);
    }
}

void *collision_list_from_tree(Node *parent)
{
    Header *result;
    s32 size;
    s32 other;
    Payload *payload;
    s32 one;
    s32 two;
    Node *node;
    Vec center;
    Vec points[9];
    Vec endpoint;
    u8 *cursor;
    s16 *attribute;
    u32 kind;
    s32 type;
    Node *child;

    two = 0;
    one = 0;
    other = 0;
    node = parent->child;
    while (node != 0) {
        payload = node->payload;
        if (payload != 0) {
            type = ninja_count_vertices(payload->geometry);
            if (type == 0x18) {
                type = ninja_gather_distinct_positions(points, payload->geometry, 9);
            }
            if (type == 8) {
                attribute = ninja_find_chunk_in_range(payload->attributes, 0x11, 0x17);
                kind = attribute != 0 ? (u32)(*attribute >> 11) & 7 : 0;
                if (kind == 1) {
                    one++;
                } else if (kind == 2) {
                    two++;
                } else {
                    other++;
                }
            }
        }
        node = node->next;
    }

    size = other * 0xC4;
    size += two * 0x3C;
    size += one * 0x24;
    if (size == 0) {
        return 0;
    }
    cursor = arena_allocate_counted_flagged_list0(1, size + 0x34);
    if (cursor == 0) {
        return 0;
    }
    memset(cursor, 0, size + 0x34);
    ((Header *)cursor)->count_0C = other;
    ((Header *)cursor)->count_0C += one;
    ((Header *)cursor)->count_0C += two;
    ((Header *)cursor)->size_16 = size + 0x34;
    result = (Header *)cursor;
    cursor = (u8 *)result + 0x34;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_set_identity(0);
    render_matrix_translate(0, parent->position.x, parent->position.y, parent->position.z);
    render_matrix_rotate_zyx(0, parent->rotation_x, parent->rotation_y, parent->rotation_z);
    render_matrix_scale(0, parent->scale.x, parent->scale.y, parent->scale.z);
    for (child = parent->child; child != 0; child = child->next) {
        payload = child->payload;
        if (payload == 0) {
            continue;
        }
        type = ninja_count_vertices(payload->geometry);
        if (type == 8) {
            ninja_copy_positions(points, payload->geometry, 8);
        } else if (type == 0x18) {
            type = ninja_gather_distinct_positions(points, payload->geometry, 9);
        }
        if (type != 8) {
            continue;
        }
        box_corners_sort_twin(points);
        attribute = ninja_find_chunk_in_range(payload->attributes, 0x11, 0x17);
        kind = attribute != 0 ? (u32)(*attribute >> 11) & 7 : 0;
        render_matrix_push();
        light_bank1_to_view_space();
        light_bank2_to_view_space();
        render_matrix_translate(0, child->position.x, child->position.y, child->position.z);
        render_matrix_rotate_zyx(0, child->rotation_x, child->rotation_y, child->rotation_z);
        render_matrix_scale(0, child->scale.x, child->scale.y, child->scale.z);
        if (kind == 1) {
            Sphere *sphere = (Sphere *)cursor;

            cursor += sizeof(Sphere);
            sphere->kind = 1;
            sphere->radius = __fabs(points[3].x - points[0].x);
            sphere->radius *= lbl_8034BC20;
            center.x = points[0].x + sphere->radius;
            center.y = points[0].y - sphere->radius;
            center.z = points[0].z - sphere->radius;
            render_matrix_transform_point(0, &center, &sphere->center);
            render_matrix_clear_translation(0);
            render_matrix_clear_rotation(0);
            center.x = sphere->radius;
            center.z = lbl_8034BC24;
            center.y = lbl_8034BC24;
            render_matrix_transform_point(0, &center, points);
            sphere->radius = points[0].x;
        } else if (kind == 2) {
            Capsule *capsule = (Capsule *)cursor;

            capsule->kind = 2;
            capsule->radius = __fabs(points[3].x - points[0].x);
            capsule->radius *= lbl_8034BC20;
            cursor += sizeof(Capsule);
            endpoint.x = points[0].x + capsule->radius;
            endpoint.y = points[0].y;
            endpoint.z = points[0].z - capsule->radius;
            render_matrix_transform_point(0, &endpoint, &capsule->first);
            endpoint.x = points[4].x + capsule->radius;
            endpoint.y = points[4].y;
            endpoint.z = points[4].z - capsule->radius;
            render_matrix_transform_point(0, &endpoint, &capsule->second);
        } else {
            Box *box = (Box *)cursor;

            cursor += sizeof(Box);
            fn_801C7D0C_box(box, points);
        }
        render_matrix_pop();
    }
    render_matrix_pop();
    return result;
}

typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Plane {
    Vec3 point;
    Vec3 normal;
} Plane;

typedef struct MeshIndex {
    u16 vertex;
    s16 flags;
} MeshIndex;

typedef struct MeshNode {
    Vec3 centre_00;
    f32 radius2_0C;
    f32 *vertices_10;
    s32 strips_14;
    char pad_18[0x40];
    u16 strip_58[1];
} MeshNode;

typedef struct SceneNode {
    MeshNode *mesh_00;
    u16 pad_04;
    s16 id_06;
    Vec3 translation_08;
    Vec3 rotation_14;
    Vec3 scale_20;
    struct SceneNode *child_2C;
    struct SceneNode *next_30;
} SceneNode;

typedef struct HitRecord {
    Vec3 v0_00;
    Vec3 v1_0C;
    Vec3 v2_18;
    u16 flags_24;
    char pad_26[0xC];
    u16 id_32;
} HitRecord;


extern void render_matrix_transform_point(void *matrix, const Vec3 *source, Vec3 *destination);
extern s32 render_matrix_pop(void);
extern s32 render_matrix_push(void);
extern void light_bank2_to_view_space(void);
extern void light_bank1_to_view_space(void);
extern void render_matrix_current_translate(const Vec3 *translation);
extern void render_matrix_current_rotate_euler(const Vec3 *rotation, s32 mode);
extern void render_matrix_current_scale(const Vec3 *scale);
extern s32 render_matrix_invert(void *matrix);
extern void geometry_three_point_normal(const Vec3 *a, const Vec3 *b, const Vec3 *c, Vec3 *normal);
extern f32 vector_dot_product(const Vec3 *first, const Vec3 *second);
extern f32 geometry_parallel_planes_distance(const Plane *first, const Plane *second, Vec3 *out);
extern s32 triangle_contains_point_along_x(const Vec3 *point, const Vec3 *a, const Vec3 *b, const Vec3 *c);
extern s32 triangle_contains_point_along_z(const Vec3 *point, const Vec3 *a, const Vec3 *b, const Vec3 *c);
extern s32 triangle_contains_point_from_above(const Vec3 *point, const Vec3 *a, const Vec3 *b, const Vec3 *c);

s32 model_probe_segment(Vec3 *point_out, const Vec3 *segment, SceneNode *node,
                HitRecord *hit_out) {
    Plane seg;
    Plane tri;
    Vec3 start;
    Vec3 point;
    s32 count;
    const MeshIndex *entry;
    f32 *verts;
    const Vec3 *a;
    const Vec3 *b;
    const Vec3 *c;
    MeshNode *mesh;
    s32 strips;
    s32 inside;
    s32 hit;
    s32 crossed;
    s32 ia;
    s32 ib;
    s32 ic;
    s32 flag;
    f32 lo_x, lo_y, lo_z, hi_x, hi_y, hi_z;
    f32 nx;
    f32 ny;
    f32 nz;
    f32 start_y;
    f32 start_z;
    f32 ax, ay, az;
    f32 scale;

    hit = 0;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    render_matrix_current_translate(&node->translation_08);
    render_matrix_current_rotate_euler(&node->rotation_14, 0);
    render_matrix_current_scale(&node->scale_20);

    mesh = node->mesh_00;
    if (mesh != 0) {
        if ((strips = mesh->strips_14) > 0) {
            render_matrix_push();
            light_bank1_to_view_space();
            light_bank2_to_view_space();
            render_matrix_invert(0);
            render_matrix_transform_point(0, segment, &start);
            render_matrix_transform_point(0, segment + 1, &seg.point);
            render_matrix_pop();

            inside = 0;
            seg.normal.x = seg.point.x - start.x;
            seg.normal.y = seg.point.y - (start_y = start.y);
            seg.normal.z = seg.point.z - (start_z = start.z);

            nx = mesh->centre_00.x - start.x;
            ny = mesh->centre_00.y - start_y;
            nz = mesh->centre_00.z - start_z;
            if (mesh->radius2_0C >= nz * nz + (nx * nx + ny * ny)) {
                inside = 1;
            } else {
                point.x = mesh->centre_00.x - seg.point.x;
                point.y = mesh->centre_00.y - seg.point.y;
                point.z = mesh->centre_00.z - seg.point.z;
                if (mesh->radius2_0C >= point.z * point.z + (point.x * point.x + point.y * point.y)) {
                    inside = 1;
                } else {
                    scale = nz * seg.normal.z + (nx * seg.normal.x + ny * seg.normal.y);
                    scale /= seg.normal.z * seg.normal.z + (seg.normal.x * seg.normal.x + seg.normal.y * seg.normal.y);
                    nx = seg.normal.x * scale + start.x;
                    ny = seg.normal.y * scale + start_y;
                    nz = seg.normal.z * scale + start_z;
                }
            }

            if (start.x > seg.point.x) {
                lo_x = seg.point.x;
                hi_x = start.x;
            } else {
                lo_x = start.x;
                hi_x = seg.point.x;
            }
            if (start_y > seg.point.y) {
                lo_y = seg.point.y;
                hi_y = start_y;
            } else {
                lo_y = start_y;
                hi_y = seg.point.y;
            }
            if (start_z > seg.point.z) {
                lo_z = seg.point.z;
                hi_z = start_z;
            } else {
                lo_z = start_z;
                hi_z = seg.point.z;
            }

            if (!inside && lo_x <= nx && nx <= hi_x &&
                lo_y <= ny && ny <= hi_y && lo_z <= nz &&
                nz <= hi_z) {
                point.x = mesh->centre_00.x - nx;
                point.y = mesh->centre_00.y - ny;
                point.z = mesh->centre_00.z - nz;
                if (mesh->radius2_0C >=
                    point.z * point.z + (point.x * point.x + point.y * point.y)) {
                    inside = 1;
                }
            }

            if (inside) {
                verts = mesh->vertices_10;
                entry = (const MeshIndex *)mesh->strip_58;
                do {
                    count = (s32)entry->vertex - 2;
                    entry++;
                    do {
                        ia = entry[0].vertex;
                        ib = entry[1].vertex;
                        ic = entry[2].vertex;
                        flag = entry[2].flags;
                        b = (const Vec3 *)(verts + ib);
                        if (flag < 0) {
                            a = (const Vec3 *)(verts + ic);
                            c = (const Vec3 *)(verts + ia);
                        } else {
                            a = (const Vec3 *)(verts + ia);
                            c = (const Vec3 *)(verts + ic);
                        }
                        tri.point.x = a->x;
                        tri.point.y = a->y;
                        tri.point.z = a->z;
                        geometry_three_point_normal(a, b, c, &tri.normal);
                        if (0.0f > vector_dot_product(&seg.normal, &tri.normal)) {
                            if (0.0f != seg.normal.z * tri.normal.z + (seg.normal.x * tri.normal.x + seg.normal.y * tri.normal.y)) {
                                geometry_parallel_planes_distance(&seg, &tri, &point);
                                crossed = 1;
                            } else {
                                crossed = 0;
                            }
                            if (crossed) {
                                if (lo_x <= point.x && point.x <= hi_x &&
                                    lo_y <= point.y && point.y <= hi_y &&
                                    lo_z <= point.z && point.z <= hi_z) {
                                    ax = 0.0f > tri.normal.x ? -tri.normal.x : tri.normal.x;
                                    ay = 0.0f > tri.normal.y ? -tri.normal.y : tri.normal.y;
                                    az = 0.0f > tri.normal.z ? -tri.normal.z : tri.normal.z;
                                    if (ay >= ax && ay >= az) {
                                        if (0.0f < tri.normal.y) {
                                            hit = triangle_contains_point_from_above(&point, a, b, c);
                                        } else {
                                            hit = triangle_contains_point_from_above(&point, c, b, a);
                                        }
                                    } else if (ax >= ay && ax >= az) {
                                        if (0.0f < tri.normal.x) {
                                            hit = triangle_contains_point_along_x(&point, c, b, a);
                                        } else {
                                            hit = triangle_contains_point_along_x(&point, a, b, c);
                                        }
                                    } else if (0.0f < tri.normal.z) {
                                        hit = triangle_contains_point_along_z(&point, c, b, a);
                                    } else {
                                        hit = triangle_contains_point_along_z(&point, a, b, c);
                                    }
                                    if (hit != 0) {
                                        if (hit_out != 0) {
                                            render_matrix_transform_point(0, a, &hit_out->v0_00);
                                            render_matrix_transform_point(0, b, &hit_out->v1_0C);
                                            render_matrix_transform_point(0, c, &hit_out->v2_18);
                                            hit_out->id_32 = node->id_06;
                                            hit_out->flags_24 =
                                                entry[2].flags & 0x7FFF;
                                        }
                                        if (point_out != 0) {
                                            render_matrix_transform_point(0, &point, point_out);
                                        }
                                        break;
                                    }
                                }
                            }
                        }
                        entry++;
                    } while (--count > 0);
                    entry += 2;
                } while (--strips > 0 && hit == 0);
            }
        }
    }

    if (node->child_2C != 0 && hit == 0) {
        hit = model_probe_segment(point_out, segment, node->child_2C, hit_out);
    }
    render_matrix_pop();
    if (node->next_30 != 0 && hit == 0) {
        hit = model_probe_segment(point_out, segment, node->next_30, hit_out);
    }
    return hit;
}

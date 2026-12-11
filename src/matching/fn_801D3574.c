typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef f32 Matrix4x4[4][4];

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct Vec2 {
    f32 x;
    f32 y;
} Vec2;

typedef struct GroundGridNearestTriangleCorner {
    u16 vertex_00;
    s16 flags_02;
} GroundGridNearestTriangleCorner;

typedef struct GroundGridNearestTriangleMesh {
    Vec3 origin_00;
    f32 *vertices_0C;
    GroundGridNearestTriangleCorner *corners_10;
    u8 pad_14[4];
} GroundGridNearestTriangleMesh;

typedef struct GroundGridNearestTriangleRef {
    s16 mesh_00;
    s16 corner_02;
} GroundGridNearestTriangleRef;

typedef struct GroundGridNearestTriangleCell {
    s32 count_00;
    GroundGridNearestTriangleRef *refs_04;
} GroundGridNearestTriangleCell;

typedef struct GroundGridNearestTriangleGrid {
    GroundGridNearestTriangleMesh *meshes_00;
    GroundGridNearestTriangleCell *cells_04;
    f32 origin_x_08;
    f32 origin_z_0C;
    s16 columns_10;
    s16 rows_12;
    s16 cell_width_14;
    s16 cell_depth_16;
} GroundGridNearestTriangleGrid;

typedef struct GroundGridNearestTriangleHit {
    Vec3 corners_00[3];
    u16 flags_24;
} GroundGridNearestTriangleHit;

extern double __fabs(double value);
extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_copy_current_out(Matrix4x4 matrix);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(const void *matrix, const void *input, void *output);
extern void render_matrix_pop(void);
extern s32 triangle_contains_xz(Vec2 *point, Vec3 *a, Vec3 *b, Vec3 *c);
extern void geometry_three_point_normal(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal);
extern const f32 lbl_8034BDB4;
extern const f32 lbl_8034BDBC;

s32 ground_grid_nearest_triangle(Vec3 *position, GroundGridNearestTriangleGrid *grid, GroundGridNearestTriangleHit *hit)
{
    Vec3 first;
    Vec3 second;
    Vec3 third;
    Vec3 world;
    Vec3 normal;
    Vec2 local;
    Matrix4x4 matrix;
    Vec3 *saved_first;
    Vec3 *saved_second;
    Vec3 *saved_third;
    s32 count;
    GroundGridNearestTriangleRef *ref;
    u32 v0;
    u32 v1;
    u32 v2;
    GroundGridNearestTriangleCorner *corner;
    GroundGridNearestTriangleMesh *mesh;
    f32 *c;
    s32 column;
    s32 row;
    GroundGridNearestTriangleCorner *best_corner;
    GroundGridNearestTriangleMesh *best_mesh;
    f32 *a;
    f32 *b;
    s32 columns;
    s32 index;
    f32 best;

    saved_first = &first;
    saved_second = &second;
    saved_third = &third;
    render_matrix_push();
    light_bank1_to_view_space();
    light_bank2_to_view_space();
    if (hit != 0) {
        render_matrix_copy_current_out(matrix);
    }
    render_matrix_invert(0);
    render_matrix_transform_point(0, position, &world);
    column = (s32)(world.x - grid->origin_x_08);
    row = (s32)(world.z - grid->origin_z_0C);
    render_matrix_pop();
    column /= grid->cell_width_14;
    row /= grid->cell_depth_16;
    columns = grid->columns_10;
    if (column < 0 || row < 0 || columns <= column || grid->rows_12 <= row) {
        goto done;
    }
    index = column + columns * row;
    count = grid->cells_04[index].count_00;
    if (count <= 0) {
        goto done;
    }
    best = lbl_8034BDBC;
    ref = grid->cells_04[index].refs_04;
    do {
        mesh = &grid->meshes_00[ref->mesh_00];
        corner = &mesh->corners_10[ref->corner_02];
        c = mesh->vertices_0C;
        local.x = world.x - mesh->origin_00.x;
        local.y = world.z - mesh->origin_00.z;
        v0 = corner[0].vertex_00;
        v1 = corner[1].vertex_00;
        v2 = corner[2].vertex_00;
        if (corner[2].flags_02 < 0) {
            a = c + v2;
            b = c + v1;
            c += v0;
        } else {
            a = c + v0;
            b = c + v1;
            c += v2;
        }
        if (triangle_contains_xz(&local, (Vec3 *)a, (Vec3 *)b, (Vec3 *)c) != 0) {
            geometry_three_point_normal((Vec3 *)a, (Vec3 *)b, (Vec3 *)c, &normal);
            if (lbl_8034BDB4 != normal.y) {
                f32 height = world.x - a[0];
                f32 distance;
                height = normal.x * height;
                height += normal.z * (world.z - a[2]);
                height = a[1] - height / normal.y;
                distance = (f32)__fabs(height - world.y);
                if (distance < best) {
                    best = distance;
                    best_mesh = mesh;
                    best_corner = &corner[2];
                    saved_first->x = a[0];
                    saved_first->y = a[1];
                    saved_first->z = a[2];
                    saved_second->x = b[0];
                    saved_second->y = b[1];
                    saved_second->z = b[2];
                    saved_third->x = c[0];
                    saved_third->y = c[1];
                    saved_third->z = c[2];
                }
            }
        }
        count--;
        ref++;
    } while (count > 0);
    if (lbl_8034BDBC == best) {
        return 0;
    }
    if (hit != 0) {
        Vec3 *point = &world;

        world.x = first.x + best_mesh->origin_00.x;
        world.y = first.y + best_mesh->origin_00.y;
        world.z = first.z + best_mesh->origin_00.z;
        render_matrix_transform_point(matrix, point, &hit->corners_00[0]);
        world.x = second.x + best_mesh->origin_00.x;
        world.y = second.y + best_mesh->origin_00.y;
        world.z = second.z + best_mesh->origin_00.z;
        render_matrix_transform_point(matrix, &world, &hit->corners_00[1]);
        world.x = third.x + best_mesh->origin_00.x;
        world.y = third.y + best_mesh->origin_00.y;
        world.z = third.z + best_mesh->origin_00.z;
        render_matrix_transform_point(matrix, &world, &hit->corners_00[2]);
        hit->flags_24 = best_corner->flags_02 & 0x7FFF;
    }
done:
    return 1;
}

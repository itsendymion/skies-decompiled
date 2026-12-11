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

typedef struct GroundGridTriangleAtOrBelowFace {
    u16 vertex_00;
    u8 pad_02[2];
    u16 vertex_04;
    u8 pad_06[2];
    u16 vertex_08;
    s16 flags_0A;
} GroundGridTriangleAtOrBelowFace;

typedef struct GroundGridTriangleAtOrBelowMesh {
    Vec3 origin_00;
    f32 *vertices_0C;
    u32 *faces_10;
    u8 pad_14[4];
} GroundGridTriangleAtOrBelowMesh;

typedef struct GroundGridTriangleAtOrBelowRef {
    s16 mesh_00;
    s16 face_02;
} GroundGridTriangleAtOrBelowRef;

typedef struct GroundGridTriangleAtOrBelowCell {
    s32 count_00;
    GroundGridTriangleAtOrBelowRef *refs_04;
} GroundGridTriangleAtOrBelowCell;

typedef struct GroundGridTriangleAtOrBelowGrid {
    GroundGridTriangleAtOrBelowMesh *meshes_00;
    GroundGridTriangleAtOrBelowCell *cells_04;
    f32 origin_x_08;
    f32 origin_z_0C;
    s16 columns_10;
    s16 rows_12;
    s16 cell_width_14;
    s16 cell_depth_16;
} GroundGridTriangleAtOrBelowGrid;

typedef struct GroundGridTriangleAtOrBelowHit {
    Vec3 corners_00[3];
    u16 flags_24;
} GroundGridTriangleAtOrBelowHit;

extern void render_matrix_push(void);
extern void light_bank1_to_view_space(void);
extern void light_bank2_to_view_space(void);
extern void render_matrix_copy_current_out(Matrix4x4 matrix);
extern s32 render_matrix_invert(void *matrix);
extern void render_matrix_transform_point(const void *matrix, const void *input, void *output);
extern void render_matrix_pop(void);
extern s32 triangle_contains_xz(Vec2 *point, Vec3 *a, Vec3 *b, Vec3 *c);
extern const f32 lbl_8034BDB8;
extern void geometry_three_point_normal(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal);

s32 ground_grid_triangle_at_or_below(Vec3 *position, GroundGridTriangleAtOrBelowGrid *grid, GroundGridTriangleAtOrBelowHit *hit)
{
    s32 column;
    s16 columns;
    s32 row;
    Matrix4x4 matrix;
    Vec3 world;
    Vec2 local;
    Vec3 normal;
    s32 count;
    GroundGridTriangleAtOrBelowRef *ref;
    GroundGridTriangleAtOrBelowMesh *mesh;
    f32 *a;
    f32 *b;
    GroundGridTriangleAtOrBelowFace *face;
    f32 *c;
    s32 found;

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
    found = 0;
    column /= grid->cell_width_14;
    row /= grid->cell_depth_16;
    columns = grid->columns_10;
    if (column >= 0 && row >= 0 && columns > column && grid->rows_12 > row) {
        s32 index;
        index = column + grid->columns_10 * row;

        count = grid->cells_04[index].count_00;
        if (count > 0) {
            ref = grid->cells_04[index].refs_04;
            do {
                u32 v0;
                u32 v1;
                u32 v2;

                mesh = &grid->meshes_00[ref->mesh_00];
                face = (GroundGridTriangleAtOrBelowFace *)&mesh->faces_10[ref->face_02];
                c = mesh->vertices_0C;
                local.x = world.x - mesh->origin_00.x;
                local.y = world.z - mesh->origin_00.z;
                v0 = face->vertex_00;
                v1 = face->vertex_04;
                v2 = face->vertex_08;
                if (face->flags_0A < 0) {
                    a = c + v2;
                    b = c + v1;
                    c += v0;
                } else {
                    a = c + v0;
                    b = c + v1;
                    c += v2;
                }
                found = triangle_contains_xz(&local, (Vec3 *)a, (Vec3 *)b, (Vec3 *)c);
                if (found != 0) {
                    geometry_three_point_normal((Vec3 *)a, (Vec3 *)b, (Vec3 *)c, &normal);
                    if (lbl_8034BDB8 > normal.x * (local.x - a[0]) + normal.y * (world.y - mesh->origin_00.y - a[1]) + normal.z * (local.y - a[2])) {
                        found = 0;
                    } else {
                        break;
                    }
                }
                count--;
                ref++;
            } while (count > 0);
            if (found != 0 && hit != 0) {
                Vec3 *point = &world;

                world.x = a[0] + mesh->origin_00.x;
                world.y = a[1] + mesh->origin_00.y;
                world.z = a[2] + mesh->origin_00.z;
                render_matrix_transform_point(matrix, point, &hit->corners_00[0]);
                world.x = b[0] + mesh->origin_00.x;
                world.y = b[1] + mesh->origin_00.y;
                world.z = b[2] + mesh->origin_00.z;
                render_matrix_transform_point(matrix, &world, &hit->corners_00[1]);
                world.x = c[0] + mesh->origin_00.x;
                world.y = c[1] + mesh->origin_00.y;
                world.z = c[2] + mesh->origin_00.z;
                render_matrix_transform_point(matrix, &world, &hit->corners_00[2]);
                hit->flags_24 = face->flags_0A & 0x7FFF;
            }
        }
    }
    return found;
}

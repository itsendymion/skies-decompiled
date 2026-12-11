typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct VolumePushSphereFromBoxBox {
    Vec3 corner[8];
} VolumePushSphereFromBoxBox;

typedef struct VolumePushSphereFromBoxPlane {
    Vec3 point;
    Vec3 normal;
} VolumePushSphereFromBoxPlane;

typedef struct VolumePushSphereFromBoxEdge {
    Vec3 origin;
    Vec3 direction;
} VolumePushSphereFromBoxEdge;

typedef struct VolumePushSphereFromBoxSphere {
    Vec3 position;
    f32 radius;
} VolumePushSphereFromBoxSphere;

typedef struct VolumePushSphereFromBoxFace {
    u8 pad_00[8];
} VolumePushSphereFromBoxFace;

extern VolumePushSphereFromBoxFace box_faces_for_sphere[];
extern const f32 lbl_8034C590;
extern const f32 lbl_8034C594;

extern void box_corners_sort(Vec3 *corners);
extern void geometry_three_point_normal(Vec3 *a, Vec3 *b, Vec3 *c, Vec3 *normal);
extern f32 geometry_point_plane_distance(Vec3 *point, VolumePushSphereFromBoxPlane *plane, Vec3 *projected);
extern s32 face_point_in_triangle(f32 u, f32 v, VolumePushSphereFromBoxFace *face, Vec3 *corners);
extern s32 point_in_quad_xy(f32 u, f32 v, VolumePushSphereFromBoxFace *face, Vec3 *corners);
extern f32 geometry_point_line_distance(Vec3 *point, VolumePushSphereFromBoxEdge *edge, Vec3 *projected);
extern f32 vector_normalise(Vec3 *vector);

#pragma fp_contract on
void volume_push_sphere_from_box(Vec3 *result, VolumePushSphereFromBoxSphere *sphere, VolumePushSphereFromBoxBox *box)
{
    VolumePushSphereFromBoxBox corners;
    VolumePushSphereFromBoxPlane planes[4];
    Vec3 projected[4];
    VolumePushSphereFromBoxEdge edge;
    Vec3 delta;
    f32 distances[4];
    s32 best;
    s32 i;
    s32 vertex;
    f32 zero;
    f32 nearest;

    for (i = 0; i < 8; i++) {
        corners.corner[i] = box->corner[i];
    }
    box_corners_sort(corners.corner);

    best = 0;
    geometry_three_point_normal(&corners.corner[0], &corners.corner[1], &corners.corner[5], &planes[0].normal);
    planes[1].point.x = planes[0].point.x = corners.corner[1].x;
    planes[1].point.y = planes[0].point.y = corners.corner[1].y;
    planes[1].point.z = planes[0].point.z = corners.corner[1].z;
    distances[0] = geometry_point_plane_distance(&sphere->position, &planes[0], &projected[0]);
    if (face_point_in_triangle(projected[0].y, projected[0].z, &box_faces_for_sphere[0], corners.corner) == 0) {
        distances[0] = lbl_8034C590;
    }

    geometry_three_point_normal(&corners.corner[1], &corners.corner[2], &corners.corner[6], &planes[1].normal);
    distances[1] = geometry_point_plane_distance(&sphere->position, &planes[1], &projected[1]);
    if (point_in_quad_xy(projected[1].x, projected[1].y, &box_faces_for_sphere[1], corners.corner) == 0) {
        distances[1] = lbl_8034C590;
    }
    if (distances[0] > distances[1]) {
        best = 1;
    }

    geometry_three_point_normal(&corners.corner[2], &corners.corner[3], &corners.corner[7], &planes[2].normal);
    planes[3].point.x = planes[2].point.x = corners.corner[3].x;
    planes[3].point.y = planes[2].point.y = corners.corner[3].y;
    planes[3].point.z = planes[2].point.z = corners.corner[3].z;
    distances[2] = geometry_point_plane_distance(&sphere->position, &planes[2], &projected[2]);
    if (face_point_in_triangle(projected[2].y, projected[2].z, &box_faces_for_sphere[2], corners.corner) == 0) {
        distances[2] = lbl_8034C590;
    }
    if (distances[best] > distances[2]) {
        best = 2;
    }

    geometry_three_point_normal(&corners.corner[7], &corners.corner[3], &corners.corner[0], &planes[3].normal);
    distances[3] = geometry_point_plane_distance(&sphere->position, &planes[3], &projected[3]);
    if (point_in_quad_xy(projected[3].x, projected[3].y, &box_faces_for_sphere[3], corners.corner) == 0) {
        distances[3] = lbl_8034C590;
    }
    if (distances[best] > distances[3]) {
        best = 3;
    }

    if (lbl_8034C590 != (nearest = distances[best])) {
        if (nearest < sphere->radius) {
            vector_normalise(&planes[best].normal);
            result->x = sphere->radius * planes[best].normal.x - (sphere->position.x - projected[best].x);
            result->y = sphere->radius * planes[best].normal.y - (sphere->position.y - projected[best].y);
            result->z = sphere->radius * planes[best].normal.z - (sphere->position.z - projected[best].z);
        } else {
            result->z = lbl_8034C594;
            result->y = lbl_8034C594;
            result->x = lbl_8034C594;
        }
    } else {
        for (i = 0, vertex = 0; i < 4; i++) {
            edge.origin.x = corners.corner[i + 4].x;
            edge.origin.y = corners.corner[i + 4].y;
            edge.origin.z = corners.corner[i + 4].z;
            edge.direction.x = corners.corner[i].x - corners.corner[i + 4].x;
            edge.direction.y = corners.corner[i].y - corners.corner[i + 4].y;
            edge.direction.z = corners.corner[i].z - corners.corner[i + 4].z;
            distances[i] = geometry_point_line_distance(&sphere->position, &edge, &projected[i]);
            if (distances[i] < distances[vertex]) {
                vertex = i;
            }
        }
        delta.x = sphere->position.x - projected[vertex].x;
        edge.direction.x = delta.x;
        delta.y = sphere->position.y - projected[vertex].y;
        edge.direction.y = delta.y;
        delta.z = sphere->position.z - projected[vertex].z;
        edge.direction.z = delta.z;
        if (0.0f == delta.x && 0.0f == delta.y && 0.0f == delta.z) {
            result->z = 0.0f;
            result->y = 0.0f;
            result->x = 0.0f;
        } else if (distances[vertex] < sphere->radius) {
            vector_normalise(&delta);
            result->x = delta.x * sphere->radius - edge.direction.x;
            result->y = delta.y * sphere->radius - edge.direction.y;
            result->z = delta.z * sphere->radius - edge.direction.z;
        } else {
            result->z = lbl_8034C594;
            result->y = lbl_8034C594;
            result->x = lbl_8034C594;
        }
    }
}
#pragma fp_contract reset

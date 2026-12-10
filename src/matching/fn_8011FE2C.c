typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8011FE2CVertex {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[4];
} Fn8011FE2CVertex;

typedef struct Fn8011FE2CNode {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[0x20];
    s32 pitch_2C;
    s32 yaw_30;
    s32 roll_34;
    u8 pad_38[0x20];
} Fn8011FE2CNode;

typedef struct Fn8011FE2CMesh {
    u8 pad_00[0x1C];
    Fn8011FE2CVertex *vertices_1C;
    Fn8011FE2CNode *nodes_20;
    s32 count_24;
} Fn8011FE2CMesh;

extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);

void discovery_particles_rotate(Fn8011FE2CMesh *mesh)
{
    s32 count;
    Fn8011FE2CVertex *vertex;
    Fn8011FE2CNode *node;
    f32 sa;
    f32 ca;
    f32 sb;
    f32 cb;
    f32 sc;
    f32 cc;
    f32 dx;
    f32 px;
    f32 py;
    f32 pz;
    f32 dy;
    f32 dz;
    f32 x1;
    f32 y2;
    f32 z2;
    f32 x3;
    f32 y3;
    f32 z1;
    s32 i;
    Fn8011FE2CVertex *v;

    count = mesh->count_24;
    vertex = mesh->vertices_1C;
    node = mesh->nodes_20;
    do {
        sa = angle_sine_16bit(node->pitch_2C);
        ca = angle_cosine_16bit(node->pitch_2C);
        sb = angle_sine_16bit(node->yaw_30);
        cb = angle_cosine_16bit(node->yaw_30);
        sc = angle_sine_16bit(node->roll_34);
        cc = angle_cosine_16bit(node->roll_34);
        px = node->x;
        py = node->y;
        pz = node->z;
        v = vertex;
        vertex += 4;
        for (i = 0; i < 4; i++) {
            dx = v[i].x - px;
            dy = v[i].y - py;
            dz = v[i].z - pz;
            x1 = dz * sb + dx * cb;
            z1 = dz * cb - dx * sb;
            y2 = dy * ca - z1 * sa;
            z2 = dy * sa + z1 * ca;
            x3 = x1 * cc - y2 * sc;
            y3 = x1 * sc + y2 * cc;
            v[i].z = pz + z2;
            v[i].x = px + x3;
            v[i].y = py + y3;
        }
        node++;
    } while (--count != 0);
}

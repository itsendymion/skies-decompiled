typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct DiscoveryParticlesRotateVertex {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[4];
} DiscoveryParticlesRotateVertex;

typedef struct DiscoveryParticlesRotateNode {
    f32 x;
    f32 y;
    f32 z;
    u8 pad_0C[0x20];
    s32 pitch_2C;
    s32 yaw_30;
    s32 roll_34;
    u8 pad_38[0x20];
} DiscoveryParticlesRotateNode;

typedef struct DiscoveryParticlesRotateMesh {
    u8 pad_00[0x1C];
    DiscoveryParticlesRotateVertex *vertices_1C;
    DiscoveryParticlesRotateNode *nodes_20;
    s32 count_24;
} DiscoveryParticlesRotateMesh;

extern f32 angle_sine_16bit(s32 angle);
extern f32 angle_cosine_16bit(s32 angle);

void discovery_particles_rotate(DiscoveryParticlesRotateMesh *mesh)
{
    s32 count;
    DiscoveryParticlesRotateVertex *vertex;
    DiscoveryParticlesRotateNode *node;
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
    DiscoveryParticlesRotateVertex *v;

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

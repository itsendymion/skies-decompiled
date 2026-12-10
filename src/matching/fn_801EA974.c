typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn801EA974Vec3 {
    float x;
    float y;
    float z;
} Fn801EA974Vec3;

typedef struct Fn801EA974Color {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} Fn801EA974Color;

typedef union Fn801EA974ColorStorage {
    Fn801EA974Color color;
    double alignment;
} Fn801EA974ColorStorage;

typedef struct Fn801EA974Packet {
    Fn801EA974Vec3 *positions;
    Fn801EA974Color *color;
    void *extra;
    u32 count;
} Fn801EA974Packet;

extern void line_mesh_draw(Fn801EA974Packet *packet, u32 vertex_count,
                        u32 mode);

void draw_fixed_colour_line(const Fn801EA974Vec3 *first,
                 const Fn801EA974Vec3 *second)
{
    Fn801EA974Vec3 positions[2];
    Fn801EA974Packet packet;
    Fn801EA974ColorStorage color;
    double extra;

    packet.positions = positions;
    packet.color = &color.color;
    packet.extra = &extra;
    packet.count = 1;

    positions[0].x = first->x;
    positions[0].y = first->y;
    positions[0].z = first->z;
    positions[1].x = second->x;
    positions[1].y = second->y;
    positions[1].z = second->z;

    color.color.r = 0xFF;
    color.color.g = 0x80;
    color.color.b = 0xFF;
    color.color.a = 0xFF;
    line_mesh_draw(&packet, 2, 0x40);
}

typedef unsigned char u8;
typedef unsigned int u32;

typedef struct DrawFixedColourLineVec3 {
    float x;
    float y;
    float z;
} DrawFixedColourLineVec3;

typedef struct DrawFixedColourLineColor {
    u8 r;
    u8 g;
    u8 b;
    u8 a;
} DrawFixedColourLineColor;

typedef union DrawFixedColourLineColorStorage {
    DrawFixedColourLineColor color;
    double alignment;
} DrawFixedColourLineColorStorage;

typedef struct DrawFixedColourLinePacket {
    DrawFixedColourLineVec3 *positions;
    DrawFixedColourLineColor *color;
    void *extra;
    u32 count;
} DrawFixedColourLinePacket;

extern void line_mesh_draw(DrawFixedColourLinePacket *packet, u32 vertex_count,
                        u32 mode);

void draw_fixed_colour_line(const DrawFixedColourLineVec3 *first,
                 const DrawFixedColourLineVec3 *second)
{
    DrawFixedColourLineVec3 positions[2];
    DrawFixedColourLinePacket packet;
    DrawFixedColourLineColorStorage color;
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

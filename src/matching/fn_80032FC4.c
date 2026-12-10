typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80032FC4Vec3 {
    float x;
    float y;
    float z;
} Fn80032FC4Vec3;

typedef struct Fn80032FC4Color {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} Fn80032FC4Color;

typedef struct Fn80032FC4Packet {
    Fn80032FC4Vec3 *positions;
    Fn80032FC4Color *colors;
    void *extra;
    u32 count;
} Fn80032FC4Packet;

extern void line_mesh_draw(Fn80032FC4Packet *packet, u32 vertex_count,
                        u32 mode);

void battle_draw_coloured_line(const Fn80032FC4Vec3 *first_position,
                 const Fn80032FC4Vec3 *second_position,
                 const Fn80032FC4Color *first_color,
                 const Fn80032FC4Color *second_color) {
    Fn80032FC4Vec3 positions[2];
    Fn80032FC4Packet packet;
    Fn80032FC4Color colors[2];
    double extra;

    packet.positions = positions;
    packet.colors = colors;
    packet.extra = &extra;
    packet.count = 2;

    positions[0].x = first_position->x;
    positions[0].y = first_position->y;
    positions[0].z = first_position->z;
    positions[1].x = second_position->x;
    positions[1].y = second_position->y;
    positions[1].z = second_position->z;
    colors[0] = *first_color;
    colors[1] = *second_color;

    line_mesh_draw(&packet, 2, 0x40);
}

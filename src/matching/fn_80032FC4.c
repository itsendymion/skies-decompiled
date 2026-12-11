typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleDrawColouredLineVec3 {
    float x;
    float y;
    float z;
} BattleDrawColouredLineVec3;

typedef struct BattleDrawColouredLineColor {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} BattleDrawColouredLineColor;

typedef struct BattleDrawColouredLinePacket {
    BattleDrawColouredLineVec3 *positions;
    BattleDrawColouredLineColor *colors;
    void *extra;
    u32 count;
} BattleDrawColouredLinePacket;

extern void line_mesh_draw(BattleDrawColouredLinePacket *packet, u32 vertex_count,
                        u32 mode);

void battle_draw_coloured_line(const BattleDrawColouredLineVec3 *first_position,
                 const BattleDrawColouredLineVec3 *second_position,
                 const BattleDrawColouredLineColor *first_color,
                 const BattleDrawColouredLineColor *second_color) {
    BattleDrawColouredLineVec3 positions[2];
    BattleDrawColouredLinePacket packet;
    BattleDrawColouredLineColor colors[2];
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

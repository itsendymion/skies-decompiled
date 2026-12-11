typedef unsigned short u16;

typedef struct GroundFloorPositionUnlessBarredCollision {
    unsigned char pad00[0x24];
    u16 flags24;
} GroundFloorPositionUnlessBarredCollision;

extern int ground_floor_position(void *position, GroundFloorPositionUnlessBarredCollision *collision);

int ground_floor_position_unless_barred(void *position, GroundFloorPositionUnlessBarredCollision *collision) {
    int result = ground_floor_position(position, collision);

    if (result == 1 && (collision->flags24 & 0x4800) == 0x4800) {
        result = 0;
    }
    return result;
}

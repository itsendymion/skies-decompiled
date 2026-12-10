typedef unsigned short u16;

typedef struct Fn8011698CCollision {
    unsigned char pad00[0x24];
    u16 flags24;
} Fn8011698CCollision;

extern int ground_floor_position(void *position, Fn8011698CCollision *collision);

int ground_floor_position_unless_barred(void *position, Fn8011698CCollision *collision) {
    int result = ground_floor_position(position, collision);

    if (result == 1 && (collision->flags24 & 0x4800) == 0x4800) {
        result = 0;
    }
    return result;
}

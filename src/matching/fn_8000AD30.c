typedef float f32;
typedef unsigned char u8;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern void battle_camera_copy_target(Vec3f *arg0);
extern void battle_camera_copy_eye(Vec3f *arg0);

/* Tests whether the current position is at or beyond the reference
   point: direction 0 x>=, 1 x<=, 2 z>=, 3 z<=. */
int battle_position_reached_reference(u8 arg0) {
    Vec3f min;
    Vec3f pos;

    /* Reference point battle_camera_globals[0x13]; position battle_camera_globals[0x16]. */
    battle_camera_copy_eye(&min);
    battle_camera_copy_target(&pos);

    switch (arg0) {
    case 0:
        if (pos.x >= min.x) {
            return 1;
        }
        break;
    case 1:
        if (pos.x <= min.x) {
            return 1;
        }
        break;
    case 2:
        if (pos.z >= min.z) {
            return 1;
        }
        break;
    case 3:
        if (pos.z <= min.z) {
            return 1;
        }
        break;
    }

    return 0;
}

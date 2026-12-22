typedef signed int s32;

typedef struct Vec3i {
    s32 x;
    s32 y;
    s32 z;
} Vec3i;

__declspec(section ".rodata") const Vec3i timed_path_rotation_step = {0, 0, 0};

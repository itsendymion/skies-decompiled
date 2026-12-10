typedef unsigned char u8;
typedef signed int s32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

extern const f32 lbl_8034C5A0;

extern void volume_push_capsule_end_from_box(Vec3f *out, void *left, void *right);
extern void volume_push_sphere_from_box(Vec3f *out, void *left, void *right);
extern void volume_push_sphere_from_capsule(Vec3f *out, void *left, void *right);
extern void volume_push_sphere_from_sphere(Vec3f *out, void *left, void *right);
extern void volume_push_box_from_shape(Vec3f *out, void *left, void *right);
extern void volume_push_capsule_from_capsule(Vec3f *out, void *left, void *right);

void volume_push_out(Vec3f *out, void *left, void *right)
{
    switch (*(s32 *)left) {
    case 0:
        volume_push_box_from_shape(out, (u8 *)left + 0x64, right);
        break;
    case 1:
        switch (*(s32 *)right) {
        case 0:
            volume_push_sphere_from_box(out, (u8 *)left + 0x14, (u8 *)right + 0x64);
            break;
        case 1:
            volume_push_sphere_from_sphere(out, (u8 *)left + 0x14, (u8 *)right + 0x14);
            break;
        case 2:
            volume_push_sphere_from_capsule(out, (u8 *)left + 0x14, (u8 *)right + 0x20);
            break;
        }
        break;
    case 2:
        switch (*(s32 *)right) {
        case 0:
            volume_push_capsule_end_from_box(out, (u8 *)left + 0x20, (u8 *)right + 0x64);
            break;
        case 1:
            volume_push_sphere_from_capsule(out, (u8 *)right + 0x14, (u8 *)left + 0x20);
            out->x *= lbl_8034C5A0;
            out->y *= lbl_8034C5A0;
            out->z *= lbl_8034C5A0;
            break;
        case 2:
            volume_push_capsule_from_capsule(out, (u8 *)left + 0x20, (u8 *)right + 0x20);
            break;
        }
        break;
    }
}

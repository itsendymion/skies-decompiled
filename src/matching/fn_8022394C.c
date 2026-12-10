typedef unsigned int u32;
typedef float f32;
typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Vec3u { u32 x, y, z; } Vec3u;
typedef struct Object { char pad_00[0x1C]; Vec3f *s0; Vec3f *s1; Vec3u *s2; char pad_28[8]; Vec3f v0; Vec3f v1; Vec3u v2; } Object;
void pool_resource_snapshot_pose(Object *o)
{
    { Vec3f *s = o->s0; o->v0.x=s->x; o->v0.y=s->y; o->v0.z=s->z; }
    { Vec3f *s = o->s1; o->v1.x=s->x; o->v1.y=s->y; o->v1.z=s->z; }
    { Vec3u *s = o->s2; o->v2.x=s->x; o->v2.y=s->y; o->v2.z=s->z; }
}

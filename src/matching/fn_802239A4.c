typedef unsigned int u32;
typedef float f32;
typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Vec3u { u32 x, y, z; } Vec3u;
typedef struct Object { char pad_00[0x1C]; Vec3f *s0; Vec3f *s1; Vec3u *s2; Vec3f *s3; Vec3u *s4; Vec3f v0; Vec3f v1; Vec3u v2; Vec3f v3; Vec3u v4; } Object;
void resource_cache_transforms(Object *o)
{
    Vec3f *s0=o->s0; o->v0.x=s0->x; o->v0.y=s0->y; o->v0.z=s0->z;
    { Vec3f *s=o->s1; o->v1.x=s->x; o->v1.y=s->y; o->v1.z=s->z; }
    { Vec3f *s=o->s3; o->v3.x=s->x; o->v3.y=s->y; o->v3.z=s->z; }
    { Vec3u *s=o->s2; o->v2.x=s->x; o->v2.y=s->y; o->v2.z=s->z; }
    { Vec3u *s=o->s4; o->v4.x=s->x; o->v4.y=s->y; o->v4.z=s->z; }
}

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct ParticleGridAllocateSphereMotion {
    f32 velocity[3];
    s32 countdown_0C;
} ParticleGridAllocateSphereMotion;

typedef struct ParticleGridAllocateSphereVec3 {
    f32 x;
    f32 y;
    f32 z;
} ParticleGridAllocateSphereVec3;

typedef struct ParticleGridAllocateSphereActor {
    u8 pad_000[0x38];
    ParticleGridAllocateSphereVec3 position_038;
    u8 pad_044[0x13C];
    s32 count_180;
    u8 pad_184[0x78];
    s16 count_1FC;
    s16 total_1FE;
    s16 value_200;
    u8 pad_202[0x4E];
    f32 scale_250;
    u8 pad_254[8];
    ParticleGridAllocateSphereMotion *motions_25C;
    ParticleGridAllocateSphereVec3 *positions_260;
} ParticleGridAllocateSphereActor;

extern const f32 lbl_80349270;

extern f32 math_signed_sqrt(double value);
extern void *arena_allocate_tracked(s32 size);
extern void rotation_scaled_fixed_vector(ParticleGridAllocateSphereVec3 *destination, const s32 rotation[2], s32 z, f32 scale);
extern s32 game_rand(void);

void particle_grid_allocate_sphere(ParticleGridAllocateSphereActor *actor)
{
    s32 rotation[3];
    s32 count;
    s32 rings;
    s32 total;
    s32 i;
    ParticleGridAllocateSphereMotion *motion;
    ParticleGridAllocateSphereVec3 *position;
    s32 step_z;
    s32 angle;
    s32 step_ring;
    s32 k;
    s32 j;
    f32 root;
    f32 value;
    f32 step;
    f32 scale;
    f32 base_x;
    f32 base_y;
    f32 base_z;

    value = actor->count_1FC;
    root = math_signed_sqrt(value);
    count = (s32)root;
    rings = (s32)math_signed_sqrt(root);
    total = count * (rings * rings);
    actor->count_1FC = total;
    actor->total_1FE = total;
    total = (s16)total;
    scale = actor->scale_250 / (f32)rings;
    step = scale;
    motion = arena_allocate_tracked(total * sizeof(ParticleGridAllocateSphereMotion) + total * sizeof(ParticleGridAllocateSphereVec3));
    if (motion != 0) {
        actor->motions_25C = motion;
        position = (ParticleGridAllocateSphereVec3 *)(motion + total);
        actor->positions_260 = position;
        step_z = 0x10000 / count;
        base_x = actor->position_038.x;
        base_y = actor->position_038.y;
        base_z = actor->position_038.z;
        angle = 0;
        rotation[2] = 0;
        rotation[1] = 0;
        rotation[0] = 0;
        step_ring = 0x8000 / rings;
        k = rings;
        do {
            j = rings;
            do {
                i = count;
                do {
                    rotation_scaled_fixed_vector(position, rotation, angle, scale);
                    angle += step_z;
                    position->x += base_x;
                    position->y += base_y;
                    position->z += base_z;
                    position++;
                    motion->countdown_0C = 0;
                    motion++;
                } while (--i > 0);
                rotation[0] += step_ring;
            } while (--j > 0);
            rotation[2] += step_ring;
            scale += step;
        } while (--k > 0);
    } else {
        actor->motions_25C = 0;
        actor->positions_260 = 0;
    }
    actor->count_180 = (s32)((f32)actor->value_200 * (lbl_80349270 * (f32)game_rand()));
}

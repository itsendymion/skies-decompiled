typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct DiscoveryParticlesMoveFadeParticle {
    f32 position_00[3];
    f32 acceleration_0C[3];
    f32 fade_18;
    f32 velocity_1C[3];
    s32 frame_28;
    unsigned char pad_2C[0x2C];
} DiscoveryParticlesMoveFadeParticle;

typedef struct DiscoveryParticlesMoveFadeState {
    u32 flags_00;
    unsigned char pad_04[0x14];
    s32 frame_18;
    void *vertices_1C;
    DiscoveryParticlesMoveFadeParticle *particles_20;
    u32 count_24;
} DiscoveryParticlesMoveFadeState;

#pragma fp_contract on

/* Velocity component truncated to whole units and scaled by the remaining
   fade: amount * (1 - fraction), written as -amount * fraction + amount. */
static inline f32 faded_velocity(f32 velocity, f32 fraction)
{
    s32 amount = (s32)velocity;
    return (f32)(-amount) * fraction + (f32)amount;
}

void discovery_particles_move_fade(DiscoveryParticlesMoveFadeState *state)
{
    u32 count;
    DiscoveryParticlesMoveFadeParticle *particle;
    f32 fraction;
    s32 start;
    f32 *position;
    f32 *velocity;

    particle = state->particles_20;
    count = state->count_24;
    if (state->flags_00 & 0x40000) {
        do {
            start = particle->frame_28;
            if (state->frame_18 < start) {
                particle->fade_18 = 0.0f;
                ++particle;
                continue;
            }
            fraction = (f32)(state->frame_18 - start) / (f32)(15 - start);
            particle->fade_18 = fraction;
            /* Walk position and velocity together, as the sibling particle
               updaters discovery_particles_segments and discovery_particles_spawn do. */
            position = particle->position_00;
            velocity = particle->velocity_1C;
            *position++ += faded_velocity(*velocity++, fraction);
            *position++ += faded_velocity(*velocity++, fraction);
            *position++ += faded_velocity(*velocity++, fraction);
            ++particle;
        } while (--count);
    } else {
        do {
            if (state->frame_18 < particle->frame_28) {
                ++particle;
                continue;
            }
            position = particle->position_00;
            velocity = particle->velocity_1C;
            *position++ += *velocity++;
            *position++ += *velocity++;
            *position++ += *velocity++;
            ++particle;
        } while (--count);
    }
}

#pragma fp_contract reset

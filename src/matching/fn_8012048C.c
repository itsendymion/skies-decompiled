typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct DiscoveryParticlesSegmentsVec3 {
    f32 x;
    f32 y;
    f32 z;
} DiscoveryParticlesSegmentsVec3;

typedef struct DiscoveryParticlesSegmentsVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} DiscoveryParticlesSegmentsVertex;

typedef struct DiscoveryParticlesSegmentsPalette {
    u32 colors[4];
} DiscoveryParticlesSegmentsPalette;

typedef struct DiscoveryParticlesSegmentsParticle {
    f32 position_00[3];
    f32 acceleration_0C[3];
    f32 fade_18;
    f32 velocity_1C[3];
    s32 frame_28;
    u8 pad_2C[0x28];
    u8 rgba_54[4];
} DiscoveryParticlesSegmentsParticle;

typedef struct DiscoveryParticlesSegmentsState {
    u32 flags_00;
    u8 pad_04[0x14];
    s32 frame_18;
    DiscoveryParticlesSegmentsVertex *vertices_1C;
    DiscoveryParticlesSegmentsParticle *particles_20;
    s32 count_24;
} DiscoveryParticlesSegmentsState;

extern const f32 lbl_8034A03C;
extern const f32 lbl_8034A074;
extern const f32 lbl_8034A098;

extern void beam_quad_build(f32 alpha, const DiscoveryParticlesSegmentsVec3 *start, const DiscoveryParticlesSegmentsVec3 *end, DiscoveryParticlesSegmentsVertex *vertices, const DiscoveryParticlesSegmentsPalette *palette);

#pragma fp_contract on

void discovery_particles_segments(DiscoveryParticlesSegmentsState *state)
{
    s32 count = state->count_24;
    DiscoveryParticlesSegmentsParticle *particle = state->particles_20;
    DiscoveryParticlesSegmentsVertex *vertices = state->vertices_1C;
    f32 end[3];
    u32 flags;
    s32 delta;
    s32 distance;
    f32 alpha;
    const DiscoveryParticlesSegmentsPalette *palette;
    f32 *position;
    f32 *velocity;
    f32 *dst;

    do {
        flags = state->flags_00;
        if (flags & 0x100000) {
            distance = state->frame_18 - 14;
            delta = distance;
            if (distance < 0) {
                delta = -distance;
            }
            if (delta <= 10) {
                alpha = (f32)delta / lbl_8034A098;
            } else {
                alpha = lbl_8034A03C;
            }
        } else {
            alpha = lbl_8034A03C - particle->fade_18;
        }
        if (flags & 0x1000000) {
            palette = (const DiscoveryParticlesSegmentsPalette *)particle->rgba_54;
        } else {
            palette = 0;
        }
        /* Walk position and velocity into the segment end point, then rewind
           both: retail keeps the walked ends (addi r3,+0xC / addi r7,+0x28 in
           both arms) and rewinds with subi r3,r3,0xC / -0xC(r7) displacements,
           the same walk-and-rewind idiom as the sibling discovery_particles_spawn. */
        position = particle->position_00;
        velocity = particle->velocity_1C;
        dst = end;
        if (flags & 2) {
            *dst++ = *velocity++ * lbl_8034A074 + *position++;
            *dst++ = *velocity++ * lbl_8034A074 + *position++;
            *dst++ = *velocity++ * lbl_8034A074 + *position++;
        } else {
            *dst++ = *position++ + *velocity++;
            *dst++ = *position++ + *velocity++;
            *dst++ = *position++ + *velocity++;
        }
        position -= 3;
        velocity -= 3;
        velocity[0] += particle->acceleration_0C[0];
        velocity[1] += particle->acceleration_0C[1];
        velocity[2] += particle->acceleration_0C[2];
        beam_quad_build(alpha, (DiscoveryParticlesSegmentsVec3 *)position, (DiscoveryParticlesSegmentsVec3 *)end, vertices, palette);
        vertices += 4;
        particle++;
    } while (--count != 0);
}

#pragma fp_contract reset

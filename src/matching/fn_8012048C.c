typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn8012048CVec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn8012048CVec3;

typedef struct Fn8012048CVertex {
    f32 x;
    f32 y;
    f32 z;
    u32 color;
} Fn8012048CVertex;

typedef struct Fn8012048CPalette {
    u32 colors[4];
} Fn8012048CPalette;

typedef struct Fn8012048CParticle {
    f32 position_00[3];
    f32 acceleration_0C[3];
    f32 fade_18;
    f32 velocity_1C[3];
    s32 frame_28;
    u8 pad_2C[0x28];
    u8 rgba_54[4];
} Fn8012048CParticle;

typedef struct Fn8012048CState {
    u32 flags_00;
    u8 pad_04[0x14];
    s32 frame_18;
    Fn8012048CVertex *vertices_1C;
    Fn8012048CParticle *particles_20;
    s32 count_24;
} Fn8012048CState;

extern const f32 lbl_8034A03C;
extern const f32 lbl_8034A074;
extern const f32 lbl_8034A098;

extern void beam_quad_build(f32 alpha, const Fn8012048CVec3 *start, const Fn8012048CVec3 *end, Fn8012048CVertex *vertices, const Fn8012048CPalette *palette);

#pragma fp_contract on

void discovery_particles_segments(Fn8012048CState *state)
{
    s32 count = state->count_24;
    Fn8012048CParticle *particle = state->particles_20;
    Fn8012048CVertex *vertices = state->vertices_1C;
    f32 end[3];
    u32 flags;
    s32 delta;
    s32 distance;
    f32 alpha;
    const Fn8012048CPalette *palette;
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
            palette = (const Fn8012048CPalette *)particle->rgba_54;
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
        beam_quad_build(alpha, (Fn8012048CVec3 *)position, (Fn8012048CVec3 *)end, vertices, palette);
        vertices += 4;
        particle++;
    } while (--count != 0);
}

#pragma fp_contract reset

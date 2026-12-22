typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct DiscoveryParticlesBuildQuadsInput {
    Vec3f position;
    f32 speed_0C;
    f32 speed_10;
    f32 speed_14;
    u8 pad_18[0x20];
    s32 angle_38;
    u8 pad_3C[4];
    s32 angle_40;
    u8 pad_44[0x10];
    u32 color_54;
} DiscoveryParticlesBuildQuadsInput;

typedef struct DiscoveryParticlesBuildQuadsCorner {
    Vec3f position;
    u32 color;
} DiscoveryParticlesBuildQuadsCorner;

typedef struct DiscoveryParticlesBuildQuadsVertex {
    DiscoveryParticlesBuildQuadsCorner corners[4];
} DiscoveryParticlesBuildQuadsVertex;

typedef struct DiscoveryParticlesBuildQuadsState {
    u32 flags_00;
    s32 mode_04;
    u8 pad_08[0x10];
    s32 timer_18;
    DiscoveryParticlesBuildQuadsVertex *vertices_1C;
    DiscoveryParticlesBuildQuadsInput *inputs_20;
    s32 count_24;
} DiscoveryParticlesBuildQuadsState;

extern f32 angle_cosine_16bit(s32 angle);
extern u32 fn_8025A1A4(f32 value);
extern void discovery_particles_rotate(DiscoveryParticlesBuildQuadsState *state);

extern const u32 discovery_particle_color;
extern const f32 discovery_particle_quad_offset[3];

#pragma fp_contract on

static inline u32 fn_8011F8A8_fade(DiscoveryParticlesBuildQuadsState *state, const u32 *source) {
    f32 factor;
    u32 color;
    u32 alpha;

    if (state->timer_18 < 15) {
        factor = (f32)state->timer_18 / 15.0f;
    } else {
        factor = 1.0f - (f32)(state->timer_18 - 15) / 15.0f;
    }
    color = *source;
    alpha = fn_8025A1A4(factor * (f32)(color >> 24)) << 24;
    return alpha | (color & 0x00FFFFFF);
}

void discovery_particles_build_quads(DiscoveryParticlesBuildQuadsState *state) {
    s32 count;
    DiscoveryParticlesBuildQuadsInput *input;
    DiscoveryParticlesBuildQuadsVertex *current;
    DiscoveryParticlesBuildQuadsVertex *vertex;
    const f32 *offset;
    u32 color;
    f32 ten;
    double tenth;
    f32 step;
    f32 vx;
    f32 vz;
    f32 vy;
    f32 s;
    f32 c;

    offset = discovery_particle_quad_offset;
    count = state->count_24;
    input = state->inputs_20;
    vertex = state->vertices_1C;
    tenth = 0.1;
    ten = 10.0f;
    step = 1.0f / 60.0f;
    do {
        current = vertex;
        vertex++;
        vx = input->speed_0C * step;
        vz = -input->speed_10 * step;
        vy = input->speed_14 * step;
        s = angle_cosine_16bit(input->angle_38);
        c = angle_cosine_16bit(input->angle_40);
        switch (state->mode_04) {
        case 0:
            vx += s;
            vy += c;
            break;
        case 1:
        case 2:
            vy += c;
            vx += 3.0f * s;
            break;
        }
        if (state->flags_00 & 0x01000000) {
            color = fn_8011F8A8_fade(state, &input->color_54);
        } else {
            color = fn_8011F8A8_fade(state, &discovery_particle_color);
        }
        vx *= tenth;
        vy *= tenth;
        vz *= ten;
        vx += *offset++;
        vz += *offset++;
        vy += *offset++;
        offset -= 3;
        input->position.x += vx;
        input->position.y += vz;
        input->position.z += vy;
        input++;
        current->corners[0].position.x += vx;
        current->corners[0].position.y += vz;
        current->corners[0].position.z += vy;
        current->corners[0].color = color;
        current->corners[1].position.x += vx;
        current->corners[1].position.y += vz;
        current->corners[1].position.z += vy;
        current->corners[1].color = color;
        current->corners[2].position.x += vx;
        current->corners[2].position.y += vz;
        current->corners[2].position.z += vy;
        current->corners[2].color = color;
        current->corners[3].position.x += vx;
        current->corners[3].position.y += vz;
        current->corners[3].position.z += vy;
        current->corners[3].color = color;
    } while (--count != 0);
    discovery_particles_rotate(state);
}

#pragma fp_contract reset

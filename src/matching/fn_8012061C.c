typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct DiscoveryParticlesSpawnInput {
    u8 pad_00[0x38];
    f32 position_38[3];
} DiscoveryParticlesSpawnInput;

typedef struct DiscoveryParticlesSpawnOutput {
    f32 position_00[3];
    f32 acceleration_0C[3];
    u8 pad_18[4];
    f32 velocity_1C[3];
    s32 frame_28;
    u8 pad_2C[0x28];
    u8 rgba_54[4];
} DiscoveryParticlesSpawnOutput;

typedef struct DiscoveryParticlesSpawnState {
    u32 flags_00;
    u8 pad_04[0x1C];
    DiscoveryParticlesSpawnOutput *output_20;
    s32 count_24;
    u8 pad_28[0x18];
    DiscoveryParticlesSpawnInput *input_40;
} DiscoveryParticlesSpawnState;

extern const f32 discovery_particle_acceleration[3];
extern const f32 discovery_particle_base[3];
extern f32 math_signed_sqrt(double value);
extern int game_rand(void);

#pragma fp_contract on

void discovery_particles_spawn(DiscoveryParticlesSpawnState *state)
{
    s32 count = state->count_24;
    f32 *position = state->input_40->position_38;
    const f32 *acceleration = discovery_particle_acceleration;
    DiscoveryParticlesSpawnOutput *output = state->output_20;
    f32 max = 5.0f;
    f32 inverse;
    f32 x, y, z;
    f32 base_x = discovery_particle_base[0];
    f32 base_y = discovery_particle_base[1];
    f32 base_z = discovery_particle_base[2];
    f32 spread = (f32)(0.5 * max);
    f32 length, magnitude;
    f32 *dst;

    do {
        /* Walk the source vector and rewind it: retail keeps the pointer's
           net zero step as addi r29,r29,0 (and addi r28,r28,0 below). */
        dst = output->position_00;
        *dst++ = *position++;
        *dst++ = *position++;
        *dst++ = *position++;
        position -= 3;

        x = max * (3.0517578125e-05f * (f32)game_rand()) - spread;
        y = max * (3.0517578125e-05f * (f32)game_rand()) - spread;
        z = max * (3.0517578125e-05f * (f32)game_rand()) - spread;

        length = math_signed_sqrt((z * z) + ((x * x) + (y * y)));
        if (length) {
            inverse = 1.0f / length;
        } else {
            inverse = 1.0f;
        }

        if ((state->flags_00 & 0x10000) != 0) {
            magnitude = 5.0f * inverse;
        } else {
            magnitude = inverse * (5.0f * (3.0517578125e-05f * (f32)game_rand()));
        }

        output->velocity_1C[0] = magnitude * x + base_x;
        output->velocity_1C[1] = magnitude * y + base_y;
        output->velocity_1C[2] = magnitude * z + base_z;

        if ((state->flags_00 & 0x20000) != 0) {
            output->frame_28 = 0;
        } else {
            output->frame_28 = game_rand() % 15;
            if (output->frame_28 < 0) {
                output->frame_28 = 0;
            }
        }

        dst = output->acceleration_0C;
        *dst++ = *acceleration++;
        *dst++ = *acceleration++;
        *dst++ = *acceleration++;
        acceleration -= 3;

        if ((state->flags_00 & 0x1000000) != 0) {
            output->rgba_54[0] = (u8)(game_rand() % 127 + 128);
            output->rgba_54[1] = (u8)game_rand();
            output->rgba_54[2] = (u8)game_rand();
            output->rgba_54[3] = (u8)game_rand();
        }

        output++;
    } while (--count != 0);
}

#pragma fp_contract reset

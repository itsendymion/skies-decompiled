typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

/* 0x58-byte particle node: values_2C[0..2] are the per-axis amplitudes written
   back by the mode switch, values_2C[3..8] are three (angle, angle) pairs that
   drift by a random step every update. */
typedef struct DiscoveryParticlesAngleWalkNode {
    u8 pad_00[0x0C];
    Vec3f scale_0C;
    u8 pad_18[0x2C - 0x18];
    s32 values_2C[9];
    u8 pad_50[0x58 - 0x50];
} DiscoveryParticlesAngleWalkNode;

typedef struct DiscoveryParticlesAngleWalkOwner {
    u8 pad_00[4];
    s32 mode_04;
    u8 pad_08[0x20 - 0x08];
    DiscoveryParticlesAngleWalkNode *nodes_20;
    s32 count_24;
} DiscoveryParticlesAngleWalkOwner;

extern const f32 discovery_particle_axis[3];

extern s32 game_rand(void);
extern f32 angle_cosine_16bit(s32 angle);
extern f32 angle_sine_16bit(s32 angle);

#pragma fp_contract on

void discovery_particles_angle_walk(DiscoveryParticlesAngleWalkOwner *owner)
{
    s32 sums[3];
    s32 *sum_base = sums;
    s32 count = owner->count_24;
    DiscoveryParticlesAngleWalkNode *node = owner->nodes_20;
    s32 *values;
    const f32 *axis = discovery_particle_axis;
    s32 *value;
    s32 *sum;
    s32 j;
    s32 i;
    s32 amount;
    f32 *dst;
    f32 total;
    f32 wave;
    f32 cosine;

    do {
        sums[0] = 0;
        sums[1] = 0;
        sums[2] = 0;
        total = 0.0f;
        values = node->values_2C;
        for (i = 3; i < 9; i++) {
            values[i] += 910.0f * ((1.0f / 32768.0f) * (f32)game_rand());
        }
        for (j = 0, value = values, sum = sum_base; j < 3; j++, value += 2, sum++) {
            cosine = angle_cosine_16bit(value[3]);
            wave = cosine + angle_sine_16bit(value[4]);
            amount = (65536.0f / 360.0f) * (2.0f + wave);
            if (amount < 0) {
                amount = (s32)(0U - (u32)amount);
            }
            *sum += amount;
            if (wave < 0.0f) {
                wave = -wave;
            }
            total += wave;
        }
        switch (owner->mode_04) {
        case 0:
            sums[0] *= 5.0f;
            values[0] = sums[0];
            sums[1] *= 5.0f;
            values[1] = sums[1];
            sums[2] *= 5.0f;
            values[2] = sums[2];
            total = 2.8f * total + 1.0f;
            break;
        case 1:
            sums[0] *= 3;
            values[0] = sums[0];
            sums[1] *= 3;
            values[1] = sums[1];
            sums[2] *= 3;
            values[2] = sums[2];
            total = 1.8f * total + 0.2f;
            break;
        case 2:
            sums[0] *= 2;
            values[0] = sums[0];
            sums[1] *= 2;
            values[1] = sums[1];
            sums[2] *= 2;
            values[2] = sums[2];
            total += 0.1f;
            break;
        }
        /* Walk the constant axis and rewind it, as accepted discovery_particles_spawn does:
           retail keeps the pointer's net zero step as addi r26,r26,0. */
        dst = &node->scale_0C.x;
        *dst++ = total * *axis++;
        *dst++ = total * *axis++;
        *dst++ = total * *axis++;
        axis -= 3;
        node++;
    } while (--count != 0);
}

#pragma fp_contract reset

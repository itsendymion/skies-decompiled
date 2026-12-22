typedef signed int s32;
typedef unsigned int u32;
typedef unsigned char u8;
typedef float f32;

typedef struct DiscoveryParticlesSeedInput {
    f32 x;
    f32 y;
    f32 z;
    f32 value_0C;
    f32 value_10;
    f32 value_14;
    f32 value_18;
    u32 color_1C;
    f32 value_20;
    f32 value_24;
    f32 value_28;
    u32 random_2C[3];
    u32 value_38;
    u32 color_3C;
    u32 value_40;
    u32 value_44;
    u32 value_48;
    u32 value_4C;
    f32 spread;
    u32 color_54;
} DiscoveryParticlesSeedInput;

typedef struct DiscoveryParticlesSeedVertex {
    f32 x0;
    f32 y0;
    f32 z0;
    u32 color0;
    f32 x1;
    f32 y1;
    f32 z1;
    u32 color1;
    f32 x2;
    f32 y2;
    f32 z2;
    u32 color2;
    f32 x3;
    f32 y3;
    f32 z3;
    u32 color3;
} DiscoveryParticlesSeedVertex;

typedef struct DiscoveryParticlesSeedState {
    u32 flags;
    s32 mode;
    u8 pad_08[0x14];
    DiscoveryParticlesSeedVertex *vertices;
    DiscoveryParticlesSeedInput *inputs;
    s32 count;
} DiscoveryParticlesSeedState;

extern s32 game_rand(void);
extern u32 discovery_particle_color;
static const f32 lbl_8034A038 = 0.0f;
static const f32 lbl_8034A068 = 3.0517578125e-05f;
static const f32 lbl_8034A070 = 2.0f;
static const double lbl_8034A0A8 = 0.5;
extern void discovery_particles_rotate(DiscoveryParticlesSeedState *state);

void discovery_particles_seed(DiscoveryParticlesSeedState *state)
{
    s32 i;
    DiscoveryParticlesSeedInput *input;
    DiscoveryParticlesSeedVertex *current;
    DiscoveryParticlesSeedVertex *vertex;
    u32 *randomValues;
    s32 j;
    s32 randomNumber;
    u32 color;
    u8 *colorBytes;
    f32 zero;
    double half;
    f32 two;
    f32 scale;
    f32 randomScale;
    f32 x;
    f32 y;
    f32 z;
    f32 spread;

    color = discovery_particle_color;
    colorBytes = (u8 *)&color;
    colorBytes[0] = 0;
    i = state->count;
    vertex = state->vertices;
    input = state->inputs;
    half = lbl_8034A0A8;
    zero = lbl_8034A038;
    scale = lbl_8034A068;
    two = lbl_8034A070;

    do {
        current = vertex;
        ++vertex;
        if ((state->flags & 0x01000000) != 0) {
            colorBytes[0] = (u8)((game_rand() % 0x7F) + 0x80);
            colorBytes[1] = (u8)game_rand();
            colorBytes[2] = (u8)game_rand();
            colorBytes[3] = (u8)game_rand();
            input->color_54 = color;
            colorBytes[0] = 0;
        }

        x = input->x;
        y = input->y;
        z = input->z;
        randomNumber = game_rand();
        randomValues = (u32 *)input;
        j = 0;
        randomScale = (f32)randomNumber;
        randomScale = scale * randomScale;
        input->spread = two - randomScale;
        spread = (f32)(half * input->spread);

        current->x0 = x - spread;
        current->y0 = y;
        current->z0 = z - spread;
        current->color0 = color;
        current->x1 = x - spread;
        current->y1 = y;
        current->z1 = z + spread;
        current->color1 = color;
        current->x2 = x + spread;
        current->y2 = y;
        current->z2 = z - spread;
        current->color2 = color;
        current->x3 = x + spread;
        current->y3 = y;
        current->z3 = z + spread;
        current->color3 = color;

        do {
            randomValues[11] = game_rand();
            ++j;
            ++randomValues;
        } while (j < 3);

        input->value_0C = zero;
        --i;
        input->value_10 = zero;
        input->value_14 = zero;
        input->value_18 = zero;
        ++input;
    } while (i != 0);

    discovery_particles_rotate(state);
}

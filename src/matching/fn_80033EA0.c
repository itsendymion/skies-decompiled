typedef float f32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct BattleEffectStateUpdateColoursAux {
    u16 values[8];
} BattleEffectStateUpdateColoursAux;

typedef struct BattleEffectStateUpdateColoursCarrier {
    f32 *state;
    u32 *colors;
    BattleEffectStateUpdateColoursAux *aux;
    int count;
} BattleEffectStateUpdateColoursCarrier;

typedef struct BattleEffectStateUpdateColoursSource {
    u8 pad0[4];
    f32 vector0[3];
    f32 vector1[3];
    u8 pad1c[0x20];
    u8 color0[4];
    u8 color1[4];
    u8 color2[4];
    u8 color3[4];
} BattleEffectStateUpdateColoursSource;

extern void battle_vec3_copy(f32 *src, f32 *dst);

void battle_effect_state_update_colours(BattleEffectStateUpdateColoursCarrier *carrier, BattleEffectStateUpdateColoursSource *source,
                 f32 delta_x, f32 delta_z, u8 mode) {
    battle_vec3_copy(source->vector0, carrier->state);
    switch (mode) {
    default:
        carrier->state[1] -= delta_z;
        break;
    case 1:
        carrier->state[0] -= delta_x;
        break;
    case 2:
        carrier->state[0] -= delta_x;
        carrier->state[2] -= delta_z;
        break;
    }

    carrier->aux->values[0] = 0;
    carrier->aux->values[1] = 0;
    carrier->colors[0] = ((u32)source->color0[1] << 24) |
                         ((u32)source->color0[2] << 16) |
                         ((u32)source->color0[3] << 8) |
                         source->color0[0];
    battle_vec3_copy(source->vector0, carrier->state + 3);
    switch (mode) {
    default:
        carrier->state[4] += delta_z;
        break;
    case 1:
        carrier->state[3] += delta_x;
        break;
    case 2:
        carrier->state[3] += delta_x;
        carrier->state[5] += delta_z;
        break;
    }

    carrier->aux->values[2] = 0xff;
    carrier->aux->values[3] = 0;
    carrier->colors[1] = ((u32)source->color1[1] << 24) |
                         ((u32)source->color1[2] << 16) |
                         ((u32)source->color1[3] << 8) |
                         source->color1[0];
    battle_vec3_copy(source->vector1, carrier->state + 6);
    switch (mode) {
    default:
        carrier->state[7] += delta_z;
        break;
    case 1:
        carrier->state[6] += delta_x;
        break;
    case 2:
        carrier->state[6] += delta_x;
        carrier->state[8] += delta_z;
        break;
    }

    carrier->aux->values[4] = 0xff;
    carrier->aux->values[5] = 0xff;
    carrier->colors[2] = ((u32)source->color2[1] << 24) |
                         ((u32)source->color2[2] << 16) |
                         ((u32)source->color2[3] << 8) |
                         source->color2[0];
    battle_vec3_copy(source->vector1, carrier->state + 9);
    switch (mode) {
    default:
        carrier->state[10] -= delta_z;
        break;
    case 1:
        carrier->state[9] -= delta_x;
        break;
    case 2:
        carrier->state[9] -= delta_x;
        carrier->state[11] -= delta_z;
        break;
    }

    carrier->aux->values[6] = 0;
    carrier->aux->values[7] = 0xff;
    carrier->colors[3] = ((u32)source->color3[1] << 24) |
                         ((u32)source->color3[2] << 16) |
                         ((u32)source->color3[3] << 8) |
                         source->color3[0];
}

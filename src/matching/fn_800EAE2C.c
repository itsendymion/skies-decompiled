typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct EsahaitiProximityStepNode {
    u8 pad_00[0x24];
    s32 id_24;
    u32 rate_28;
} EsahaitiProximityStepNode;

typedef struct EsahaitiProximityStepInner {
    u8 pad_00[0x10];
    EsahaitiProximityStepNode *node_10;
    u8 pad_14[0xC];
    void *model_20;
} EsahaitiProximityStepInner;

typedef struct EsahaitiProximityStepRoute {
    u8 pad_000[0x38];
    Vec3f position_38;
    u8 pad_044[0x184];
    EsahaitiProximityStepInner *inner_1C8;
    u8 pad_1CC[0x30];
    s16 level_1FC;
    u8 pad_1FE[2];
    s16 frame_200;
    s16 timer_202;
    u8 pad_204[2];
    s16 delay_206;
    u8 pad_208[0x34];
    u32 handle_23C;
    u8 pad_240[0xC];
    f32 distance_24C;
    f32 scale_250;
} EsahaitiProximityStepRoute;

typedef struct EsahaitiProximityStepObject {
    u8 pad_00[0x38];
    Vec3f position_38;
} EsahaitiProximityStepObject;

typedef struct EsahaitiProximityStepEffect {
    f32 scale_00;
    f32 scale_04;
    u8 pad_08[4];
    f32 speed_0C;
    f32 speed_10;
    u32 zero_14;
    void *model_18;
    s16 *frames_1C;
} EsahaitiProximityStepEffect;

extern u32 esahaiti_proximity_initialized;
extern s32 player_script_held;
extern u32 event_flag_bits[];
extern u8 game_progress[];
typedef struct EsahaitiProximityStepGlobal {
    u8 pad_0000[0x15C8];
    s32 paused_15C8;
} EsahaitiProximityStepGlobal;

extern EsahaitiProximityStepGlobal field_script_state;
extern const f32 lbl_803497F0;
extern const f32 lbl_803497F4;
extern const f32 lbl_803497F8;
extern const f32 lbl_803497FC;

extern f32 geometry_points_distance(Vec3f *from, Vec3f *to);
extern s32 sound_effect_play(s32 first, s32 second, s32 third);
extern s32 game_rand(void);
extern f32 screen_depth_map_range(f32 value);
extern void sprite_draw_record(void *sprite, s32 frame, s32 mode, f32 depth);


static inline void fn_800EAE2C_alarm(EsahaitiProximityStepRoute *route, s32 limit, s32 modulo, s32 bonus) {
    if (route->timer_202 > limit - route->delay_206 && field_script_state.paused_15C8 == 0 &&
        player_script_held == 0) {
        route->handle_23C = sound_effect_play(0, 1, 0x26);
        route->timer_202 = 0;
        route->delay_206 = (s16)game_rand() % modulo;
        if (game_rand() % 5 == 0) {
            route->delay_206 = (s16)game_rand() % 20 + bonus;
        }
    }
}

s32 esahaiti_proximity_step(EsahaitiProximityStepObject *object, EsahaitiProximityStepRoute *route) {
    EsahaitiProximityStepEffect effect;
    s16 limits[15] = {6, 6, 6, 6, 1, 1, 1, 1, 1, 3, 3, 3, 3, 3, 3};
    s16 frames[15][10] = {
        {0x54, 0x54, 0, 0, 0, 0, 0x53, 0x53, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0, 0xA7, 0x53, 0, 0},
        {0x54, 0x54, 0, 0, 0, 0, 0x53, 0x53, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0, 0xA7, 0x53, 0, 0},
        {0x54, 0x54, 0, 0, 0xA8, 0, 0xFB, 0x53, 0, 0},
        {0x54, 0x54, 0, 0, 0, 0x54, 0x53, 0xA7, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0x54, 0xA7, 0xA7, 0, 0},
        {0x54, 0x54, 0, 0, 0xA8, 0x54, 0xFB, 0xA7, 0, 0},
        {0x54, 0x54, 0, 0, 0, 0xA8, 0x53, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0xA8, 0xA7, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0xA8, 0xA8, 0xFB, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0xA8, 0xA7, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0xA8, 0xA8, 0xFB, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0x54, 0xA8, 0xA7, 0xFB, 0, 0},
        {0x54, 0x54, 0, 0, 0xA8, 0xA8, 0xFB, 0xFB, 0, 0},
    };
    Vec3f from;
    Vec3f to;
    EsahaitiProximityStepNode *node;
    u32 bit;
    s32 flagged;
    f32 scale;
    f32 distance;
    s16 frame;
    s16 level;

    if (esahaiti_proximity_initialized == 0) {
        game_progress[0xB4D] = 0;
        event_flag_bits[0x22] &= ~0x80;
        esahaiti_proximity_initialized = 1;
    }
    node = route->inner_1C8->node_10;
    bit = node->id_24 + 0xA00;
    flagged = event_flag_bits[bit >> 5] & (1 << (bit & 0x1F));
    flagged = flagged != 0;
    if (flagged) {
        return 0;
    }
    scale = (f32)(node->rate_28 / 10);
    from.x = object->position_38.x;
    from.y = object->position_38.y;
    from.z = object->position_38.z;
    to.x = route->position_38.x;
    to.y = route->position_38.y;
    to.z = route->position_38.z;
    distance = geometry_points_distance(&from, &to);
    route->distance_24C = distance;
    route->scale_250 = scale;
    if (distance < lbl_803497F4 * scale) {
        game_progress[0xB4D] = 1;
        event_flag_bits[0x22] |= 0x80;
        effect.zero_14 = 0;
        effect.model_18 = route->inner_1C8->model_20;
        effect.speed_0C = 0.5f;
        effect.speed_10 = 0.5f;
        effect.scale_00 = 48.0f;
        effect.scale_04 = 48.0f;
        effect.frames_1C = frames[route->level_1FC];
        frame = route->frame_200++;
        if (frame >= limits[route->level_1FC]) {
            route->frame_200 = 0;
            level = route->level_1FC;
            route->level_1FC = level + 1;
            if (level >= 14) {
                route->level_1FC = 0;
            }
        }
        if (player_script_held == 0) {
            sprite_draw_record(&effect, 0, 0x21, screen_depth_map_range(-1.5f));
        }
        if (route->timer_202 > 30 - route->delay_206 && field_script_state.paused_15C8 == 0 &&
            player_script_held == 0) {
            route->handle_23C = sound_effect_play(0, 1, 0x26);
            route->timer_202 = 0;
            route->delay_206 = (s16)game_rand() % 20;
        }
    } else if (distance < lbl_803497F8 * scale) {
        game_progress[0xB4D] = 2;
        fn_800EAE2C_alarm(route, 0x32, 0x19, 0x14);
    } else if (distance < lbl_803497FC * scale) {
        game_progress[0xB4D] = 3;
        fn_800EAE2C_alarm(route, 0x46, 0x23, 0x28);
    } else if (distance < lbl_803497F0 * scale) {
        game_progress[0xB4D] = 4;
        fn_800EAE2C_alarm(route, 0x5A, 0x2D, 0x3C);
    } else {
        return 0;
    }
    if (field_script_state.paused_15C8 == 0) {
        route->timer_202++;
    } else {
        route->timer_202 = 0;
    }
    return 1;
}

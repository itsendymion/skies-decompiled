typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Fn800D2E60Channel {
    f32 value_00;
    f32 target_04;
    f32 factor_08;
    s32 angle_0C;
    s32 step_10;
    s32 count_14;
} Fn800D2E60Channel;

typedef struct Fn800D2E60Pair {
    u32 word_00;
    u32 word_04;
} Fn800D2E60Pair;

typedef struct Fn800D2E60Layer {
    s8 flag_00;
    s8 mode_01;
    s8 enabled_02;
    s8 kind_03;
    s16 level_04;
    s16 ready_06;
    Fn800D2E60Pair pair_08;
    u32 word_10;
    u8 pad_14[4];
    f32 float_18;
    f32 float_1C;
    f32 float_20;
    f32 float_24;
    u16 target_28;
    u16 field_2A;
    u8 pad_2C[4];
    u32 field_30;
    u8 pad_34[8];
    s32 count_3C;
} Fn800D2E60Layer;

typedef struct Fn800D2E60Fade {
    s16 state_00[2];
    Fn800D2E60Channel channels_04[2];
} Fn800D2E60Fade;

typedef struct Fn800D2E60Output {
    f32 value_00;
    s32 angle_04;
} Fn800D2E60Output;

typedef struct Fn800D2E60Outputs {
    u8 pad_00[0x3C];
    Fn800D2E60Output outputs_3C[2];
} Fn800D2E60Outputs;

typedef struct Fn800D2E60Record {
    u8 pad_00[0x34];
    s32 value_34;
    u8 pad_38[0x30];
} Fn800D2E60Record;

typedef struct Fn800D2E60Block {
    s32 count_00;
    Fn800D2E60Record *records_04;
} Fn800D2E60Block;

typedef struct Fn800D2E60Node {
    u8 pad_00[4];
    Fn800D2E60Block *block_04;
    u8 pad_08[0x28];
    struct Fn800D2E60Node *next_30;
} Fn800D2E60Node;

typedef struct Fn800D2E60Owner {
    u8 pad_00[0x1B8];
    struct Fn800D2E60Target *target_1B8;
} Fn800D2E60Owner;

typedef struct Fn800D2E60Target {
    u8 pad_00[0x2A];
    u16 id_2A;
} Fn800D2E60Target;

/* The fade module's private state, held together in one section base by
 * retail (translation-unit-local objects); the 0x4C block between the fade
 * channels and the layers belongs to the neighbouring functions. */
static Fn800D2E60Fade fade_waves;
static u8 fade_layer_tweens[0x4C];
static Fn800D2E60Layer fade_layer_request;
static Fn800D2E60Layer fade_layer_current;

/* Matching-only emission-order aid: the retail unit lays its objects out in
 * this order because earlier functions of the unit touch them first; the
 * selector drops this helper's text. */
void *fn_800D2E60_state(u32 which)
{
    if (which == 0) {
        return &fade_waves;
    }
    if (which == 1) {
        return fade_layer_tweens;
    }
    if (which == 2) {
        return &fade_layer_request;
    }
    return &fade_layer_current;
}
extern u8 live_camera[];
extern Fn800D2E60Owner *player_actor;
extern Fn800D2E60Node *field_data_registry;
extern s32 field_fog_enabled;
extern const f32 lbl_80349400;
extern const f32 lbl_80349418;

extern void fade_layer_tween_step(void);
extern void light_area_switch_record(void);
extern void boot_store_three_words(u32 first, u32 second, u32 third);
extern s32 angle_difference_wrapped(s32 angle, s32 offset);
extern s32 game_rand(void);

static inline void step_channel(s32 index)
{
    s32 before;
    s32 after;

    switch (fade_waves.state_00[index]) {
    case 0:
        break;
    case 1:
        if (fade_waves.channels_04[index].count_14 > 0) {
            if (fade_waves.channels_04[index].count_14 == 1) {
                fade_waves.channels_04[index].value_00 = fade_waves.channels_04[index].target_04;
                if (0.0f >= fade_waves.channels_04[index].target_04) {
                    fade_waves.channels_04[index].step_10 = 0;
                    *(f32 *)(live_camera + 0x3C + index * 8) = 0.0f;
                    fade_waves.channels_04[index].angle_0C = 0;
                    fade_waves.state_00[index] = 0;
                }
            } else {
                fade_waves.channels_04[index].value_00 +=
                    (fade_waves.channels_04[index].target_04 - fade_waves.channels_04[index].value_00) /
                    (f32)fade_waves.channels_04[index].count_14;
            }
            fade_waves.channels_04[index].count_14--;
        }
        if (fade_waves.channels_04[index].step_10 > 0) {
            fade_waves.channels_04[index].angle_0C += fade_waves.channels_04[index].step_10;
            *(s32 *)(live_camera + 0x40 + index * 8) = fade_waves.channels_04[index].angle_0C;
            *(f32 *)(live_camera + 0x3C + index * 8) =
                fade_waves.channels_04[index].value_00 * (lbl_80349418 * (f32)game_rand());
        }
        break;
    case 2:
        before = angle_difference_wrapped(fade_waves.channels_04[index].angle_0C, 0x4000);
        fade_waves.channels_04[index].angle_0C += fade_waves.channels_04[index].step_10;
        after = angle_difference_wrapped(fade_waves.channels_04[index].angle_0C, 0x4000);
        if ((before ^ after) < 0) {
            fade_waves.channels_04[index].value_00 *= fade_waves.channels_04[index].factor_08;
            if (lbl_80349400 >= fade_waves.channels_04[index].value_00) {
                *(f32 *)(live_camera + 0x3C + index * 8) = 0.0f;
                fade_waves.channels_04[index].step_10 = 0;
                fade_waves.channels_04[index].angle_0C = 0;
                fade_waves.state_00[index] = 0;
            }
        }
        if (fade_waves.channels_04[index].step_10 > 0) {
            *(s32 *)(live_camera + 0x40 + index * 8) = fade_waves.channels_04[index].angle_0C;
            *(f32 *)(live_camera + 0x3C + index * 8) = fade_waves.channels_04[index].value_00;
        }
        break;
    }
}

void light_area_step(void)
{
    Fn800D2E60Node *node;
    Fn800D2E60Block *block;
    Fn800D2E60Record *record;
    s32 remaining;
    s32 value;
    s32 mode;
    u16 id;

    fade_layer_tween_step();
    if (fade_layer_request.flag_00 == 1) {
        if (fade_layer_current.flag_00 == 0 || fade_layer_current.pair_08.word_00 != fade_layer_request.pair_08.word_00 ||
            fade_layer_current.pair_08.word_04 != fade_layer_request.pair_08.word_04) {
            boot_store_three_words(fade_layer_request.pair_08.word_00, fade_layer_request.pair_08.word_00, fade_layer_request.pair_08.word_04);
        }
        mode = fade_layer_request.mode_01;
        field_fog_enabled = mode;
        if (mode != 0) {
            fade_layer_current.word_10 = fade_layer_request.word_10;
            fade_layer_current.float_18 = fade_layer_request.float_18;
            fade_layer_current.float_20 = fade_layer_request.float_20;
            fade_layer_current.mode_01 = fade_layer_request.mode_01;
            fade_layer_current.float_1C = fade_layer_request.float_1C;
            fade_layer_current.float_24 = fade_layer_request.float_24;
        }
        fade_layer_current.pair_08 = fade_layer_request.pair_08;
        if (fade_layer_request.enabled_02 != 0 && player_actor != 0 && player_actor->target_1B8 != 0) {
            id = player_actor->target_1B8->id_2A;
            if (id != 0xFFFF) {
                fade_layer_request.target_28 = id;
            }
        }
        fade_layer_current.enabled_02 = fade_layer_request.enabled_02;
        if (fade_layer_request.level_04 != 0 && fade_layer_request.target_28 != 0xFFFF) {
            if (fade_layer_current.flag_00 == 0 || fade_layer_current.kind_03 != fade_layer_request.kind_03 ||
                fade_layer_current.level_04 != fade_layer_request.level_04 ||
                fade_layer_current.target_28 != fade_layer_request.target_28) {
                if (fade_layer_current.kind_03 != fade_layer_request.kind_03 ||
                    fade_layer_current.level_04 != fade_layer_request.level_04) {
                    value = fade_layer_current.count_3C - 1;
                    for (node = field_data_registry; node != 0; node = node->next_30) {
                        block = node->block_04;
                        if (block != 0 && (remaining = block->count_00) > 0) {
                            record = block->records_04;
                            do {
                                remaining--;
                                record->value_34 = value;
                                record++;
                            } while (remaining > 0);
                        }
                    }
                }
                light_area_switch_record();
            }
        } else if (fade_layer_request.target_28 == 0xFFFF) {
            fade_layer_current.target_28 = 0xFFFF;
            fade_layer_request.field_30 = 0;
            fade_layer_current.field_2A = 0xFFFF;
            fade_layer_current.field_30 = 0;
        }
        fade_layer_current.kind_03 = fade_layer_request.kind_03;
        fade_layer_current.level_04 = fade_layer_request.level_04;
        step_channel(0);
        step_channel(1);
    }
    fade_layer_current.flag_00 = fade_layer_request.flag_00;
    if (fade_layer_request.flag_00 != 0 && fade_layer_current.level_04 != 0) {
        fade_layer_current.ready_06 = 1;
    } else {
        fade_layer_current.ready_06 = 0;
    }
}

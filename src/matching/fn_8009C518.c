typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;
#define NULL ((void *)0)
#define MIN(a, b) ((a) < (b) ? (a) : (b))

typedef struct Vec3f { f32 x, y, z; } Vec3f;
typedef struct Vec3i { s32 x, y, z; } Vec3i;

typedef struct AmbientState {
    s8 level[9];
    u8 pad_09[3];
    u32 handle[9];
    u8 pad_30[0x18];
} AmbientState;

typedef struct AmbientResource {
    u8 pad_00[0x10];
    u8 *data;
} AmbientResource;

typedef struct AmbientPayload {
    u8 pad_000[0x1C8];
    AmbientResource *resource;
    u8 pad_1CC[0x90];
    AmbientState *state;
} AmbientPayload;

typedef struct AmbientTask {
    u8 pad_00[0x19];
    u8 phase;
    u8 pad_1A[0xA];
    AmbientPayload *payload;
} AmbientTask;

typedef struct ActorAttributes {
    u8 pad_00[0x24];
    u16 flags;
} ActorAttributes;

typedef struct Actor {
    u8 pad_000[0x38];
    Vec3f position;
    u8 pad_044[0x174];
    ActorAttributes *attributes;
} Actor;

typedef struct World {
    u8 pad_00[6];
    s8 mode;
    u8 pad_07[0x24];
    s8 region;
} World;

extern World script_byte_variables;
extern Actor *player_actor;
extern AmbientTask *world_ambience_task;
extern s32 sky_fish_drawn_count;
extern s32 player_ship_placed;
extern s32 worldmap_zone_found;
extern s32 worldmap_encounter_zone;
extern s32 worldmap_encounter_area;
extern u32 discovery_box_inside_flags;
extern u16 world_ambience_frame_count;
extern u16 floor_encounter_zone;
extern s16 lbl_80346CDC;
extern void (*world_ambience_handler)(void);
extern const s8 field_ambience_sequences[8];
extern const f32 lbl_80348D30;
extern const f32 lbl_80348D34;
extern const f32 lbl_80348D38;
extern const f32 lbl_80348D3C;
extern const f32 lbl_80348D40;

static s32 fish_point_popup_timers[6];
static s32 lbl_803033C8[6];
static u32 lbl_803033E0[6];
static u32 lbl_803033F8[6];
static s32 sound_category_distances[9];

/* Matching-only emission-order aid: the unit's functions touch the tables in
 * address order; the selector drops this text. */
void *fn_8009C518_table(s32 which)
{
    switch (which) {
    case 0:
        return fish_point_popup_timers;
    case 1:
        return lbl_803033C8;
    case 2:
        return lbl_803033E0;
    case 3:
        return lbl_803033F8;
    default:
        return sound_category_distances;
    }
}

extern void ambient_levels_three_sources(void);
extern void ambient_levels_six_sources(void);
extern void ambience_handler_none(void);
extern void fish_point_popups_draw(void);
extern void debug_print_compiled_out(char *format, ...);
extern void *arena_allocate_tracked(s32 size);
extern void *memset(void *dst, s32 value, u32 size);
extern void camera_angle_panel_set_step_kind(s32 value);
extern void sound_request_stop_by_id(u32 handle);
extern void sound_handle_fade_volume(u32 object, s8 value, s16 mode);
extern u32 sound_effect_play(s32 priority, s8 index, s8 variant);
extern void world_position_to_cell(const Vec3f *input, Vec3i *output);
extern void debug_text_set_glyph_size(s32 value);
extern void debug_text_set_colour(s32 value);
extern void arena_free_list0_clone(void *resource);
extern void route_task_release(AmbientTask *task);

static inline s32 ambient_channel(void)
{
    if (player_actor != NULL && (player_actor->attributes->flags >> 8 & 0xFF)) {
        switch ((player_actor->attributes->flags & 0x7F00) >> 8) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (player_actor->position.y > lbl_80348D30 && player_actor->position.y < lbl_80348D34) {
                return 1;
            }
            break;
        case 4:
        case 5:
        case 6:
        case 7:
            if (player_actor->position.y > lbl_80348D38 && player_actor->position.y < lbl_80348D34) {
                return 2;
            }
            break;
        }
    }
    return 0;
}

static inline s32 ambient_abs(s32 value)
{
    if (value < 0) {
        return -value;
    }
    return value;
}

static inline void ambient_fade(AmbientState *state, s32 slot, s32 active, s8 sound)
{
    if (active) {
        if (state->level[slot] < 0) {
            state->level[slot] += 10;
        }
        if (state->handle[slot] == 0) {
            state->handle[slot] = sound_effect_play(8, 5, sound);
        } else {
            sound_handle_fade_volume(state->handle[slot], state->level[slot], 0);
        }
    } else if (state->handle[slot] != 0) {
        if (state->level[slot] > -50) {
            state->level[slot] -= 10;
        }
        sound_handle_fade_volume(state->handle[slot], state->level[slot], 0);
        if (state->level[slot] <= -50) {
            sound_request_stop_by_id(state->handle[slot]);
            state->handle[slot] = 0;
        }
    }
}

void field_ambience_task(AmbientTask *task)
{
    AmbientPayload *payload = task->payload;
    AmbientState *state = payload->state;
    s32 i;
    s32 channel;
    s32 region;
    s32 height;
    s32 value;
    Vec3i cell;

    if (sky_fish_drawn_count >= 300) {
        debug_print_compiled_out("Fish Max Num Error");
    } else {
        sky_fish_drawn_count = 0;
    }

    switch (task->phase) {
    case 0:
        state = payload->state = arena_allocate_tracked(0x48);
        world_ambience_task = task;
        world_ambience_frame_count = 0;
        for (i = 0; i < 9; i++) {
            state->level[i] = -50;
            state->handle[i] = 0;
        }
        for (i = 0; i < 9; i++) {
            sound_category_distances[i] = 1000;
        }
        memset(lbl_803033F8, 0, sizeof(lbl_803033F8));
        memset(fish_point_popup_timers, 0, sizeof(fish_point_popup_timers));
        switch (script_byte_variables.mode) {
        case 0:
        case 1:
        case 2:
        case 3:
        case 4:
        case 5:
        case 7:
        case 12:
            world_ambience_handler = ambient_levels_three_sources;
            break;
        case 6:
        case 8:
        case 9:
        case 10:
        case 11:
        case 13:
        case 14:
        case 15:
        case 16:
            world_ambience_handler = ambient_levels_six_sources;
            break;
        default:
            world_ambience_handler = ambience_handler_none;
            break;
        }
        lbl_80346CDC = 0;
        task->phase++;
        /* fall through */
    case 1:
        world_ambience_frame_count++;
        if (discovery_box_inside_flags & 1) {
            if (!(discovery_box_inside_flags & 2)) {
                camera_angle_panel_set_step_kind(9);
            }
            discovery_box_inside_flags |= 2;
            discovery_box_inside_flags &= ~1;
        } else {
            if (discovery_box_inside_flags & 2) {
                camera_angle_panel_set_step_kind(10);
            }
            discovery_box_inside_flags &= ~2;
        }

        channel = ambient_channel();
        ambient_fade(state, 0, channel == 1, 1);
        ambient_fade(state, 1, channel == 2, 2);

        fish_point_popups_draw();
        if (player_actor == NULL || player_ship_placed == 0) {
            break;
        }

        for (i = 2; i < 9; i++) {
            sound_category_distances[i - 2] = MIN(80, 80 - sound_category_distances[i - 2] / 2);
            if (sound_category_distances[i - 2] > -30) {
                if (state->handle[i] == 0) {
                    state->handle[i] = sound_effect_play(8, 5, field_ambience_sequences[i - 2]);
                }
                if (state->handle[i] != 0) {
                    sound_handle_fade_volume(state->handle[i], sound_category_distances[i - 2], 0);
                }
            } else if (state->handle[i] != 0) {
                sound_request_stop_by_id(state->handle[i]);
                state->handle[i] = 0;
            }
            sound_category_distances[i - 2] = 1000;
        }

        if (floor_encounter_zone < 1 || floor_encounter_zone > 8) {
            worldmap_zone_found = 0;
            worldmap_encounter_area = 0;
            worldmap_encounter_zone = 0;
        } else {
            worldmap_zone_found = 1;
            region = script_byte_variables.region;
            if (region < 0 || region > 2) {
                debug_print_compiled_out("No. Flag 43(scenario progress) Error");
                region = 0;
            }
            if (player_actor->position.y < lbl_80348D3C) {
                height = 0;
            } else if (player_actor->position.y <= lbl_80348D40) {
                height = 1;
            } else {
                height = 2;
            }
            {
                u8 *data = payload->resource->data + 4;
                s32 swizzle[4] = { 3, 2, 1, 0 };
                s32 index;
                s32 offset;

                world_position_to_cell(&player_actor->position, &cell);
                index = region * 0x3F0 + height * 0x150 + cell.z * 0x38 + cell.x * 8 + floor_encounter_zone - 1;
                offset = index & ~3;
                offset += swizzle[index & 3];
                value = data[offset];
            }
            worldmap_encounter_zone = value % 10;
            worldmap_encounter_area = ambient_abs(value / 10);
        }
        world_ambience_handler();
        debug_text_set_glyph_size(14);
        debug_text_set_colour(-1);
        break;
    case 255:
        if (payload->state != NULL) {
            for (i = 0; i < 9; i++) {
                if (state->handle[i] != 0) {
                    sound_request_stop_by_id(state->handle[i]);
                    state->handle[i] = 0;
                }
            }
            arena_free_list0_clone(payload->state);
        }
        route_task_release(task);
        world_ambience_task = NULL;
        break;
    }
}

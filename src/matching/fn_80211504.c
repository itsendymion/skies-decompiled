typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

/* One interpolation key; `duration` is the time to reach the next key. */
typedef struct TrackKey {
    f32 x0, y0, z0;
    f32 z1, x2, y2;
    u32 duration;
    f32 x1, y1;
} TrackKey;

/*
 * Parameter tracks 0..6 in field_script_state (layout shared with accepted script_cmd_camera_track_select).
 * flickerMode/flickerSteadiness: when the mode is 1, the last three outputs are
 * reduced by a random fraction scaled by (100 - steadiness)%.
 * fixedStartMode/fixedStart: when the mode is 1, the first three outputs of a
 * selectable track come from fixedStart instead of the keys.
 */
typedef struct TrackGlobals {
    u8 pad_000[0xC68];
    s32 enabled[7];
    u16 count[8];
    s32 elapsed[7];
    s32 total[7];
    TrackKey keys[7][8];
    s32 flickerMode[7];
    u8 flickerSteadiness[7]; /* clamped to 100 */
    s32 fixedStartMode[7];
    f32 fixedStart[7][3];
} TrackGlobals;

extern TrackGlobals field_script_state;
extern s32 game_rand(void);
extern void scene_light_set_point(s32 identifier, f32 first, f32 second, f32 third,
                        f32 fourth, f32 fifth, f32 sixth, f32 seventh,
                        f32 eighth);
extern void scene_light_set_colour(s32 identifier, f32 first, f32 second, f32 third);
extern void scene_light_set_directional(s32 identifier, f32 first, f32 second, f32 third,
                        f32 fourth, f32 fifth, f32 sixth);
extern void scene_light_set_numbered(s32 track, s32 identifier, f32 x0, f32 y0, f32 z0,
                        f32 x1, f32 y1, f32 z1, f32 x2, f32 y2);

/* Advances each active parameter track by one tick and applies its interpolated values. */
void script_light_tracks_step(void)
{
    s32 track;
    s32 next;
    s32 remaining;
    s32 cur;
    f32 t;
    f32 x0;
    f32 y0;
    f32 z0;
    f32 x1;
    f32 y1;
    f32 z1;
    f32 x2;
    f32 y2;

    if (field_script_state.enabled[0] != 0 && field_script_state.count[0] != 0) {
        remaining = field_script_state.elapsed[0];
        for (cur = 0; cur <= field_script_state.count[0]; cur++) {
            if (remaining < field_script_state.keys[0][cur].duration) {
                break;
            }
            remaining -= field_script_state.keys[0][cur].duration;
        }
        if (cur == field_script_state.count[0]) {
            cur = 1;
        }
        next = (cur == field_script_state.count[0] - 1) ? 1 : (cur + 1) % field_script_state.count[0];
        t = (f32)remaining / (f32)field_script_state.keys[0][cur].duration;
        x0 = t * (field_script_state.keys[0][next].x0 - field_script_state.keys[0][cur].x0) + field_script_state.keys[0][cur].x0;
        y0 = t * (field_script_state.keys[0][next].y0 - field_script_state.keys[0][cur].y0) + field_script_state.keys[0][cur].y0;
        z0 = t * (field_script_state.keys[0][next].z0 - field_script_state.keys[0][cur].z0) + field_script_state.keys[0][cur].z0;
        x1 = t * (field_script_state.keys[0][next].x1 - field_script_state.keys[0][cur].x1) + field_script_state.keys[0][cur].x1;
        y1 = t * (field_script_state.keys[0][next].y1 - field_script_state.keys[0][cur].y1) + field_script_state.keys[0][cur].y1;
        z1 = t * (field_script_state.keys[0][next].z1 - field_script_state.keys[0][cur].z1) + field_script_state.keys[0][cur].z1;
        x2 = t * (field_script_state.keys[0][next].x2 - field_script_state.keys[0][cur].x2) + field_script_state.keys[0][cur].x2;
        y2 = t * (field_script_state.keys[0][next].y2 - field_script_state.keys[0][cur].y2) + field_script_state.keys[0][cur].y2;
        scene_light_set_point(1, x0, y0, z0, x1, y1, z1, x2, y2);
        field_script_state.elapsed[0]++;
        if (field_script_state.elapsed[0] == field_script_state.total[0]) {
            field_script_state.elapsed[0] = field_script_state.keys[0][0].duration + 1;
        }
    }

    if (field_script_state.enabled[1] != 0 && field_script_state.count[1] != 0) {
        remaining = field_script_state.elapsed[1];
        for (cur = 0; cur <= field_script_state.count[1]; cur++) {
            if (remaining < field_script_state.keys[1][cur].duration) {
                break;
            }
            remaining -= field_script_state.keys[1][cur].duration;
        }
        if (cur == field_script_state.count[1]) {
            cur = 1;
        }
        next = (cur == field_script_state.count[1] - 1) ? 1 : (cur + 1) % field_script_state.count[1];
        t = (f32)remaining / (f32)field_script_state.keys[1][cur].duration;
        z1 = t * (field_script_state.keys[1][next].z1 - field_script_state.keys[1][cur].z1) + field_script_state.keys[1][cur].z1;
        x2 = t * (field_script_state.keys[1][next].x2 - field_script_state.keys[1][cur].x2) + field_script_state.keys[1][cur].x2;
        y2 = t * (field_script_state.keys[1][next].y2 - field_script_state.keys[1][cur].y2) + field_script_state.keys[1][cur].y2;
        if (field_script_state.flickerMode[1] == 1) {
            s32 steadiness = field_script_state.flickerSteadiness[1];
            f32 flicker;
            if (steadiness > 100) {
                steadiness = 100;
            }
            flicker = 0.01f * ((f32)(100 - steadiness) * ((1.0f / 32768.0f) * (f32)game_rand()));
            z1 -= z1 * flicker;
            x2 -= x2 * flicker;
            y2 -= y2 * flicker;
        }
        scene_light_set_colour(1, z1, x2, y2);
        field_script_state.elapsed[1]++;
        if (field_script_state.elapsed[1] == field_script_state.total[1]) {
            field_script_state.elapsed[1] = field_script_state.keys[1][0].duration + 1;
        }
    }

    if (field_script_state.enabled[2] != 0 && field_script_state.count[2] != 0) {
        remaining = field_script_state.elapsed[2];
        for (cur = 0; cur <= field_script_state.count[2]; cur++) {
            if (remaining < field_script_state.keys[2][cur].duration) {
                break;
            }
            remaining -= field_script_state.keys[2][cur].duration;
        }
        if (cur == field_script_state.count[2]) {
            cur = 1;
        }
        next = (cur == field_script_state.count[2] - 1) ? 1 : (cur + 1) % field_script_state.count[2];
        t = (f32)remaining / (f32)field_script_state.keys[2][cur].duration;
        x0 = t * (field_script_state.keys[2][next].x0 - field_script_state.keys[2][cur].x0) + field_script_state.keys[2][cur].x0;
        y0 = t * (field_script_state.keys[2][next].y0 - field_script_state.keys[2][cur].y0) + field_script_state.keys[2][cur].y0;
        z0 = t * (field_script_state.keys[2][next].z0 - field_script_state.keys[2][cur].z0) + field_script_state.keys[2][cur].z0;
        z1 = t * (field_script_state.keys[2][next].z1 - field_script_state.keys[2][cur].z1) + field_script_state.keys[2][cur].z1;
        x2 = t * (field_script_state.keys[2][next].x2 - field_script_state.keys[2][cur].x2) + field_script_state.keys[2][cur].x2;
        y2 = t * (field_script_state.keys[2][next].y2 - field_script_state.keys[2][cur].y2) + field_script_state.keys[2][cur].y2;
        if (field_script_state.flickerMode[2] == 1) {
            s32 steadiness = field_script_state.flickerSteadiness[2];
            f32 flicker;
            if (steadiness > 100) {
                steadiness = 100;
            }
            flicker = 0.01f * ((f32)(100 - steadiness) * ((1.0f / 32768.0f) * (f32)game_rand()));
            z1 -= z1 * flicker;
            x2 -= x2 * flicker;
            y2 -= y2 * flicker;
        }
        scene_light_set_directional(1, x0, y0, z0, z1, x2, y2);
        field_script_state.elapsed[2]++;
        if (field_script_state.elapsed[2] == field_script_state.total[2]) {
            field_script_state.elapsed[2] = field_script_state.keys[2][0].duration + 1;
        }
    }

    {
        for (track = 1; track <= 3; track++) {
            if (field_script_state.enabled[track + 3] == 0 || field_script_state.count[track + 3] == 0) {
                continue;
            }
            remaining = field_script_state.elapsed[track + 3];
            for (cur = 0; cur < field_script_state.count[track + 3]; cur++) {
                if (remaining <= field_script_state.keys[track + 3][cur].duration) {
                    break;
                }
                remaining -= field_script_state.keys[track + 3][cur].duration;
            }
            if (cur == field_script_state.count[track + 3]) {
                cur = 1;
            }
            next = (cur == field_script_state.count[track + 3] - 1) ? 1 : (cur + 1) % field_script_state.count[track + 3];
            t = (f32)remaining / (f32)field_script_state.keys[track + 3][cur].duration;
            if (field_script_state.fixedStartMode[track + 3] == 1) {
                x0 = field_script_state.fixedStart[track + 3][0];
                y0 = field_script_state.fixedStart[track + 3][1];
                z0 = field_script_state.fixedStart[track + 3][2];
            } else {
                x0 = t * (field_script_state.keys[track + 3][next].x0 - field_script_state.keys[track + 3][cur].x0) + field_script_state.keys[track + 3][cur].x0;
                y0 = t * (field_script_state.keys[track + 3][next].y0 - field_script_state.keys[track + 3][cur].y0) + field_script_state.keys[track + 3][cur].y0;
                z0 = t * (field_script_state.keys[track + 3][next].z0 - field_script_state.keys[track + 3][cur].z0) + field_script_state.keys[track + 3][cur].z0;
            }
            x1 = t * (field_script_state.keys[track + 3][next].x1 - field_script_state.keys[track + 3][cur].x1) + field_script_state.keys[track + 3][cur].x1;
            y1 = t * (field_script_state.keys[track + 3][next].y1 - field_script_state.keys[track + 3][cur].y1) + field_script_state.keys[track + 3][cur].y1;
            z1 = t * (field_script_state.keys[track + 3][next].z1 - field_script_state.keys[track + 3][cur].z1) + field_script_state.keys[track + 3][cur].z1;
            x2 = t * (field_script_state.keys[track + 3][next].x2 - field_script_state.keys[track + 3][cur].x2) + field_script_state.keys[track + 3][cur].x2;
            y2 = t * (field_script_state.keys[track + 3][next].y2 - field_script_state.keys[track + 3][cur].y2) + field_script_state.keys[track + 3][cur].y2;
            if (field_script_state.flickerMode[track + 3] == 1) {
                s32 steadiness = field_script_state.flickerSteadiness[track + 3];
                f32 flicker;
                if (steadiness > 100) {
                    steadiness = 100;
                }
                flicker = 0.01f * ((f32)(100 - steadiness) * ((1.0f / 32768.0f) * (f32)game_rand()));
                z1 -= z1 * flicker;
                x2 -= x2 * flicker;
                y2 -= y2 * flicker;
            }
            scene_light_set_numbered(track, 1, x0, y0, z0, x1, y1, z1, x2, y2);
            field_script_state.elapsed[track + 3]++;
            if (field_script_state.elapsed[track + 3] >= field_script_state.total[track + 3]) {
                field_script_state.elapsed[track + 3] = field_script_state.keys[track + 3][0].duration + 1;
            }
        }
    }
}

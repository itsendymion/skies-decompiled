typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef struct Vec { float x, y, z; } Vec;
typedef struct Basis { Vec position; int angles[3]; u8 unknown[12]; } Basis;
typedef struct Object { u8 unknown[0x44]; int angles[3]; } Object;
typedef struct State {
    u8 unknown_00[5]; s8 current; u8 unknown_06[6];
    s16 timer, flags; u8 enabled; s8 phase; u8 unknown_12[5]; s8 selection;
    u8 unknown_18[0x54]; u8 records[1];
} State;
extern int party_ship_id;
extern const float lbl_8034A19C;
extern void *ship_crew_entry_find(int);
extern void ship_lane_table_sample(Basis *, int, float);
extern void scene_light_direction_angles(Vec *, int *);
static inline void sample_angles(int *angles, float first_frame, float second_frame) {
    Basis first, second;
    Vec delta;
    ship_crew_entry_find(party_ship_id);
    ship_lane_table_sample(&first, 0, first_frame);
    ship_lane_table_sample(&second, 1, second_frame);
    delta.x = first.position.x - second.position.x;
    delta.y = first.position.y - second.position.y;
    delta.z = first.position.z - second.position.z;
    scene_light_direction_angles(&delta, angles);
}
void ship_selector_blend_angles_to_sample(Object *object, State *state) {
    int angles[3];
    int delta[3];
    int current;
    u8 *records;
    int primary;
    int begin;
    s8 *phase;
    int end;
    int duration;
    s16 i;
    current = state->current;
    records = state->records;
    phase = (s8 *)records + 0x48 + state->phase * 20;
    primary = (s8)records[state->selection * 14];
    begin = phase[1];
    end = phase[2];
    duration = phase[4];
    if (current == primary && (state->flags & 1)) {
        sample_angles(angles, lbl_8034A19C, lbl_8034A19C);
        for (i=0;i<3;i++) {
            delta[i] = angles[i] - object->angles[i];
            if (delta[i] >= 0x8000) delta[i] -= 0x10000;
            if (delta[i] <= -0x8000) delta[i] += 0x10000;
            object->angles[i] += delta[i];
        }
    } else if (current == primary && (state->flags & 4)) {
        state->timer--;
        if (state->timer <= 0) { state->timer=0; state->flags=0; }
        sample_angles(angles, (float)state->timer, (float)state->timer);
        for (i=0;i<3;i++) {
            delta[i] = angles[i] - object->angles[i];
            if (delta[i] >= 0x8000) delta[i] -= 0x10000;
            if (delta[i] <= -0x8000) delta[i] += 0x10000;
            delta[i] /= (u8)duration;
            delta[i] *= state->timer;
            object->angles[i] += delta[i];
        }
    } else if (state->enabled & 0x7F) {
        if (current == begin) {
            s16 length;
            length = (u8)duration;
            if (state->timer < (u8)duration) state->timer++;
            sample_angles(angles, (float)(length - state->timer), (float)(length - state->timer));
            for (i=0;i<3;i++) {
                delta[i] = angles[i] - object->angles[i];
                if (delta[i] >= 0x8000) delta[i] -= 0x10000;
                if (delta[i] <= -0x8000) delta[i] += 0x10000;
                delta[i] /= length;
                delta[i] *= state->timer;
                object->angles[i] += delta[i];
            }
        } else if (current == end) {
            if (state->timer > 0) state->timer--;
            sample_angles(angles, lbl_8034A19C, lbl_8034A19C);
            for (i=0;i<3;i++) {
                delta[i] = angles[i] - object->angles[i];
                if (delta[i] >= 0x8000) delta[i] -= 0x10000;
                if (delta[i] <= -0x8000) delta[i] += 0x10000;
                object->angles[i] += delta[i];
            }
        }
    }
}

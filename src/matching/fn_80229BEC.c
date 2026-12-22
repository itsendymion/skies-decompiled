typedef unsigned char u8;
typedef unsigned short u16;
typedef signed short s16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct VectorTween {
    u32 active;
    f32 start[4];
    f32 end[4];
    f32 step[4];
    f32 current[4];
    u32 duration;
    u32 elapsed;
    s32 delay;
} VectorTween;

typedef struct ScalarTween {
    u32 active;
    f32 start;
    u8 pad_08[0xC];
    f32 end;
    u8 pad_18[0xC];
    f32 step;
    f32 field_28;
    f32 field_2C;
    f32 field_30;
    f32 current;
    u8 pad_38[0xC];
    u32 duration;
    u32 elapsed;
    s32 delay;
} ScalarTween;

typedef struct TweenPair {
    VectorTween vector;
    ScalarTween scalar;
} TweenPair;

typedef struct CycleState {
    u8 pad_00[0xF4];
    u16 mode;
    u8 pad_F6[2];
    u8 current;
    u8 next;
    s16 timer;
    u8 pad_FC[4];
    f32 progress;
    u8 pad_104[0x1B4];
    TweenPair tweens;
} CycleState;

extern const f32 title_day_night_keys[4][5];
extern const f32 lbl_8034C648;
extern const f32 lbl_8034C688;
extern const f32 lbl_8034C68C;
extern void stepped_values_start_four(VectorTween *, u32, s32,
                       f32, f32, f32, f32, f32, f32, f32, f32);
extern void stepped_values_start_one(ScalarTween *, u32, s32, f32, f32);

void title_day_night_cycle(CycleState *state)
{
    u32 limits[5] = {0, 780, 240, 780, 270};

    switch (state->mode) {
    case 0:
        if (state->timer < limits[state->next]) {
            state->timer++;
        } else {
            u32 index;
            TweenPair *pair;

            state->progress = lbl_8034C648;
            state->current = state->next;
            if (state->next < 4) {
                state->next++;
            } else {
                state->next = 1;
            }
            state->timer = 0;
            state->mode = 1;
            pair = &state->tweens;
            index = (u8)(state->next - 1);
            stepped_values_start_four(&pair->vector, 200, 10,
                       pair->vector.current[0], pair->vector.current[1],
                       pair->vector.current[2], pair->vector.current[3],
                       title_day_night_keys[index][0], title_day_night_keys[index][1],
                       title_day_night_keys[index][2], title_day_night_keys[index][3]);
            stepped_values_start_one(&pair->scalar, 260, 30,
                       pair->scalar.current, title_day_night_keys[index][4]);
        }
        break;
    case 1:
        if (state->progress > lbl_8034C688) {
            state->progress -= lbl_8034C68C;
        } else {
            state->mode = 0;
        }
        break;
    default:
        state->mode = 0;
        break;
    }
}

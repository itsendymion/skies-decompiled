typedef unsigned char u8;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct FldFogchTaskInput FldFogchTaskInput;
typedef struct FldFogchTaskState FldFogchTaskState;
typedef struct FldFogchTaskObject FldFogchTaskObject;
typedef struct FldFogchTaskGlobal FldFogchTaskGlobal;

struct FldFogchTaskInput {
    u8 pad_00[0x10];
    f32 *records_10;
};

struct FldFogchTaskState {
    u8 pad_000[0x1C8];
    FldFogchTaskInput *input_1C8;
};

struct FldFogchTaskObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    FldFogchTaskState *state_24;
};

struct FldFogchTaskGlobal {
    u8 pad_00[0x38];
    f32 x_38;
    f32 threshold_3C;
    f32 y_40;
};

extern FldFogchTaskGlobal *player_actor;
extern s32 player_ship_placed;
extern f32 lbl_803494C0;
extern f32 lbl_803494C4;
extern s32 stage_is_open_sky(void);
extern f32 world_wrapped_distance_falloff(s32, s32, f32, f32);
extern s32 fn_8025A1A4(f32);
extern void route_object_fade_set_colour(u32);
extern void route_object_fade_set_floats(f32, f32);
extern void route_task_release(FldFogchTaskObject *);

void fld_fogch_task(FldFogchTaskObject *object) {
    FldFogchTaskGlobal *global;
    FldFogchTaskState *state;
    f32 *record;
    f32 sumWeight;
    f32 sumFirst;
    f32 sumSecond;
    f32 sumRed;
    f32 sumGreen;
    f32 sumBlue;
    f32 x;
    f32 y;
    s32 red;
    s32 green;
    s32 blue;
    s32 i;
    u32 color;

    state = object->state_24;
    record = state->input_1C8->records_10 + 1;
    if (stage_is_open_sky() != 0) {
        object->state_19 = 0xFF;
    }
    if ((global = player_actor) == 0) {
        return;
    }
    if (object->state_19 != 0xFF && player_ship_placed == 0) {
        return;
    }
    switch (object->state_19) {
    case 1:
        break;
    case 0:
    {
        sumBlue = sumGreen = sumRed = sumSecond = sumFirst = sumWeight = lbl_803494C0;
        x = global->x_38;
        y = global->y_40;
        if (global->threshold_3C > lbl_803494C4) {
            for (i = 0; i < 7; i++) {
                f32 weight = world_wrapped_distance_falloff((s32)record[0], (s32)record[1], x, y);
                sumFirst = weight * record[2] + sumFirst;
                sumWeight += weight;
                sumSecond = weight * record[3] + sumSecond;
                sumRed = weight * record[4] + sumRed;
                sumGreen = weight * record[5] + sumGreen;
                sumBlue = weight * record[6] + sumBlue;
                record += 7;
            }
            sumFirst /= sumWeight;
            sumSecond /= sumWeight;
            red = fn_8025A1A4(sumRed / sumWeight);
            green = fn_8025A1A4(sumGreen / sumWeight);
            blue = fn_8025A1A4(sumBlue / sumWeight);
        } else {
            sumFirst = record[51];
            sumSecond = record[52];
            red = fn_8025A1A4(record[53]);
            green = fn_8025A1A4(record[54]);
            blue = fn_8025A1A4(record[55]);
        }
        color = ((u32)red << 16) | 0xFF000000 | ((u32)green << 8) | (u32)blue;
        route_object_fade_set_colour(color);
        route_object_fade_set_floats(sumFirst, sumSecond);
        break;
    }
    case 0xFF:
        route_task_release(object);
        break;
    default:
        break;
    }
}

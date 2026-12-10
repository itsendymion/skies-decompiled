typedef signed char s8;
typedef unsigned char u8;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;
typedef double f64;

typedef struct Fn80157948Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Fn80157948Vec3;

typedef struct Fn80157948Entry {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
} Fn80157948Entry;

typedef struct Fn80157948Sample {
    f32 x;
    f32 y;
    f32 z;
    s32 angle_x;
    s32 angle_y;
    s32 angle_z;
    Fn80157948Vec3 extra_18;
} Fn80157948Sample;

typedef struct Fn80157948Lane {
    Fn80157948Entry entries_0000[1411];
    u8 pad_8448[0x10];
    s32 count_8458;
    s32 before_845C;
    s32 after_8460;
    s32 total_8464;
} Fn80157948Lane;

typedef struct Fn80157948Track {
    Fn80157948Lane lanes_00000[4];
    s32 pad_211A0;
} Fn80157948Track;

typedef struct Fn80157948Table {
    Fn80157948Track tracks_00000[2];
    s32 ready_42348;
} Fn80157948Table;

typedef struct Fn80157948Params {
    s32 count_00;
    s32 values_04[15];
} Fn80157948Params;

typedef struct Fn80157948Source {
    u8 pad_00[0x10];
    Fn80157948Params *params_10;
} Fn80157948Source;

typedef struct Fn80157948Route {
    u8 pad_000[0x1C8];
    Fn80157948Source *source_1C8;
} Fn80157948Route;

extern void actor_switch_motion(s32 target, Fn80157948Route *route, f32 phase);
extern const f32 lbl_8034A8F8;
extern s32 ship_route_animation_sample(Fn80157948Sample *out, Fn80157948Route *route, f64 frame);
extern void direction_to_masked_rotation(s32 rotation[3], Fn80157948Vec3 *vector);

void ship_lane_samples_for_route(Fn80157948Table *table, s32 track, s32 lane_index, Fn80157948Route *route, s32 unused, s32 count)
{
    s32 rotation[3];
    Fn80157948Entry *out;
    Fn80157948Sample sample;
    Fn80157948Lane *lane;
    Fn80157948Entry *previous;
    Fn80157948Entry *current;
    Fn80157948Entry *last;
    Fn80157948Params *params;
    u32 flags;
    s8 kind;
    s32 i;
    s32 k;
    s32 param_count;
    s8 narrow_count;
    Fn80157948Entry *base;
    Fn80157948Vec3 direction;
    f32 x;
    f32 y;
    f32 z;
    s32 start_ax;
    s32 start_ay;
    s32 start_az;
    s32 end_ax;
    s32 end_ay;
    s32 end_az;

    actor_switch_motion(lane_index, route, 1.0f);
    lane = &table->tracks_00000[track].lanes_00000[lane_index];
    previous = &lane->entries_0000[120];
    flags = ship_route_animation_sample(&sample, route, lbl_8034A8F8);
    current = &lane->entries_0000[121];
    previous->x = sample.x;
    previous->y = sample.y;
    previous->z = sample.z;

    params = route->source_1C8->params_10;
    param_count = params->count_00;
    narrow_count = param_count;
    if (narrow_count < 8) {
        kind = 0;
    } else {
        kind = (s8)(param_count > 7 ? params->values_04[7] : 0);
    }

    for (i = 1; i < count; i++, current++, previous++) {
        ship_route_animation_sample(&sample, route, (f32)i);
        current->x = sample.x;
        current->y = sample.y;
        current->z = sample.z;
        switch (kind) {
        case 0:
            if (flags & 1) {
                direction.x = -(current->x - previous->x);
                direction.y = -(current->y - previous->y);
                direction.z = -(current->z - previous->z);
                direction_to_masked_rotation(rotation, &direction);
                previous->angle_x = rotation[0];
                previous->angle_y = rotation[1];
                previous->angle_z = rotation[2];
                break;
            }
            /* fall through */
        case 1:
            current->angle_x = sample.angle_x;
            current->angle_y = sample.angle_y;
            current->angle_z = sample.angle_z;
            break;
        }
    }

    out = &lane->entries_0000[119];
    previous = &lane->entries_0000[count + 118];
    last = &lane->entries_0000[count + 119];
    last->angle_x = previous->angle_x;
    last->angle_y = previous->angle_y;
    last->angle_z = previous->angle_z;
    lane->count_8458 = count;
    base = &lane->entries_0000[120];
    x = base->x;
    y = base->y;
    z = base->z;
    start_ax = base->angle_x;
    start_ay = base->angle_y;
    start_az = base->angle_z;
    direction.x = x - base[1].x;
    direction.y = y - base[1].y;
    direction.z = z - base[1].z;
    for (k = 1; k != 121; k++) {
        out->x = direction.x * (f32)k + x;
        out->y = direction.y * (f32)k + y;
        out->z = direction.z * (f32)k + z;
        out->angle_x = start_ax;
        out->angle_y = start_ay;
        out->angle_z = start_az;
        out--;
    }
    base = &lane->entries_0000[count];
    lane->before_845C = 120;
    out = &lane->entries_0000[count + 120];
    x = base[119].x;
    y = base[119].y;
    z = base[119].z;
    end_ax = base[119].angle_x;
    end_ay = base[119].angle_y;
    end_az = base[119].angle_z;
    direction.x = x - base[118].x;
    direction.y = y - base[118].y;
    direction.z = z - base[118].z;
    for (k = 0; k != 120; k++) {
        out->x = direction.x * (f32)k + x;
        out->y = direction.y * (f32)k + y;
        out->z = direction.z * (f32)k + z;
        out->angle_x = end_ax;
        out->angle_y = end_ay;
        out->angle_z = end_az;
        out++;
    }
    lane->after_8460 = 120;
    lane->total_8464 = lane->count_8458 + lane->before_845C + lane->after_8460;
    table->ready_42348 = 1;
}

typedef unsigned int u32;
typedef signed int s32;
typedef signed short s16;
typedef float f32;

typedef struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
} Vec3;

typedef struct SourceValues {
    Vec3 first;
    Vec3 second;
    s16 first_short;
    s16 second_short;
} SourceValues;

typedef void (*DispatchCallback)(void *item, u32 value, void *arg, f32 scale);

typedef struct DispatchState {
    void *descriptor;
    u32 item_stride;
    u32 value_stride;
    void **items;
    u32 *values;
    f32 scale;
    u32 count;
    u32 index;
    u32 flags;
    DispatchCallback callback0;
    DispatchCallback callback1;
    DispatchCallback callback2;
    DispatchCallback callback3;
} DispatchState;

extern DispatchState * motion_dispatch;
extern void motion_select_dispatch_record(u32 index);
extern void motion_start_record(void *value, f32 scale);
extern s32 motion_read_f32_vector(void *out);
extern s32 motion_read_s16_interpolated(void *out);

static inline void copy_vec3(Vec3 *dst, const Vec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}

void motion_sample_vector_halfword_record(SourceValues *source, void *value, void **outputs, f32 scale) {
    u32 flags;
    Vec3 *first = (Vec3 *)outputs[0];
    Vec3 *second = (Vec3 *)outputs[1];
    s16 *first_short = (s16 *)outputs[2];
    s16 *second_short = (s16 *)outputs[3];

    motion_select_dispatch_record(0);
    motion_start_record(value, scale);

    flags = motion_dispatch->flags;
    if (flags & 1) {
        if (motion_read_f32_vector(first) == 0) {
            copy_vec3(first, &source->first);
        }
    } else {
        copy_vec3(first, &source->first);
    }

    if ((flags & 2) || (flags & 0x20) || (flags & 0x2000)) {
        motion_dispatch->index++;
    }
    if (flags & 4) {
        motion_dispatch->index++;
    }

    if (flags & 0x40) {
        if (motion_read_f32_vector(second) == 0) {
            copy_vec3(second, &source->second);
        }
    } else if (flags & 8) {
        if (motion_read_f32_vector(second) == 0) {
            copy_vec3(second, &source->second);
        }
    } else {
        copy_vec3(second, &source->second);
    }

    if (flags & 0x8000) {
        motion_dispatch->index++;
    }

    if (flags & 0x80) {
        if (motion_read_s16_interpolated(first_short) == 0) {
            *first_short = source->first_short;
        }
    }

    if (flags & 0x100) {
        if (motion_read_s16_interpolated(second_short) == 0) {
            *second_short = source->second_short;
        }
    } else {
        *second_short = source->second_short;
    }
}

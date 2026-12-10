typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct RouteOwner {
    char pad_000[0x100];
    u32 *field_100;
    char pad_104[0x84];
    u32 flags;
    char pad_18C[0xC0];
    f32 field_24C;
    f32 field_250;
    char pad_254[8];
    u32 *field_25C;
    char pad_260[8];
    u32 *field_268;
} RouteOwner;

extern const f32 lbl_80349A04;
extern const f32 lbl_80349A08;
extern const f32 lbl_80349A0C;

extern void route_path_set_steps(void *arg0, f32 arg1);
extern s32 route_points_morph_step(void *arg0);
extern void route_path_place_objects(void *arg0, void *arg1);

/* Per-frame route path update (route_path_task): unless flag 1, flag 4 advances
   the phase +0x24C by +0x250 within [-1, 1], flag 8 runs one interpolation
   step, flag 2 applies the keyframes. */
void route_path_update(RouteOwner *arg0) {
    u32 *path;
    u32 flags = arg0->flags;

    if ((flags & 1) == 0) {
        path = arg0->field_25C;

        if (flags & 4) {
            f32 step;

            route_path_set_steps(path, arg0->field_24C);
            arg0->field_24C = arg0->field_24C + arg0->field_250;
            step = arg0->field_250;

            /* Wrap: 0 > step, -1 >= phase -> 1 + step; else 1 <= phase -> -1 + step. */
            if (lbl_80349A04 > step) {
                if (lbl_80349A08 >= arg0->field_24C) {
                    arg0->field_24C = lbl_80349A0C + step;
                }
            } else if (lbl_80349A0C <= arg0->field_24C) {
                arg0->field_24C = lbl_80349A08 + step;
            }
        }

        if (flags & 8) {
            /* Interpolation finished: clear flag 8. */
            if (route_points_morph_step(arg0) == 0) {
                u32 next = arg0->flags;

                next ^= 8;
                arg0->flags = next;
            }
        }

        if (flags & 2) {
            u32 local[2];
            u32 *old = arg0->field_100;

            /* Temporarily substitute +0x100 while route_path_place_objects runs. */
            arg0->field_100 = local;
            local[1] = old[1];
            local[0] = *arg0->field_268;
            route_path_place_objects(arg0, path);
            arg0->field_100 = old;
        }
    }
}

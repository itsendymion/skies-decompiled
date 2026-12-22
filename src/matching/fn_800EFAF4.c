typedef signed char s8;
typedef unsigned char u8;
typedef signed short s16;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;
typedef float f32;

#pragma fp_contract on

typedef struct RouteMarkerDrawCoordinatorPoint {
    f32 x;
    f32 y;
} RouteMarkerDrawCoordinatorPoint;

typedef struct RouteMarkerDrawCoordinatorObject {
    u8 pad_00[8];
    u32 count_08;
    f32 width_0C;
    f32 height_10;
    f32 x_14;
    f32 y_18;
} RouteMarkerDrawCoordinatorObject;

typedef struct RouteMarkerDrawCoordinatorState {
    s32 route_00;
    u8 pad_04[0x10];
    s32 count_14;
    u8 pad_18[8];
    s32 mode_20;
    s32 x_24;
    s32 y_28;
    u8 pad_2C[0xE];
    s16 shifted_3A;
    s32 x_3C;
    s32 y_40;
    u8 pad_44[0x2D0];
    s8 active_314[29];
    u8 pad_331[3];
    RouteMarkerDrawCoordinatorPoint marks_334[29];
    u8 pad_41C[0x8C4];
    f32 scale_CE0;
    u8 pad_CE4[4];
    f32 offset_CE8;
    u8 pad_CEC[0x10C];
    void *table_DF8;
} RouteMarkerDrawCoordinatorState;

typedef struct RouteMarkerDrawCoordinatorClock {
    u8 pad_00[0x48];
    u32 angle_48;
} RouteMarkerDrawCoordinatorClock;

typedef struct RouteMarkerDrawCoordinatorHolder {
    u8 pad_00[0x20];
    s32 resource_20;
} RouteMarkerDrawCoordinatorHolder;

typedef struct RouteMarkerDrawCoordinatorOwner {
    u8 pad_00[4];
    RouteMarkerDrawCoordinatorHolder *holder_04;
} RouteMarkerDrawCoordinatorOwner;

extern RouteMarkerDrawCoordinatorState *worldmap_screen_state;
extern RouteMarkerDrawCoordinatorOwner *worldmap_screen_model;
extern f32 worldmap_sprite_rotation;
extern RouteMarkerDrawCoordinatorClock *player_actor;
extern RouteMarkerDrawCoordinatorPoint worldmap_screen_marker_positions[][29];
extern u8 camera_panel0_group0[];
extern u8 camera_panel0_group1[];
extern u8 camera_panel0_group2[];
extern u8 camera_panel0_group3[];
extern u8 camera_panel0_group4[];

extern void *sprite_file_find_group(void *table, u32 index);
extern f32 text_object_draw(u16 flags, void *object, u32 style, u32 mode, f32 x, f32 y,
                       f32 left, f32 width, f32 height);
/* Same ABI as the text_object_draw / sprite_group_draw_temporary definitions; this unit declares
   the float arguments in its own order (as worldmap_screen_draw does for text_object_draw). */
extern void sprite_group_draw_temporary(f32 value_1, f32 value_2, f32 value_3, s32 arg0, s16 field_04,
                        s16 field_06, f32 value_4, s32 arg3, s32 arg4, s32 arg5);

void route_marker_draw_coordinator(void)
{
    s16 marker_ids[40] = {
        68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87,
        88, 89, 90, 91, 92, 93, 94, 95, 96, 97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107,
    };
    s16 extra_ids[10] = { 42, 43, 44, 45, 46, 47, 48, 49, 50, 51 };
    f32 route_depth;
    f32 z;
    f32 depth;
    f32 total;
    f32 x;
    f32 y;
    f32 px;
    f32 py;
    u8 *marker;
    f32 cx;
    f32 cy;
    RouteMarkerDrawCoordinatorState *state;
    RouteMarkerDrawCoordinatorObject *object;
    s32 draw;
    s32 i;

    route_depth = -1000.0f;
    depth = -900.0f;
    for (i = 0; i < 29; i++) {
        state = worldmap_screen_state;
        if (state->active_314[i] == 1) {
            x = worldmap_screen_marker_positions[state->route_00 - 1][i].x;
            y = worldmap_screen_marker_positions[state->route_00 - 1][i].y;
            route_depth = text_object_draw(0x8002, sprite_file_find_group(state->table_DF8, marker_ids[i]), 0, -1,
                                      x, y, route_depth, 1.0f, 1.0f);
            x = worldmap_screen_state->marks_334[i].x;
            y = worldmap_screen_state->marks_334[i].y - 16.0f;
            depth = text_object_draw(0x8002, sprite_file_find_group(worldmap_screen_state->table_DF8, 0x27), 0, -1, x, y,
                                depth, 1.0f, 1.0f);
        }
    }

    total = depth;
    /* x and y keep the last active marker's position; with no active marker
       they are unassigned. */
    for (i = 0; i < worldmap_screen_state->count_14; i++) {
        total = text_object_draw(2, sprite_file_find_group(worldmap_screen_state->table_DF8, extra_ids[i]), 0, -1, x, y,
                            total, 1.0f, 1.0f);
    }

    state = worldmap_screen_state;
    px = (f32)(state->x_3C - 16);
    py = (f32)(state->y_40 - 16) + state->offset_CE8;
    if (state->mode_20 == 0) {
        object = sprite_file_find_group(state->table_DF8, 0x34);
        worldmap_sprite_rotation = (f32)(0xFFFF - player_actor->angle_48 % 0xFFFF);
        object->x_14 = px - 12.0f;
        object->y_18 = py - 32.0f;
        sprite_group_draw_temporary(total, worldmap_sprite_rotation, 1.0f, (s32)object, (s16)(object->width_0C / 2),
                    (s16)object->height_10, worldmap_screen_state->scale_CE0, 0, 0,
                    worldmap_screen_model->holder_04->resource_20);
        total += 0.05f * (f32)object->count_08;
        z = text_object_draw(0x8002, sprite_file_find_group(worldmap_screen_state->table_DF8, 0x43), 0, -1, px, py, total,
                        1.0f, 1.0f);
    } else {
        total = text_object_draw(0x8002, sprite_file_find_group(state->table_DF8, 0x43), 0, -1, 513.0f, 287.0f,
                            total, 1.0f, 1.0f);
        z = text_object_draw(2, sprite_file_find_group(worldmap_screen_state->table_DF8, 0x28), 0, -1, px, py, total, 1.0f,
                        1.0f);
    }

    state = worldmap_screen_state;
    draw = 1;
    switch (state->mode_20) {
    case 1:
        worldmap_sprite_rotation = 16384.0f;
        break;
    case 2:
        worldmap_sprite_rotation = 49152.0f;
        break;
    case 4:
        worldmap_sprite_rotation = 32768.0f;
        break;
    case 8:
        worldmap_sprite_rotation = 0.0f;
        break;
    case 5:
        worldmap_sprite_rotation = 24576.0f;
        break;
    case 9:
        worldmap_sprite_rotation = 8192.0f;
        break;
    case 6:
        worldmap_sprite_rotation = 40960.0f;
        break;
    case 10:
        worldmap_sprite_rotation = 57344.0f;
        break;
    default:
        draw = 0;
        break;
    }
    if (draw == 1) {
        z = text_object_draw(0xC002, sprite_file_find_group(state->table_DF8, 0x23), 0, -1, (f32)state->x_24,
                        (f32)state->y_28, z, 1.0f, 1.0f);
    }

    marker = camera_panel0_group0;
    cx = 500.0f;
    cy = 332.0f;
    if (worldmap_screen_state->shifted_3A != 0) {
        cx += 8.0f;
        cy += 8.0f;
    }
    z = text_object_draw(0x8004, marker, 0, -1, cx, cy, z, 1.0f, 1.0f);
    marker = camera_panel0_group1;
    cx = 492.0f;
    cy = 324.0f;
    if (worldmap_screen_state->shifted_3A != 0) {
        cx += 8.0f;
        cy += 8.0f;
    }
    z = text_object_draw(0x8004, marker, 0, -1, cx, cy, z, 1.0f, 1.0f);
    worldmap_sprite_rotation = (f32)(0xFFFF - (s32)player_actor->angle_48 % 0xFFFF);
    marker = camera_panel0_group2;
    cx = 548.0f;
    cy = 346.0f;
    if (worldmap_screen_state->shifted_3A != 0) {
        cx += 8.0f;
        cy += 8.0f;
    }
    z = text_object_draw(0xC004, marker, 0, -1, cx, cy, z, 1.0f, 1.0f);
    marker = camera_panel0_group3;
    cx = 543.0f;
    cy = 340.0f;
    if (worldmap_screen_state->shifted_3A != 0) {
        cx += 8.0f;
        cy += 8.0f;
    }
    z = text_object_draw(0xC004, marker, 0, -1, cx, cy, z, 1.0f, 1.0f);
    marker = camera_panel0_group4;
    cx = 547.0f;
    cy = 379.0f;
    if (worldmap_screen_state->shifted_3A != 0) {
        cx += 8.0f;
        cy += 8.0f;
    }
    text_object_draw(0x8004, marker, 0, -1, cx, cy, z, 1.0f, 1.0f);
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec2f {
    f32 x;
    f32 y;
} Vec2f;

typedef struct Vec3f {
    f32 x;
    f32 y;
    f32 z;
} Vec3f;

typedef struct Matrix34 {
    f32 value[3][4];
} Matrix34;

typedef struct RouteRecord {
    u8 pad_00[0x24];
    u32 distance_limit;
} RouteRecord;

typedef struct RouteController {
    u8 pad_00[0x10];
    RouteRecord *record;
} RouteController;

typedef struct RouteState {
    u8 pad_000[0x1C8];
    RouteController *controller;
    u8 pad_1CC[0x30];
    s16 phase;
    u8 pad_1FE[0x34];
    u16 route_index;
} RouteState;

typedef struct VectorPair {
    Vec3f transform_input;
    Vec3f angle_input;
} VectorPair;

extern VectorPair camera_view;
extern Vec3f field_puzzle_slots[];

extern s32 encounter_gate;
extern s32 field_puzzle_mode;
extern s32 field_puzzle_steer_speed;
extern s16 field_puzzle_a_presses;
extern s32 field_puzzle_alert_state;
extern s32 field_puzzle_part_touching;
extern s32 field_puzzle_marker_grown;


extern s32 render_matrix_push_copy(void *source);
extern void render_matrix_project_to_screen(Matrix34 *matrix, const Vec3f *input, Vec2f *output);
extern s32 render_matrix_pop_several(s32 count);
extern void camera_free_look_publish(Vec2f *movement, void *value);
extern s32 directions_within_35_degrees(VectorPair *vectors, RouteState *route);

static inline f32 motion_step(void) {
    return 16384.0f *
           (5.0f * ((f32)field_puzzle_steer_speed / 10.0f) / 128.0f) /
           128.0f;
}

s32 field_puzzle_cursor_steer(RouteState *route, f32 distance) {
    Vec2f screen;
    Vec2f movement;
    s32 publish_value;
    VectorPair *vectors;
    Vec2f *move;

    vectors = &camera_view;

    render_matrix_push_copy(0);
    render_matrix_project_to_screen(0, &field_puzzle_slots[route->route_index], &screen);
    render_matrix_pop_several(1);

    if (field_puzzle_mode == 2 && field_puzzle_a_presses == 1) {
        field_puzzle_alert_state = 8;
    }

    publish_value = field_puzzle_alert_state != 0 ? -1 : 0;
    if (field_puzzle_marker_grown == 1) {
        publish_value = 0;
    }

    movement.x = movement.y = 0.0f;
    /* Retail reloads screen.y after each step store: the steps go through a
     * pointer view (standing allowance). */
    move = &movement;

    switch (field_puzzle_alert_state) {
    case 0:
        route->phase = 0;
        break;
    case 9:
        publish_value = -1;
        break;
    case 7:
        route->phase++;
        if (route->phase < 2) {
            if (screen.x <= 320.0f && screen.y <= 270.0f) {
                field_puzzle_alert_state = 3;
            }
            if (screen.x <= 320.0f && screen.y > 270.0f) {
                field_puzzle_alert_state = 4;
            }
            if (screen.x > 320.0f && screen.y <= 270.0f) {
                field_puzzle_alert_state = 5;
            }
            if (screen.x > 320.0f && screen.y > 270.0f) {
                field_puzzle_alert_state = 6;
            }
            field_puzzle_steer_speed -= 100;
        } else {
            field_puzzle_alert_state = 8;
        }
        break;
    case 1:
        field_puzzle_steer_speed = 300;
        field_puzzle_alert_state = 2;
    case 2:
        if (screen.x <= 320.0f && screen.y <= 270.0f) {
            field_puzzle_alert_state = 3;
        }
        if (screen.x <= 320.0f && screen.y > 270.0f) {
            field_puzzle_alert_state = 4;
        }
        if (screen.x > 320.0f && screen.y <= 270.0f) {
            field_puzzle_alert_state = 5;
        }
        if (screen.x > 320.0f && screen.y > 270.0f) {
            field_puzzle_alert_state = 6;
        }
        break;
    case 3: {
        s32 horizontal_done;
        s32 vertical_done;

        vertical_done = 0;
        horizontal_done = 0;
        if (screen.x < 320.0f) {
            move->y = motion_step();
        } else {
            horizontal_done = 1;
        }
        if (screen.y < 270.0f) {
            move->x = motion_step();
        }
        if (!(screen.y < 270.0f)) {
            vertical_done = 1;
        }
        if (horizontal_done == 1 && vertical_done == 1) {
            field_puzzle_alert_state = 7;
        }
        break;
    }
    case 4: {
        s32 horizontal_done;
        s32 vertical_done;

        vertical_done = 0;
        horizontal_done = 0;
        if (screen.x < 320.0f) {
            move->y = motion_step();
        } else {
            horizontal_done = 1;
        }
        if (screen.y >= 270.0f) {
            move->x = -motion_step();
        }
        if (!(screen.y >= 270.0f)) {
            vertical_done = 1;
        }
        if (horizontal_done == 1 && vertical_done == 1) {
            field_puzzle_alert_state = 7;
        }
        break;
    }
    case 5: {
        s32 horizontal_done;
        s32 vertical_done;

        vertical_done = 0;
        horizontal_done = 0;
        if (screen.x >= 320.0f) {
            move->y = -motion_step();
        } else {
            horizontal_done = 1;
        }
        if (screen.y < 270.0f) {
            move->x = motion_step();
        }
        if (!(screen.y < 270.0f)) {
            vertical_done = 1;
        }
        if (horizontal_done == 1 && vertical_done == 1) {
            field_puzzle_alert_state = 7;
        }
        break;
    }
    case 6: {
        s32 horizontal_done;
        s32 vertical_done;

        vertical_done = 0;
        horizontal_done = 0;
        if (screen.x >= 320.0f) {
            move->y = -motion_step();
        } else {
            horizontal_done = 1;
        }
        if (screen.y >= 270.0f) {
            move->x = -motion_step();
        }
        if (!(screen.y >= 270.0f)) {
            vertical_done = 1;
        }
        if (horizontal_done == 1 && vertical_done == 1) {
            field_puzzle_alert_state = 7;
        }
        break;
    }
    case 8:
        break;
    }

    camera_free_look_publish(&movement, (void *)publish_value);
    if (field_puzzle_alert_state != 0) {
        return field_puzzle_alert_state;
    }
    if (field_puzzle_part_touching != 0) {
        return 0;
    }
    if (distance > (f32)route->controller->record->distance_limit) {
        return 0;
    }
    if (encounter_gate == 0 && field_puzzle_mode != 2) {
        return 0;
    }
    if (!(screen.x > 267.0f) || !(screen.x < 383.0f) ||
        !(screen.y > 218.0f) || !(screen.y < 322.0f)) {
        return 0;
    }
    return directions_within_35_degrees(vectors, route);
}

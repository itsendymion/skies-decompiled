typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct PlayerActUpdateRoute PlayerActUpdateRoute;
typedef struct PlayerActUpdateTask PlayerActUpdateTask;

typedef struct PlayerActUpdateGate {
    s32 first;
    s32 second;
    s32 third;
} PlayerActUpdateGate;

typedef struct PlayerActUpdateLink {
    u8 pad_00[0x18];
    void *field_18;
    void *field_1c;
    void *field_20;
    void *field_24;
    void *field_28;
} PlayerActUpdateLink;

struct PlayerActUpdateRoute {
    u8 pad_00[0x38];
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    u8 pad_50[0xB4 - 0x50];
    void *field_b4;
    u8 pad_b8[0xC0 - 0xB8];
    void *field_c0;
    u8 pad_c4[0x104 - 0xC4];
    f32 field_104;
    u8 pad_108[0x170 - 0x108];
    u16 state_170;
    u8 pad_172[0x1BC - 0x172];
    PlayerActUpdateLink *field_1bc;
    PlayerActUpdateLink *field_1c0;
};

struct PlayerActUpdateTask {
    u8 pad_00[0x24];
    PlayerActUpdateRoute *route_24;
};

extern u8 event_flag_bits[];
extern void *pad_record_table[];
extern s32 field_puzzle_look_gate;
extern u32 player_touching_volume;
extern s32 player_climbing_flag;
extern u16 floor_encounter_zone;
extern f32 encounter_move_amount;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 player_is_ship;
extern s32 fade_overlay_shown;
extern s32 screen_fading;
extern void (*player_action_handlers[])(PlayerActUpdateRoute *);
extern const f32 lbl_80349E18;

extern void player_apply_route_command(PlayerActUpdateRoute *route);
extern s32 player_action_class(void);
extern s32 field_ship_spawn_wake(PlayerActUpdateRoute *route);
extern void player_footstep_sounds(PlayerActUpdateRoute *route);
extern f32 geometry_points_distance(f32 *a, f32 *b);
extern s32 camera_kind_current(void);
extern void collision_list_update_world(void *resource);
extern u32 field_ship_nearest_target(s32 mode, PlayerActUpdateRoute *route, void *resource);
extern s32 camera_look_mode_enter(void);
extern void camera_look_mode_leave(void);
extern void player_look_mode_fade(PlayerActUpdateRoute *route);

void player_act_update(PlayerActUpdateTask *arg0) {
    PlayerActUpdateGate gate;
    u32 result;
    s8 code;
    PlayerActUpdateRoute *route;

    if (player_is_ship == 1) {
        return;
    }

    route = arg0->route_24;
    player_apply_route_command(route);
    if (player_action_class() != 0) {
        player_input_diverted = 0;
    }
    floor_encounter_zone = 0;
    player_action_handlers[route->state_170](route);

    if (player_action_class() == 0) {
        gate.first = 1;
        gate.second = gate.first;
        gate.third = gate.first;
        if (player_input_diverted != 1) {
            if ((*(u32 *)(event_flag_bits + 0x84) & 0x80000000U) == 0) {
                gate.third = 0;
            }
        }
        if (gate.third == 0 && encounter_gate != -1) {
            gate.second = 0;
        }
        if (gate.second == 0 && fade_overlay_shown != 1) {
            gate.first = 0;
        }
        if (gate.first != 1 && encounter_gate == 0) {
            field_ship_spawn_wake(route);
            player_footstep_sounds(route);
        }
    }

    if (floor_encounter_zone < 1 || floor_encounter_zone > 8) {
        encounter_move_amount = lbl_80349E18;
    } else {
        encounter_move_amount += geometry_points_distance(&route->field_38, &route->field_104);
    }

    gate.first = 1;
    gate.second = gate.first;
    gate.third = gate.first;
    if (player_input_diverted != 1) {
        if ((*(u32 *)(event_flag_bits + 0x84) & 0x80000000U) == 0) {
            gate.third = 0;
        }
    }
    if (gate.third == 0 && encounter_gate != -1) {
        gate.second = 0;
    }
    if (gate.second == 0 && fade_overlay_shown != 1) {
        gate.first = 0;
    }
    if (gate.first == 0) {
        if ((*(u32 *)(event_flag_bits + 0x84) & 0x80000000U) == 0) {
            code = (s8)camera_kind_current();
            if (code != 0x0C && screen_fading != 1) {
                PlayerActUpdateLink *link;

                link = route->field_1bc;
                if (player_climbing_flag == 0) {
                    link->field_18 = (u8 *)route + 0x38;
                    link->field_20 = (u8 *)route + 0x44;
                    link->field_24 = 0;
                    link->field_28 = 0;
                } else {
                    link->field_18 = (u8 *)route + 0x38;
                    link->field_20 = (u8 *)route + 0x44;
                    link->field_24 = (u8 *)route + 0xB4;
                    link->field_28 = (u8 *)route + 0xC0;
                }
                collision_list_update_world(link);
                result = field_ship_nearest_target(0, route, link);
                if ((*(u32 *)((u8 *)pad_record_table[0] + 8) & 0x00000100U) != 0) {
                    if (player_action_class() == 0) {
                        PlayerActUpdateLink *other;

                        other = route->field_1c0;
                        ((f32 *)other->field_18)[0] = route->field_38;
                        ((f32 *)other->field_18)[1] = route->field_3c;
                        ((f32 *)other->field_18)[2] = route->field_40;
                        ((u32 *)other->field_20)[0] = route->field_44;
                        ((u32 *)other->field_20)[1] = route->field_48;
                        ((u32 *)other->field_20)[2] = route->field_4c;
                        collision_list_update_world(other);
                        result |= field_ship_nearest_target(1, route, other);
                    }
                }
            }
        }
        player_touching_volume = result;
    }

    if (encounter_gate != -1) {
        if ((*(u32 *)((u8 *)pad_record_table[0] + 8) & 0x00000800U) != 0) {
            if (field_puzzle_look_gate == 0) {
                if (player_action_class() == 0) {
                    if (encounter_gate == 0) {
                        if (camera_look_mode_enter() == 1) {
                            encounter_gate = 1;
                            player_input_diverted = 1;
                        }
                    } else {
                        camera_look_mode_leave();
                        encounter_gate = 2;
                    }
                }
            }
        }
        player_look_mode_fade(route);
    }
}

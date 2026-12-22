typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct PlayerChangeExecuteRoute PlayerChangeExecuteRoute;
typedef struct PlayerChangeExecuteShip PlayerChangeExecuteShip;
typedef struct PlayerChangeExecuteInput PlayerChangeExecuteInput;
typedef struct PlayerChangeExecutePointers PlayerChangeExecutePointers;
typedef struct PlayerChangeExecuteEntry PlayerChangeExecuteEntry;

struct PlayerChangeExecutePointers {
    unsigned char pad_00[0x18];
    void *field_18;
    void *field_1C;
    void *field_20;
};

struct PlayerChangeExecuteInput {
    unsigned char pad_00[0x10];
    u32 field_10;
    unsigned char pad_14[0x8];
    u32 field_1C;
};

struct PlayerChangeExecuteRoute {
    unsigned char pad_000[0x38];
    unsigned char field_038[0x0C];
    unsigned char field_044[0x0C];
    unsigned char field_050[0x78];
    u32 field_0C8;
    unsigned char pad_0CC[0x18];
    u32 field_0E4;
    u32 field_0E8;
    unsigned char pad_0EC[0x4];
    u32 field_0F0;
    unsigned char pad_0F4[0x0C];
    u32 field_100;
    unsigned char pad_104[0x68];
    u16 field_16C;
    u16 pad_16E;
    u16 field_170;
    u16 field_172;
    unsigned char pad_174[0x6];
    u16 field_17A;
    unsigned char pad_17C[0x10];
    f32 field_18C;
    unsigned char pad_190[0x0C];
    u32 field_19C;
    f32 field_1A0;
    f32 field_1A4;
    unsigned char pad_1A8[0x14];
    PlayerChangeExecutePointers *field_1BC;
    unsigned char pad_1C0[0x8];
    PlayerChangeExecuteInput *input_1C8;
};

struct PlayerChangeExecuteShip {
    unsigned char pad_00[0x24];
    PlayerChangeExecuteRoute *route_24;
};

struct PlayerChangeExecuteEntry {
    unsigned char pad_00[0x94];
    f32 field_94;
    f32 field_98;
    f32 field_9C;
    f32 field_A0;
};

extern u32 player_change_request;
extern u32 player_change_saved_model;
extern u32 player_change_saved_chunks;
extern u32 player_change_saved_parameters;
extern u32 player_change_saved_volumes;
extern u32 player_change_saved_textures;
extern u32 player_change_id;
extern s32 player_change_skip_motion;
extern s32 player_still_frames;
extern f32 player_walk_motion_rate;
extern f32 player_stick_speed_scale;
extern f32 player_stick_speed_copy;
extern f32 player_run_speed;
extern f32 player_walk_speed;
extern PlayerChangeExecuteRoute *player_actor;
extern void *player_task;
extern PlayerChangeExecuteEntry player_variant_records[];
extern const f32 lbl_80349E18;
extern const char player_change_execute_message1[];
extern const char player_change_execute_message2[];

extern void actor_script_state_free(PlayerChangeExecuteRoute *state);
extern PlayerChangeExecuteShip *field_record_spawned_object(u32 id);
extern void debug_print_compiled_out(const char *fmt, ...);
extern void actor_note_selected_change(s32 arg0, PlayerChangeExecuteRoute *state);
extern s32 player_variant_index(void);
extern void player_variant_footprint(s32 index);
extern void actor_script_state_create(void *arg0);
extern void script_handler_install(PlayerChangeExecuteRoute *state, s32 arg1, void (*callback)(void));
extern void player_change_take_motion(void);

/*
 * Execute a pending player-change request (player_change_request, "plchg"): swap the player
 * object onto another object's route data, or restore the saved original for
 * 0x7FFFFFFF or the player's own id.
 */
void player_change_execute(s32 arg0) {
    PlayerChangeExecuteRoute *state;
    PlayerChangeExecuteRoute *route;
    PlayerChangeExecuteShip *ship;
    u16 id;
    f32 zero;
    f32 old;

    if (player_change_request == 0) {
        return;
    }

    actor_script_state_free(player_actor);

    if (arg0 == 0x7FFFFFFF) {
        goto restore;
    }

    id = (u16)arg0;
    if (id == player_actor->field_17A) {
        goto restore;
    }

    /* "Player Change Error 2 Times !!"; player_change_saved_model is the saved +0xE4 word. */
    if (player_change_saved_model != 0) {
        debug_print_compiled_out(player_change_execute_message1);
    }

    ship = field_record_spawned_object(id);
    if (ship == 0) {
        /* "Can't Search Player Sub Task(plchg)"; retail still dereferences ship. */
        debug_print_compiled_out(player_change_execute_message2);
    }

    state = player_actor;
    route = ship->route_24;
    /* Save the player's fields for the later restore. */
    player_change_saved_model = state->field_0E4;
    player_change_saved_chunks = state->input_1C8->field_1C;
    player_change_saved_parameters = state->input_1C8->field_10;
    /* Pointer saved in a 32-bit global. */
    player_change_saved_volumes = (u32)state->field_1BC;
    player_change_saved_textures = state->field_100;
    player_change_id = id;
    state->field_0E4 = route->field_0E4;
    player_actor->input_1C8->field_1C = route->input_1C8->field_1C;
    player_actor->input_1C8->field_10 = route->input_1C8->field_10;
    player_actor->field_100 = route->field_100;
    player_actor->field_1BC = route->field_1BC;
    player_actor->field_1BC->field_18 = player_actor->field_038;
    player_actor->field_1BC->field_1C = player_actor->field_050;
    player_actor->field_1BC->field_20 = player_actor->field_044;
    player_actor->field_170 = 1;
    player_actor->field_172 = 0;
    player_actor->field_16C = 0;
    player_actor->field_0C8 = 0;
    actor_note_selected_change(1, player_actor);

    state = player_actor;
    zero = lbl_80349E18;
    state->field_0F0 = state->field_0E8;
    old = player_actor->field_18C;
    player_actor->field_1A0 = old;
    player_actor->field_18C = zero;
    player_actor->field_1A4 = zero;
    player_actor->field_19C = 1;
    player_still_frames = 0;
    goto common_tail;

restore:
    if (player_change_saved_model != 0) {
        ship = field_record_spawned_object(player_change_id);
        if (ship != 0) {
            route = ship->route_24;
            route->field_1BC = player_actor->field_1BC;
            route->field_1BC->field_18 = route->field_038;
            route->field_1BC->field_1C = route->field_050;
            route->field_1BC->field_20 = route->field_044;
        }

        player_actor->field_0E4 = player_change_saved_model;
        player_actor->input_1C8->field_1C = player_change_saved_chunks;
        player_actor->input_1C8->field_10 = player_change_saved_parameters;
        player_actor->field_1BC = (PlayerChangeExecutePointers *)player_change_saved_volumes;
        player_actor->field_100 = player_change_saved_textures;
        player_actor->field_170 = 1;
        player_actor->field_172 = 0;
        player_actor->field_16C = 0;
        player_actor->field_0C8 = 0;
        actor_note_selected_change(1, player_actor);

        state = player_actor;
        zero = lbl_80349E18;
        state->field_0F0 = state->field_0E8;
        old = player_actor->field_18C;
        player_actor->field_1A0 = old;
        player_actor->field_18C = zero;
        player_actor->field_1A4 = zero;
        player_actor->field_19C = 1;
        player_still_frames = 0;
        player_change_saved_model = 0;
        player_change_id = 0;
    }

common_tail:
    player_change_skip_motion = 1;
    player_change_request = 0;
    player_variant_footprint(player_variant_index());
    player_walk_motion_rate = player_variant_records[player_variant_index()].field_A0;
    player_stick_speed_scale = player_variant_records[player_variant_index()].field_94;
    player_stick_speed_copy = player_variant_records[player_variant_index()].field_94;
    player_run_speed = player_variant_records[player_variant_index()].field_98;
    player_walk_speed = player_variant_records[player_variant_index()].field_9C;
    actor_script_state_create(player_task);
    script_handler_install(player_actor, 0xD, player_change_take_motion);
}

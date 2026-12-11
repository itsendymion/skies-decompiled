typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct PlayerRouteObjectSetupObject {
    u32 field_00;
    u32 field_04;
    unsigned char data_08[0x30];
    f32 field_38;
    f32 field_3c;
    f32 field_40;
    u32 field_44;
    u32 field_48;
    u32 field_4c;
    unsigned char data_50[0x120];
    u16 state_170;
    u16 state_172;
    unsigned char data_174[0x34];
    f32 field_1a8;
    unsigned char data_1ac[0xC];
    void *field_1b8;
    unsigned char data_1bc[0x8];
    void *field_1c4;
} PlayerRouteObjectSetupObject;

typedef struct PlayerRouteObjectSetupEntry {
    unsigned char data_00[0x94];
    f32 field_94;
    f32 field_98;
    f32 field_9c;
    f32 field_a0;
} PlayerRouteObjectSetupEntry;

extern s32 player_change_request;
extern s32 player_still_frames;
extern s32 encounter_gate;
extern s32 player_input_diverted;
extern s32 player_is_ship;
extern f32 encounter_move_amount;
extern f32 player_turn_rate;
extern f32 ladder_motion_rate;
extern f32 player_stick_speed_copy;
extern f32 player_run_speed;
extern f32 player_walk_speed;
extern f32 player_stick_speed_scale;
extern f32 player_walk_motion_rate;
extern s32 player_resume_heading;
extern u16 player_resume_route_id;
extern f32 player_resume_z;
extern f32 player_resume_y;
extern f32 player_resume_x;
extern PlayerRouteObjectSetupEntry player_variant_records[];
extern const f32 lbl_80349E18;
extern const f32 lbl_80349E30;
extern const f32 lbl_80349E64;
extern const f32 lbl_80349E7C;
extern const f32 lbl_80349E90;
extern const f32 lbl_80349E94;
extern const f32 lbl_80349ED8;

extern void *arena_allocate_tracked(s32 size);
extern s32 player_variant_index(void);
extern void actor_note_selected_change(s32 type, PlayerRouteObjectSetupObject *arg0);
extern void object_param_block_set_defaults(s32 type, PlayerRouteObjectSetupObject *arg0);
extern void player_variant_footprint(s32 index);
extern void *ground_probe_state_new(s32 arg0, s32 arg1, s32 arg2);
extern void ground_probe_state_init(s32 arg0, u16 arg1, void *arg2);

void player_route_object_setup(PlayerRouteObjectSetupObject *arg0) {
    arg0->field_1c4 = arena_allocate_tracked(0x18);

    player_walk_motion_rate = player_variant_records[player_variant_index()].field_a0;
    player_stick_speed_scale = player_variant_records[player_variant_index()].field_94;
    player_stick_speed_copy = player_variant_records[player_variant_index()].field_94;
    player_run_speed = player_variant_records[player_variant_index()].field_98;
    player_walk_speed = player_variant_records[player_variant_index()].field_9c;
    player_turn_rate = lbl_80349E7C;
    ladder_motion_rate = lbl_80349E94;
    arg0->state_170 = 1;
    arg0->state_172 = 0;
    player_input_diverted = 0;
    actor_note_selected_change(1, arg0);
    arg0->field_1a8 = lbl_80349ED8;
    object_param_block_set_defaults(1, arg0);

    arg0->field_04 = 0;
    player_still_frames = 0;
    arg0->field_4c = 0;
    arg0->field_44 = 0;

    if (lbl_80349E90 != player_resume_x) {
        arg0->field_38 = player_resume_x;
        arg0->field_3c = player_resume_y;
        arg0->field_40 = player_resume_z;
        arg0->field_48 = (s32)(lbl_80349E64 * player_resume_heading);
    }

    player_variant_footprint(player_variant_index());
    arg0->field_1b8 = ground_probe_state_new(0xFFFF, 0xFFFF, 0);

    if (((u32)player_resume_route_id + 0x80010000) != 0xFFFF &&
        (lbl_80349E90 != player_resume_x)) {
        ground_probe_state_init(0xFFFF, player_resume_route_id, arg0->field_1b8);
    }

    player_change_request = 0;
    player_is_ship = 0;
    encounter_move_amount = lbl_80349E18;
    encounter_gate = 0;
}

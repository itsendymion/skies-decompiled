typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorScriptStateCopyCreateState {
    u8 pad_000[0x1C];
    f32 fade_1C;
    u8 pad_020[0xCC];
    s32 field_EC;
    s32 field_F0;
    u8 pad_0F4[0x74];
    s16 field_168;
    u8 pad_16A[8];
    s16 slot_172;
    u8 pad_174[0x44];
    void *texture_1B8;
    s32 field_1BC;
} ActorScriptStateCopyCreateState;

typedef struct ActorScriptStateCopyCreateLink {
    s32 flags_00;
    u8 pad_04[4];
    ActorScriptStateCopyCreateState *state_08;
    s16 slot_0C;
    u8 pad_0E[0x0A];
    s16 kind_18;
    u8 pad_1A[0x0A];
    f32 x_24;
    f32 y_28;
    f32 z_2C;
    f32 prev_x_30;
    f32 prev_y_34;
    f32 prev_z_38;
    s32 a_3C;
    s32 b_40;
    s32 c_44;
    u8 pad_48[0x0C];
    u8 first_54[0x0C];
    u8 second_60[0x0C];
} ActorScriptStateCopyCreateLink;

typedef struct ActorScriptStateCopyCreateObject {
    u8 pad_000[0x38];
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    s32 a_44;
    s32 b_48;
    s32 c_4C;
    u8 pad_050[0xB4];
    /* Previous position: script_cmd_place_facing/fn_8015D910 copy +0x38..+0x40 here. */
    f32 prev_x_104;
    f32 prev_y_108;
    f32 prev_z_10C;
    u8 pad_110[0xC4];
    s32 started_1D4;
    ActorScriptStateCopyCreateLink *link_1D8;
} ActorScriptStateCopyCreateObject;

extern ActorScriptStateCopyCreateObject *player_actor;
extern s32 player_script_held;
extern const f32 lbl_8034AA44;

extern void camera_look_mode_leave(void);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void words_copy_block(void *destination, const void *source, s32 size);
extern void *ground_probe_state_new(s32 first, s32 second, s32 third);
extern void *memset(void *destination, int value, u32 size);

s32 actor_script_state_copy_create(ActorScriptStateCopyCreateObject *object)
{
    ActorScriptStateCopyCreateState *state;
    ActorScriptStateCopyCreateLink *link;
    f32 x;
    f32 y;
    f32 z;

    link = object->link_1D8;
    if (link->state_08 == 0) {
        if (player_actor == object) {
            link->flags_00 &= ~0x100;
            player_script_held = 1;
            camera_look_mode_leave();
        }
        link->state_08 = arena_allocate_counted_list0(1, 0x270);
        state = link->state_08;
        if (state != 0) {
            words_copy_block(state, object, 0x270);
            state->field_F0 = 0;
            state->field_168 = 0;
            link->flags_00 &= ~4;
            if (state->texture_1B8 == 0) {
                state->texture_1B8 = ground_probe_state_new(0xFFFF, 0xFFFF, 4);
                link->flags_00 |= 2;
            }
            x = object->x_38;
            y = object->y_3C;
            z = object->z_40;
            link->z_2C = z;
            link->y_28 = y;
            link->x_24 = x;
            x = object->prev_x_104;
            y = object->prev_y_108;
            z = object->prev_z_10C;
            link->prev_z_38 = z;
            link->prev_y_34 = y;
            link->prev_x_30 = x;
            if (link->flags_00 & 8) {
                state->field_1BC = 0;
                state->fade_1C = lbl_8034AA44;
            }
            memset(link->first_54, 0, 0xC);
            memset(link->second_60, 0, 0xC);
            link->a_3C = object->a_44;
            link->b_40 = object->b_48;
            link->c_44 = object->c_4C;
            if (link->kind_18 != -1) {
                state->slot_172 = link->kind_18;
            } else {
                state->slot_172 = 0;
            }
            state->field_EC = 0;
            object->started_1D4 = 1;
            link->slot_0C = 0;
        }
    }
    return 0;
}

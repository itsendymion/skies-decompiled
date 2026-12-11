typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef float f32;

typedef struct PlayerChangeTakeMotionTask {
    unsigned char pad_00[0x24];
    struct PlayerChangeTakeMotionRoute *route_24;
} PlayerChangeTakeMotionTask;

typedef struct PlayerChangeTakeMotionRoute {
    unsigned char pad_000[0x44];
    u32 field_044;
    unsigned char pad_048[0xE8 - 0x48];
    u32 field_0E8;
    unsigned char pad_0EC[0xF0 - 0xEC];
    u32 field_0F0;
    unsigned char pad_0F4[0x170 - 0xF4];
    u16 state_170;
    u16 field_172;
    unsigned char pad_174[0x18C - 0x174];
    f32 field_18C;
    unsigned char pad_190[0x19C - 0x190];
    s32 field_19C;
    f32 field_1A0;
} PlayerChangeTakeMotionRoute;

extern f32 stick_history[];
extern const f32 lbl_80349E18;
extern s32 player_change_skip_motion;

extern s32 player_action_class(void);
extern void actor_note_selected_change(s32 selector, PlayerChangeTakeMotionRoute *route);

void player_change_take_motion(PlayerChangeTakeMotionTask *task, PlayerChangeTakeMotionRoute *source) {
    u16 state;

    stick_history[0] = lbl_80349E18;
    stick_history[1] = lbl_80349E18;
    stick_history[2] = lbl_80349E18;
    stick_history[3] = lbl_80349E18;
    stick_history[4] = lbl_80349E18;
    stick_history[5] = lbl_80349E18;
    stick_history[6] = lbl_80349E18;
    stick_history[7] = lbl_80349E18;

    state = task->route_24->state_170;
    if ((state < 0x16) || (state > 0x19)) {
        task->route_24->field_044 = 0;
    }

    if (player_change_skip_motion == 1) {
        player_change_skip_motion = 0;
        return;
    }

    state = task->route_24->state_170;
    if (((state >= 1) && (state <= 4)) ||
        ((state >= 0x16) && (state <= 0x19))) {
        task->route_24->field_0E8 = source->field_0E8;
        task->route_24->field_18C = source->field_18C;
        state = task->route_24->state_170;
        if ((state >= 1) && (state <= 4)) {
            task->route_24->state_170 = 1;
        } else {
            task->route_24->state_170 = 0x16;
        }
        task->route_24->field_172 = 0;
        actor_note_selected_change(1, task->route_24);
        return;
    }

    if ((state >= 7) && (state <= 8)) {
        task->route_24->field_0E8 = source->field_0E8;
        task->route_24->field_18C = source->field_18C;
        actor_note_selected_change(0x1D, task->route_24);
        return;
    }

    if (player_action_class() == 4) {
        task->route_24->field_0F0 = source->field_0E8;
        task->route_24->field_1A0 = source->field_18C;
        task->route_24->field_19C = 0;
    } else {
        task->route_24->field_0E8 = source->field_0E8;
        task->route_24->field_18C = source->field_18C;
        task->route_24->field_19C = 0;
    }
}

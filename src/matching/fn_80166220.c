typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdTurnToGoalVec3 {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdTurnToGoalVec3;

typedef struct ScriptCmdTurnToGoalLink {
    u8 pad_00[0x18];
    ScriptCmdTurnToGoalVec3 *position_18;
    u8 pad_1C[4];
    s32 *angles_20;
} ScriptCmdTurnToGoalLink;

typedef struct ScriptCmdTurnToGoalOwner {
    u8 pad_00[0x38];
    ScriptCmdTurnToGoalVec3 position_38;
    s32 angle_44[3];
    u8 pad_50[0x18];
    s32 speed_68[3];
    u8 pad_74[0x9C];
    s32 target_110[3];
    u8 pad_11C[0x56];
    u16 index_172;
    u8 pad_174[0x1C];
    f32 phase_190;
    u8 pad_194[4];
    s32 active_198;
    u8 pad_19C[0x20];
    ScriptCmdTurnToGoalLink *link_1BC;
} ScriptCmdTurnToGoalOwner;

typedef struct ScriptCmdTurnToGoalChild {
    u8 pad_00[8];
    ScriptCmdTurnToGoalOwner *owner_08;
    u8 pad_0C[0xE];
    s16 index_1A;
    u8 pad_1C[4];
    f32 phase_20;
} ScriptCmdTurnToGoalChild;

typedef struct ScriptCmdTurnToGoalRoot {
    u8 pad_00[0x1D8];
    ScriptCmdTurnToGoalChild *child_1D8;
} ScriptCmdTurnToGoalRoot;

typedef struct ScriptCmdTurnToGoalRecord {
    u8 pad_00[0x2C];
    u32 state_2C;
} ScriptCmdTurnToGoalRecord;

typedef struct ScriptCmdTurnToGoalEvent {
    u8 pad_00[0x1C];
    u32 count_1C;
    ScriptCmdTurnToGoalRecord *records_20;
} ScriptCmdTurnToGoalEvent;

typedef struct ScriptCmdTurnToGoalGlobal {
    u8 pad_00[4];
    s32 route_id_04;
    s8 kind_08;
} ScriptCmdTurnToGoalGlobal;

extern ScriptCmdTurnToGoalGlobal party_route;
extern const f32 lbl_8034AAF0;

extern void collision_list_update_world(ScriptCmdTurnToGoalLink *link);
extern void actor_switch_motion(s32 target, ScriptCmdTurnToGoalOwner *owner, f32 phase);

static inline s32 fn_80166220_step(ScriptCmdTurnToGoalOwner *owner, u32 axis)
{
    s16 delta;

    if (owner != 0 && axis < 3) {
        owner->angle_44[axis] += owner->speed_68[axis];
        delta = owner->target_110[axis] - owner->angle_44[axis];
        if ((owner->speed_68[axis] > 0 && delta <= 0) || (owner->speed_68[axis] <= 0 && delta >= 0)) {
            owner->angle_44[axis] = owner->target_110[axis];
            return 1;
        }
    }
    return 0;
}

static inline void fn_80166220_sync(ScriptCmdTurnToGoalOwner *owner)
{
    ScriptCmdTurnToGoalLink *link;
    ScriptCmdTurnToGoalVec3 *position;
    f32 x;
    f32 y;
    f32 z;

    if (owner == 0) {
        return;
    }
    if (owner->link_1BC == 0) {
        return;
    }
    link = owner->link_1BC;
    position = link->position_18;
    x = owner->position_38.x;
    y = owner->position_38.y;
    z = owner->position_38.z;
    position->z = z;
    position->y = y;
    position->x = x;
    owner->link_1BC->angles_20[0] = owner->angle_44[0];
    owner->link_1BC->angles_20[1] = owner->angle_44[1];
    owner->link_1BC->angles_20[2] = owner->angle_44[2];
    collision_list_update_world(owner->link_1BC);
}

static inline s32 fn_80166220_step_all(ScriptCmdTurnToGoalOwner *owner, s32 result)
{
    s32 i;

    if (owner != 0) {
        for (i = 0; i < 3; i++) {
            result = fn_80166220_step(owner, i) && result;
        }
    }
    return result;
}

static inline s32 fn_80166220_rotate(ScriptCmdTurnToGoalOwner *owner, f32 phase)
{
    s32 result = 1;

    if (owner != 0) {
        s32 saved_x;
        s32 saved_z;

        saved_x = owner->angle_44[0];
        saved_z = owner->angle_44[2];
        result = fn_80166220_step_all(owner, result);
        if (party_route.route_id_04 != 0x1C || party_route.kind_08 != 'b') {
            owner->angle_44[0] = saved_x;
            owner->angle_44[2] = saved_z;
        }
        fn_80166220_sync(owner);
        if (result != 0) {
            owner->phase_190 = phase;
        }
    }
    return result;
}

s32 script_cmd_turn_to_goal(ScriptCmdTurnToGoalRoot *root, ScriptCmdTurnToGoalEvent *event)
{
    s32 result;
    ScriptCmdTurnToGoalChild *child;
    ScriptCmdTurnToGoalOwner *owner;
    s32 ready;
    ScriptCmdTurnToGoalRecord *record;

    child = root->child_1D8;
    result = 1;
    owner = child->owner_08;
    if (owner != 0) {
        result = fn_80166220_rotate(owner, child->phase_20);
        result = result != 0;
        if (root->child_1D8 != 0 && event != 0 && event->records_20 != 0 && event->count_1C != 0 &&
            event->count_1C > (u32)root->child_1D8->index_1A) {
            ready = 1;
        } else {
            ready = 0;
        }
        if (ready != 0) {
            record = &event->records_20[child->index_1A];
            if (record->state_2C != 1 && owner->active_198 != 0) {
                actor_switch_motion(owner->index_172, owner, lbl_8034AAF0);
            }
        }
    }
    return result;
}

typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct ScriptCmdMoveVelocityGoalVec3 {
    f32 x;
    f32 y;
    f32 z;
} ScriptCmdMoveVelocityGoalVec3;

typedef struct ScriptCmdMoveVelocityGoalLink {
    u8 pad_00[0x18];
    ScriptCmdMoveVelocityGoalVec3 *position_18;
    u8 pad_1C[4];
    s32 *angles_20;
} ScriptCmdMoveVelocityGoalLink;

typedef struct ScriptCmdMoveVelocityGoalOwner {
    u8 pad_00[0x38];
    ScriptCmdMoveVelocityGoalVec3 position_38;
    s32 angle_44[3];
    u8 pad_50[0xC];
    ScriptCmdMoveVelocityGoalVec3 velocity_5C;
    u8 pad_68[0x9C];
    ScriptCmdMoveVelocityGoalVec3 target_104;
    u8 pad_110[0xA8];
    void *collision_1B8;
    ScriptCmdMoveVelocityGoalLink *link_1BC;
} ScriptCmdMoveVelocityGoalOwner;

typedef struct ScriptCmdMoveVelocityGoalChild {
    u8 pad_00[8];
    ScriptCmdMoveVelocityGoalOwner *owner_08;
    u8 pad_0C[0xE];
    s16 index_1A;
} ScriptCmdMoveVelocityGoalChild;

typedef struct ScriptCmdMoveVelocityGoalRoot {
    u8 pad_00[0x38];
    ScriptCmdMoveVelocityGoalVec3 position_38;
    u8 pad_44[0xC0];
    ScriptCmdMoveVelocityGoalVec3 target_104;
    u8 pad_110[0xC8];
    ScriptCmdMoveVelocityGoalChild *child_1D8;
} ScriptCmdMoveVelocityGoalRoot;

typedef struct ScriptCmdMoveVelocityGoalRecord {
    u8 pad_00[4];
    f32 speed_04;
    u8 pad_08[0x28];
} ScriptCmdMoveVelocityGoalRecord;

typedef struct ScriptCmdMoveVelocityGoalEvent {
    u8 pad_00[0x1C];
    u32 count_1C;
    ScriptCmdMoveVelocityGoalRecord *records_20;
} ScriptCmdMoveVelocityGoalEvent;

extern const f32 lbl_8034AAF4;
extern const f32 lbl_8034AAF8;

extern s32 ground_floor_position(ScriptCmdMoveVelocityGoalVec3 *position, void *collision);
extern f32 vector_dot_product(ScriptCmdMoveVelocityGoalVec3 *first, ScriptCmdMoveVelocityGoalVec3 *second);
extern void collision_list_update_world(ScriptCmdMoveVelocityGoalLink *link);

static inline s32 fn_801664A4_settled2(ScriptCmdMoveVelocityGoalOwner *owner)
{
    ScriptCmdMoveVelocityGoalVec3 delta;
    ScriptCmdMoveVelocityGoalVec3 velocity;
    s32 settled;

    settled = 1;
    if (&owner->velocity_5C != 0 && &owner->position_38 != 0 && &owner->target_104 != 0) {
        delta.x = owner->target_104.x - owner->position_38.x;
        delta.y = lbl_8034AAF4;
        delta.z = owner->target_104.z - owner->position_38.z;
        velocity.x = owner->velocity_5C.x;
        velocity.y = lbl_8034AAF4;
        velocity.z = owner->velocity_5C.z;
        if (vector_dot_product(&delta, &velocity) > lbl_8034AAF4) {
            settled = 0;
        }
    }
    return settled;
}

static inline s32 fn_801664A4_settled(ScriptCmdMoveVelocityGoalOwner *owner)
{
    ScriptCmdMoveVelocityGoalVec3 delta;
    ScriptCmdMoveVelocityGoalVec3 velocity;

    if (&owner->velocity_5C != 0 && &owner->position_38 != 0 && &owner->target_104 != 0) {
        delta.x = owner->target_104.x - owner->position_38.x;
        delta.y = owner->target_104.y - owner->position_38.y;
        delta.z = owner->target_104.z - owner->position_38.z;
        velocity.x = owner->velocity_5C.x;
        velocity.y = owner->velocity_5C.y;
        velocity.z = owner->velocity_5C.z;
        if (vector_dot_product(&delta, &velocity) > lbl_8034AAF4) {
            return 0;
        }
    }
    return 1;
}

static inline void fn_801664A4_sync(ScriptCmdMoveVelocityGoalOwner *owner)
{
    ScriptCmdMoveVelocityGoalLink *link;
    ScriptCmdMoveVelocityGoalVec3 *position;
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

s32 script_cmd_move_velocity_goal(ScriptCmdMoveVelocityGoalRoot *root, ScriptCmdMoveVelocityGoalEvent *event)
{
    ScriptCmdMoveVelocityGoalChild *child;
    ScriptCmdMoveVelocityGoalOwner *owner;
    s32 result;
    ScriptCmdMoveVelocityGoalRecord *record;
    s32 ready;
    s32 more;
    f32 x;
    f32 y;
    f32 z;
    f32 px;
    f32 py;
    f32 pz;
    f32 vx;
    f32 vy;
    f32 vz;

    result = 2;
    child = root->child_1D8;
    owner = child->owner_08;
    if (owner != 0) {
        if (child != 0 && event != 0 && event->records_20 != 0 && event->count_1C != 0 && event->count_1C > (u32)child->index_1A) {
            ready = 1;
        } else {
            ready = 0;
        }
        if (ready != 0) {
            record = &event->records_20[child->index_1A];
            pz = owner->position_38.z;
            vz = owner->velocity_5C.z;
            py = owner->position_38.y;
            vy = owner->velocity_5C.y;
            px = owner->position_38.x;
            vx = owner->velocity_5C.x;
            owner->position_38.z = pz + vz;
            owner->position_38.y = py + vy;
            owner->position_38.x = px + vx;
            if (lbl_8034AAF8 == record->speed_04) {
                ground_floor_position(&owner->position_38, owner->collision_1B8);
            }
            result = 0;
            if ((lbl_8034AAF8 == record->speed_04 && fn_801664A4_settled2(owner) != 0) || (lbl_8034AAF8 != record->speed_04 && fn_801664A4_settled(owner) != 0)) {
                owner->velocity_5C.z = lbl_8034AAF4;
                owner->velocity_5C.y = lbl_8034AAF4;
                owner->velocity_5C.x = lbl_8034AAF4;
                x = root->target_104.x;
                y = root->target_104.y;
                z = root->target_104.z;
                root->position_38.z = z;
                root->position_38.y = y;
                root->position_38.x = x;
                if (lbl_8034AAF8 == record->speed_04) {
                    ground_floor_position(&owner->position_38, owner->collision_1B8);
                }
                more = 0;
                if (event->count_1C != 0 && (u32)child->index_1A < event->count_1C - 1) {
                    more = 1;
                }
                result = more ? 1 : 3;
            }
            fn_801664A4_sync(owner);
        }
    }
    return result;
}

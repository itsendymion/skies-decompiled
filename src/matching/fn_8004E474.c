typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} BattleExpandingRingTaskVec3;

typedef struct BattleExpandingRingTaskOwner {
    u8 pad_00[0x06];
    s16 flags_06;
    u8 pad_08[0x08];
    s16 start_10;
    u8 pad_12[0x02];
    s32 value_14;
    f32 rate_18;
} BattleExpandingRingTaskOwner;

typedef struct BattleExpandingRingTaskRecord {
    u8 kind_00;
    u8 pad_01[0x59];
    u8 kind_5A;
    u8 pad_5B[0x91];
    s32 flags_EC;
} BattleExpandingRingTaskRecord;

typedef struct BattleExpandingRingTaskPayload {
    u16 frame_00;
    u8 pad_02[0x02];
    struct BattleExpandingRingTaskNode *object_04;
    s8 kinds_08[14];
    s16 x_16;
    s16 y_18;
    u8 pad_1A[0x02];
    BattleExpandingRingTaskVec3 probe_1C;
    f32 radius_28;
    BattleExpandingRingTaskOwner *owner_2C;
    u8 pad_30[0x1C];
    BattleExpandingRingTaskRecord *record_4C;
} BattleExpandingRingTaskPayload;

typedef struct BattleExpandingRingTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleExpandingRingTaskPayload *payload_24;
} BattleExpandingRingTaskNode;

typedef struct {
    u8 pad_00[0x1C4];
    s32 pending_1C4;
    u8 pad_1C8[0x04];
    u32 flags_1CC;
} BattleExpandingRingTaskGlobals;

extern BattleExpandingRingTaskGlobals battle_state;
extern BattleExpandingRingTaskNode *battle_character_tasks[12];
extern BattleExpandingRingTaskVec3 battle_ring_origin;
extern f32 lbl_80348708;

extern void battle_actor_effective_mode(BattleExpandingRingTaskNode *node, s16 *x, s16 *y);
extern s32 battle_point_xz_within_67_5(BattleExpandingRingTaskVec3 *probe);
extern s32 battle_characters_on_opposite_sides(u8 kind, BattleExpandingRingTaskNode *node);
extern f32 battle_distance_3d(BattleExpandingRingTaskVec3 *origin, BattleExpandingRingTaskVec3 *position);
extern void battle_object_prepare_update(BattleExpandingRingTaskNode *node, s32 x, s32 y, s32 flag);
extern void battle_character_finish_history_entry(BattleExpandingRingTaskRecord *record);

void battle_expanding_ring_task(BattleExpandingRingTaskNode *node)
{
    BattleExpandingRingTaskPayload *payload;
    BattleExpandingRingTaskRecord *record;
    BattleExpandingRingTaskVec3 origin;
    s16 i;
    s8 kind;
    s16 j;

    payload = node->payload_24;
    record = payload->object_04->payload_24->record_4C;

    switch (node->state_19) {
    case 0:
        record->flags_EC |= 0x80000;
        record->flags_EC |= 0x40000;
        battle_actor_effective_mode(payload->object_04, &payload->x_16, &payload->y_18);
        for (i = 0; i < 14; i++) {
            payload->kinds_08[i] = -1;
        }
        node->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->frame_00 < payload->owner_2C->start_10) {
            break;
        }
        if (payload->owner_2C->rate_18 == lbl_80348708) {
            payload->radius_28 = 202.5f;
        }
        node->state_19 = 2;
        /* fall through */
    case 2:
        payload->radius_28 += payload->owner_2C->rate_18;
        payload->probe_1C.x = payload->radius_28;
        if (battle_point_xz_within_67_5(&payload->probe_1C) == 0) {
            payload->radius_28 *= 1.5f;
            node->state_19 = 250;
        }
        for (i = 0; i < 12; i++) {
            BattleExpandingRingTaskNode *other = battle_character_tasks[i];
            if (other != 0) {
                BattleExpandingRingTaskRecord *target;
                origin = battle_ring_origin;
                target = other->payload_24->record_4C;
                if (battle_characters_on_opposite_sides(target->kind_00, payload->object_04) != 0) {
                    if (battle_distance_3d(&origin, &other->payload_24->probe_1C) < payload->radius_28) {
                        for (j = 0; j < 12; j++) {
                            kind = payload->kinds_08[j];
                            if (kind < 0) {
                                payload->kinds_08[j] = target->kind_00;
                                record->kind_5A = target->kind_00;
                                record->flags_EC |= 0x80;
                                battle_object_prepare_update(payload->object_04, payload->x_16, payload->y_18, payload->owner_2C->value_14 >= 0);
                                record->flags_EC &= ~0x80;
                                break;
                            }
                            if (kind == (s8)target->kind_00) {
                                break;
                            }
                        }
                    }
                }
            }
        }
        break;
    case 3:
        if (battle_state.flags_1CC & 0x20) {
            node->state_19 = 1;
            payload->frame_00 = payload->owner_2C->start_10;
        }
        break;
    case 250:
        battle_character_finish_history_entry(record);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->frame_00++;
    if (payload->owner_2C->flags_06 & 0x2000) {
        switch (node->state_19) {
        case 1:
            break;
        default:
            battle_state.flags_1CC |= 0x10;
            break;
        }
        if ((battle_state.flags_1CC & 0x80) && !(battle_state.flags_1CC & 0x20)) {
            switch (node->state_19) {
            case 1:
                node->state_19 = 3;
                break;
            }
        }
    }
}

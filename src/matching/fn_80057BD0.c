typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCommandHoldAtAttachmentTaskVec3 {
    float x;
    float y;
    float z;
} BattleCommandHoldAtAttachmentTaskVec3;

typedef struct BattleCommandHoldAtAttachmentTaskResource {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x108];
    void *handle_1FC;
} BattleCommandHoldAtAttachmentTaskResource;

typedef struct BattleCommandHoldAtAttachmentTaskMiddle {
    u8 pad_00[0x1C];
    BattleCommandHoldAtAttachmentTaskVec3 vector_1C;
    u32 words_28[3];
    u8 pad_34[0x18];
    BattleCommandHoldAtAttachmentTaskResource *resource_4C;
} BattleCommandHoldAtAttachmentTaskMiddle;

typedef struct BattleCommandHoldAtAttachmentTaskObject {
    u8 pad_00[0x24];
    BattleCommandHoldAtAttachmentTaskMiddle *middle_24;
} BattleCommandHoldAtAttachmentTaskObject;

typedef struct BattleCommandHoldAtAttachmentTaskConfig {
    u8 pad_00[0x10];
    u32 flags_10;
    u8 pad_14[0x04];
    s16 first_18;
    s16 second_1A;
    s16 callback_1C;
} BattleCommandHoldAtAttachmentTaskConfig;

typedef struct BattleCommandHoldAtAttachmentTaskPayload {
    s16 count_00;
    u8 pad_02[0x02];
    BattleCommandHoldAtAttachmentTaskObject *object_04;
    void *handle_08;
    BattleCommandHoldAtAttachmentTaskVec3 vector_0C;
    u32 words_18[3];
    BattleCommandHoldAtAttachmentTaskConfig *config_24;
    int ready_28;
} BattleCommandHoldAtAttachmentTaskPayload;

typedef struct BattleCommandHoldAtAttachmentTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleCommandHoldAtAttachmentTaskPayload *payload_24;
} BattleCommandHoldAtAttachmentTaskTask;

typedef struct BattleCommandHoldAtAttachmentTaskGlobals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleCommandHoldAtAttachmentTaskGlobals;

typedef struct BattleCommandHoldAtAttachmentTaskGlobalInner {
    u8 pad_00[0x3C];
    u32 flags_3C;
} BattleCommandHoldAtAttachmentTaskGlobalInner;

typedef struct BattleCommandHoldAtAttachmentTaskGlobalRoot {
    u8 pad_00[0x24];
    BattleCommandHoldAtAttachmentTaskGlobalInner *inner_24;
} BattleCommandHoldAtAttachmentTaskGlobalRoot;

extern BattleCommandHoldAtAttachmentTaskGlobals battle_state;
extern BattleCommandHoldAtAttachmentTaskGlobalRoot *battle_debug_root;
extern u32 battle_attachment_hold_initial[3];

extern BattleCommandHoldAtAttachmentTaskObject *battle_character_resolve_partner(BattleCommandHoldAtAttachmentTaskObject *object);
extern void battle_effect_attachment_matrix_free(u32 flags, BattleCommandHoldAtAttachmentTaskObject *object, u32 index,
                        void **handle);
extern void battle_effect_attachment_matrix_create(u32 flags, BattleCommandHoldAtAttachmentTaskObject *object, u32 index,
                        void **handle);
extern void battle_vector_copy_words(u32 *source, u32 *destination);
extern void battle_point_transform_optional(void *source, void *destination, void *handle);
extern void battle_vector_copy(BattleCommandHoldAtAttachmentTaskVec3 *source, BattleCommandHoldAtAttachmentTaskVec3 *destination);
extern void battle_command_task_abort_check(BattleCommandHoldAtAttachmentTaskConfig *config, u8 *state);

void battle_command_hold_at_attachment_task(BattleCommandHoldAtAttachmentTaskTask *task) {
    BattleCommandHoldAtAttachmentTaskPayload *payload = task->payload_24;
    BattleCommandHoldAtAttachmentTaskObject *object = battle_character_resolve_partner(payload->object_04);
    BattleCommandHoldAtAttachmentTaskResource *resource = object->middle_24->resource_4C;

    switch (task->state_19) {
    case 0:
        battle_effect_attachment_matrix_create(payload->config_24->flags_10, payload->object_04,
                    payload->config_24->callback_1C, &payload->handle_08);
        task->state_19 = 1;
        break;
    case 1:
        if (payload->count_00 >= payload->config_24->first_18) {
            if ((resource->flags_F0 & 0x40000000) == 0) {
                battle_vector_copy(&object->middle_24->vector_1C, &payload->vector_0C);
                battle_vector_copy_words(object->middle_24->words_28, payload->words_18);
                {
                    u32 flags = resource->flags_F0;
                    flags |= 0x40000000;
                    resource->flags_F0 = flags;
                }
                payload->ready_28 = 1;
            } else {
                payload->ready_28 = 0;
            }
            resource->handle_1FC = payload->handle_08;
            task->state_19 = 2;
        } else {
            goto common;
        }
    case 2:
        if (payload->count_00 >= payload->config_24->second_1A) {
            if (payload->ready_28 != 0) {
                battle_vector_copy(&payload->vector_0C, &payload->object_04->middle_24->vector_1C);
                battle_vector_copy_words(payload->words_18, payload->object_04->middle_24->words_28);
                resource->flags_F0 &= ~0x40000000u;
            }
            resource->handle_1FC = 0;
            task->state_19 = 0xFA;
        }
        if (battle_debug_root != 0 &&
            (battle_debug_root->inner_24->flags_3C & 0x40) != 0 &&
            payload->handle_08 != 0) {
            u32 output[3];
            u32 initial[3];

            initial[0] = battle_attachment_hold_initial[0];
            initial[1] = battle_attachment_hold_initial[1];
            initial[2] = battle_attachment_hold_initial[2];
            battle_point_transform_optional(output, initial, payload->handle_08);
        }
    default:
        break;
    case 0xF9:
    case 0xFA:
        battle_effect_attachment_matrix_free(payload->config_24->flags_10, payload->object_04,
                    payload->config_24->callback_1C, &payload->handle_08);
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    }

common:
    payload->count_00++;
    battle_command_task_abort_check(payload->config_24, &task->state_19);
}

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed short s16;

typedef struct BattleFourPointQuadTaskOwner BattleFourPointQuadTaskOwner;
typedef struct BattleFourPointQuadTaskItem BattleFourPointQuadTaskItem;
typedef struct BattleFourPointQuadTaskPayload BattleFourPointQuadTaskPayload;
typedef struct BattleFourPointQuadTaskNode BattleFourPointQuadTaskNode;

typedef struct {
    float x;
    float y;
    float z;
} BattleFourPointQuadTaskVec3;

struct BattleFourPointQuadTaskOwner {
    u8 pad_00[0x08];
    void *resource_08;
    u8 pad_0C[0x04];
    u32 flags_10;
    s16 value_14;
    s16 value_16;
    s16 value_18;
    s16 value_1A;
    s16 value_1C;
    s16 value_1E;
    u8 pad_20[0x0C];
    float value_2C;
    float value_30;
    float value_34;
    s16 value_38;
    s16 value_3A;
    u8 pad_3C[0x40];
    s16 value_7C;
    s16 value_7E;
};

struct BattleFourPointQuadTaskItem {
    s16 frame;
    s16 count;
    s16 value_04;
    u8 pad_06[0x02];
    void *context_08;
    float progress;
    s16 values_10[8];
    BattleFourPointQuadTaskVec3 vectors_20[4];
    BattleFourPointQuadTaskOwner *owner_50;
};

struct BattleFourPointQuadTaskPayload {
    u8 pad_00[0x08];
    void *context_08;
    u8 pad_0C[0x28];
    BattleFourPointQuadTaskVec3 vector_34;
    u8 pad_40[0x0C];
    BattleFourPointQuadTaskItem *item_4C;
    void *resource_50;
    int marker_54;
};

struct BattleFourPointQuadTaskNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleFourPointQuadTaskPayload *payload_24;
};

typedef struct {
    u8 pad_00[0x1C4];
    int pending_1C4;
} BattleFourPointQuadTaskGlobals;

extern BattleFourPointQuadTaskGlobals battle_state;
extern float lbl_80348698;
extern float lbl_8034869C;
extern float lbl_803486A0;
extern double lbl_803486A8;

extern void battle_mld_add_reference(void *resource);
extern void battle_mld_file_id_release(void *resource);
extern void battle_preset_copy_eight(s16 *destination, s16 preset_index);
extern void battle_vector_copy(void *source, void *destination);
extern void battle_object_local_to_world(void *input, void *output, void *object);
extern void draw_context_init_default(void *context);
extern int draw_context_push(void *context);
extern int draw_context_pop(int value);
extern void battle_draw_faded_quad(void *owner, void *vector, void *context,
                        void *colors, float progress, void *values);
extern void arena_free_list0_clone(void *resource);
extern void battle_command_task_abort_check(void *resource, u8 *state);

void battle_four_point_quad_task(BattleFourPointQuadTaskNode *node)
{
    BattleFourPointQuadTaskPayload *payload = node->payload_24;
    BattleFourPointQuadTaskItem *item = payload->item_4C;
    s16 index;

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(item->owner_50->resource_08);
        node->state_19 = 1;
        node->payload_24->resource_50 = item->owner_50->resource_08;
        node->payload_24->marker_54 = -1;
        /* fall through */
    case 1:
        if (item->frame < item->owner_50->value_14) {
            goto advance;
        }
        if (item->frame >= item->owner_50->value_18) {
            if (item->owner_50->value_1A != 0) {
                item->progress = lbl_80348698 +
                                 (lbl_8034869C /
                                  (float)item->owner_50->value_1A);
            } else {
                item->progress = lbl_80348698;
            }
        } else {
            item->progress = lbl_80348698;
        }

        battle_preset_copy_eight(item->values_10, 0);
        battle_vector_copy((void *)((u8 *)item->owner_50 + 0x20),
                    (void *)((u8 *)payload + 0x34));

        item->value_04 = item->owner_50->value_3A;
        switch ((int)(item->owner_50->flags_10 & 0xF)) {
        case 1:
            for (index = 0; index < 4; index++) {
                battle_vector_copy((void *)((u8 *)item->owner_50 +
                                    0x3C + index * 0x0C),
                            (void *)((u8 *)item + 0x20 + index * 0x0C));
            }
            break;
        default:
            for (index = 0; index < 4; index++) {
                battle_object_local_to_world((void *)((u8 *)item->owner_50 +
                                    0x3C + index * 0x0C),
                            (void *)((u8 *)item + 0x20 + index * 0x0C),
                            item->context_08);
            }
            break;
        }
        node->state_19 = 3;
        /* fall through */
    case 3:
        if (item->frame >= item->owner_50->value_18 &&
            item->progress < 0.0f &&
            item->frame < item->owner_50->value_16) {
            item->progress += 1.0f /
                              (float)item->owner_50->value_1A;
            if (item->progress > 0.0f) {
                item->progress = 0.0f;
            }
        }

        if (item->frame >= item->owner_50->value_16 &&
            item->owner_50->value_14 < item->owner_50->value_16 &&
            (item->owner_50->flags_10 & 0x10000) == 0) {
            if (item->owner_50->value_1C != 0) {
                item->progress -= 1.0f /
                                  (float)item->owner_50->value_1C;
                if (item->progress <= -1.0f) {
                    item->progress = -1.0f;
                    node->state_19 = 250;
                }
            } else {
                node->state_19 = 250;
            }
        }

        if (item->value_04 > 0 &&
            item->frame >= item->owner_50->value_38) {
            payload->vector_34.x += item->owner_50->value_2C;
            payload->vector_34.y += item->owner_50->value_30;
            payload->vector_34.z += item->owner_50->value_34;
            item->value_04--;
        }

        if (item->owner_50->value_7C != 0 ||
            item->owner_50->value_7E != 0) {
            item->values_10[0] += item->owner_50->value_7C;
            item->values_10[1] += item->owner_50->value_7E;
            item->values_10[2] += item->owner_50->value_7C;
            item->values_10[3] += item->owner_50->value_7E;
            item->values_10[4] += item->owner_50->value_7C;
            item->values_10[5] += item->owner_50->value_7E;
            item->values_10[6] += item->owner_50->value_7C;
            item->values_10[7] += item->owner_50->value_7E;
        }

        {
            struct {
                u32 words[10];
            } context;

            draw_context_init_default(&context);
            if ((item->owner_50->flags_10 & 0x20000000) != 0) {
                context.words[7] = 8;
                context.words[8] = 10;
            }
            if (draw_context_push(&context) != 0) {
                battle_draw_faded_quad(item->owner_50,
                            (void *)((u8 *)payload + 0x34),
                            payload->context_08,
                            (void *)((u8 *)item + 0x10),
                            item->progress,
                            (void *)((u8 *)item + 0x20));
                draw_context_pop(0);
            }
        }
        item->count++;
        break;
    case 249:
    case 250:
        battle_mld_file_id_release(item->owner_50->resource_08);
        arena_free_list0_clone(item);
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

advance:
    item->frame++;
    battle_command_task_abort_check(item->owner_50, &node->state_19);
}

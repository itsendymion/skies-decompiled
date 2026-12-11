typedef signed char s8;
typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct PutmodelExWaitTriggerNode {
    u8 pad_00[0x34];
    struct PutmodelExWaitTriggerNode *next_34;
} PutmodelExWaitTriggerNode;

typedef struct PutmodelExWaitTriggerChild {
    u8 pad_000[0x1FA];
    u8 ready_1FA;
    s8 active_1FB;
    u8 pad_1FC[0x3E];
    u16 flags_23A;
    u8 pad_23C[0x20];
    void *resource_25C;
    PutmodelExWaitTriggerNode *list_260;
} PutmodelExWaitTriggerChild;

typedef struct PutmodelExWaitTriggerObject {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    PutmodelExWaitTriggerChild *child_24;
} PutmodelExWaitTriggerObject;

typedef struct PutmodelExWaitTriggerGlobal {
    s32 previous_route_id_00;
    s32 route_id_04;
    u8 route_letter_08;
    u8 pad_09[0xB];
} PutmodelExWaitTriggerGlobal;

extern PutmodelExWaitTriggerGlobal party_route;

extern void texcoord_table_free(void *resource);
extern void arena_free_list0(void *resource);
extern s32 script_actor_step(PutmodelExWaitTriggerChild *child);
extern s32 actor_poll_sync_record(PutmodelExWaitTriggerChild *child);

void putmodel_ex_wait_trigger(PutmodelExWaitTriggerObject *object, PutmodelExWaitTriggerChild *child) {
    PutmodelExWaitTriggerNode *node;
    s32 busy;

    if (child->active_1FB != 0) {
        if (child->resource_25C != 0) {
            texcoord_table_free(child->resource_25C);
            child->resource_25C = 0;
        }
        node = child->list_260;
        if (node != 0) {
            while (node != 0) {
                PutmodelExWaitTriggerNode *next;

                next = node->next_34;
                if (node != 0) {
                    arena_free_list0(node);
                }
                node = next;
            }
            child->list_260 = 0;
        }
        child->active_1FB = 0;
    }

    busy = 0;
    if (party_route.route_id_04 >= 500 && party_route.route_id_04 < 600) {
        busy = 1;
    }
    if ((u32)(-busy | busy) >> 31) {
        return;
    }
    if (script_actor_step(child) != 0 && (child->flags_23A & 4) != 0 && actor_poll_sync_record(child) == 1) {
        object->child_24->ready_1FA = 1;
        object->state_19 = 2;
    }
}

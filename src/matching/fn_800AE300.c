typedef signed int s32;
typedef unsigned char u8;
typedef float f32;

typedef struct RadialMeshSpreadTaskOwner {
    char pad_00[0x18];
    u8 flags_18;
    char pad_19[0x0B];
    void *object_24;
} RadialMeshSpreadTaskOwner;

typedef struct RadialMeshSpreadTaskPayload {
    RadialMeshSpreadTaskOwner *owner_00;
    s32 first_04;
    s32 countdown_08;
    s32 list_0C[0x25];
    s32 count_A0;
    s32 pad_A4;
    s32 arg_A8;
    s32 arg_AC;
} RadialMeshSpreadTaskPayload;

typedef struct RadialMeshSpreadTaskTask {
    char pad_00[0x08];
    RadialMeshSpreadTaskOwner *parent_08;
    char pad_0C[0x0C];
    u8 flags_18;
    u8 state_19;
    char pad_1A[0x0A];
    RadialMeshSpreadTaskPayload *payload_24;
} RadialMeshSpreadTaskTask;

extern const f32 lbl_80348E70;
extern const f32 lbl_80348E74;

extern void radial_mesh_node_start_change(void *object, s32 id, s32 arg2, s32 arg3, f32 value);
extern void hex_cell_number(s32 id, s32 *results);

static inline s32 fn_800AE300_contains(RadialMeshSpreadTaskPayload *payload, s32 value)
{
    s32 n = payload->count_A0;

    do {
        n--;
        if (n < 0) {
            return 0;
        }
    } while (value != payload->list_0C[n]);
    return 1;
}

void radial_mesh_spread_task(RadialMeshSpreadTaskTask *task)
{
    RadialMeshSpreadTaskOwner *parent = task->parent_08;
    RadialMeshSpreadTaskPayload *payload = task->payload_24;
    RadialMeshSpreadTaskOwner *owner;
    s32 k;
    s32 j;
    s32 count;
    s32 results[6];

    if ((parent->flags_18 & 0x40) || ((owner = payload->owner_00)->flags_18 & 0x40)) {
        task->flags_18 |= 0x40;
        return;
    }

    switch (task->state_19) {
    case 0:
        radial_mesh_node_start_change(owner->object_24, payload->first_04, payload->arg_A8, payload->arg_AC, lbl_80348E70);
        payload->list_0C[payload->count_A0++] = payload->first_04;
        task->state_19++;
        break;
    case 1:
        count = payload->count_A0;
        for (k = 0; k < count; k++) {
            hex_cell_number(payload->list_0C[k], results);
            for (j = 0; j < 6; j++) {
                if (!fn_800AE300_contains(payload, results[j])) {
                    radial_mesh_node_start_change(payload->owner_00->object_24, results[j], payload->arg_A8, payload->arg_AC, lbl_80348E74 * (f32)payload->countdown_08);
                    payload->list_0C[payload->count_A0++] = results[j];
                }
            }
        }
        task->state_19++;
        break;
    case 2:
        payload->countdown_08--;
        if (payload->countdown_08 != 0) {
            task->state_19 = 1;
        } else {
            task->flags_18 |= 0x40;
        }
        break;
    }
}

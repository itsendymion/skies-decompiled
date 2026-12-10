typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80057BD0Vec3 {
    float x;
    float y;
    float z;
} Fn80057BD0Vec3;

typedef struct Fn80057BD0Resource {
    u8 pad_00[0xF0];
    u32 flags_F0;
    u8 pad_F4[0x108];
    void *handle_1FC;
} Fn80057BD0Resource;

typedef struct Fn80057BD0Middle {
    u8 pad_00[0x1C];
    Fn80057BD0Vec3 vector_1C;
    u32 words_28[3];
    u8 pad_34[0x18];
    Fn80057BD0Resource *resource_4C;
} Fn80057BD0Middle;

typedef struct Fn80057BD0Object {
    u8 pad_00[0x24];
    Fn80057BD0Middle *middle_24;
} Fn80057BD0Object;

typedef struct Fn80057BD0Config {
    u8 pad_00[0x10];
    u32 flags_10;
    u8 pad_14[0x04];
    s16 first_18;
    s16 second_1A;
    s16 callback_1C;
} Fn80057BD0Config;

typedef struct Fn80057BD0Payload {
    s16 count_00;
    u8 pad_02[0x02];
    Fn80057BD0Object *object_04;
    void *handle_08;
    Fn80057BD0Vec3 vector_0C;
    u32 words_18[3];
    Fn80057BD0Config *config_24;
    int ready_28;
} Fn80057BD0Payload;

typedef struct Fn80057BD0Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn80057BD0Payload *payload_24;
} Fn80057BD0Task;

typedef struct Fn80057BD0Globals {
    u8 pad_00[0x1C4];
    int pending_1C4;
} Fn80057BD0Globals;

typedef struct Fn80057BD0GlobalInner {
    u8 pad_00[0x3C];
    u32 flags_3C;
} Fn80057BD0GlobalInner;

typedef struct Fn80057BD0GlobalRoot {
    u8 pad_00[0x24];
    Fn80057BD0GlobalInner *inner_24;
} Fn80057BD0GlobalRoot;

extern Fn80057BD0Globals battle_state;
extern Fn80057BD0GlobalRoot *lbl_80347394;
extern u32 battle_attachment_hold_initial[3];

extern Fn80057BD0Object *battle_character_resolve_partner(Fn80057BD0Object *object);
extern void battle_effect_attachment_matrix_free(u32 flags, Fn80057BD0Object *object, u32 index,
                        void **handle);
extern void battle_effect_attachment_matrix_create(u32 flags, Fn80057BD0Object *object, u32 index,
                        void **handle);
extern void battle_vector_copy_words(u32 *source, u32 *destination);
extern void battle_point_transform_optional(void *source, void *destination, void *handle);
extern void battle_vector_copy(Fn80057BD0Vec3 *source, Fn80057BD0Vec3 *destination);
extern void battle_command_task_abort_check(Fn80057BD0Config *config, u8 *state);

void battle_command_hold_at_attachment_task(Fn80057BD0Task *task) {
    Fn80057BD0Payload *payload = task->payload_24;
    Fn80057BD0Object *object = battle_character_resolve_partner(payload->object_04);
    Fn80057BD0Resource *resource = object->middle_24->resource_4C;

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
        if (lbl_80347394 != 0 &&
            (lbl_80347394->inner_24->flags_3C & 0x40) != 0 &&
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

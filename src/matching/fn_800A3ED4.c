typedef int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef float f32;

typedef struct EffectActorTaskCreateList {
    s32 count_00;
    char pad_04[0x1C - 0x04];
    unsigned int field_1C;
    unsigned int field_20;
} EffectActorTaskCreateList;

typedef struct EffectActorTaskCreateTable {
    unsigned int count_00;
    s32 field_04;
    s32 field_08;
} EffectActorTaskCreateTable;

typedef struct EffectActorTaskCreateInput {
    char pad_00[0x04];
    s32 id_04;
    char pad_08[0x10 - 0x08];
    EffectActorTaskCreateList *list_10;
    char pad_14[0x1C - 0x14];
    EffectActorTaskCreateTable *table_1C;
    char pad_20[0x38 - 0x20];
    void *task_38;
    char pad_3C[0x44 - 0x3C];
    f32 x_44;
    f32 y_48;
    f32 z_4C;
    f32 field_50;
    f32 field_54;
    f32 field_58;
    f32 field_5C;
    f32 field_60;
    f32 field_64;
} EffectActorTaskCreateInput;

typedef struct EffectActorTaskCreatePayload {
    u16 id_00;
    char pad_02[0x2C - 0x02];
    s32 mode_2C;
    s32 unk_30;
    s32 unk_34;
    f32 x_38;
    f32 y_3C;
    f32 z_40;
    s32 field_44;
    s32 field_48;
    s32 field_4C;
    f32 field_50;
    f32 field_54;
    f32 field_58;
    char pad_5C[0xE4 - 0x5C];
    void *field_E4;
    s32 table_0_E8;
    s32 table_1_EC;
    char pad_F0[0x100 - 0xF0];
    void *backref_100;
    char pad_104[0x16E - 0x104];
    u16 field_16E;
    char pad_170[0x178 - 0x170];
    u16 arg_178;
    u16 id_17A;
    char pad_17C[0x190 - 0x17C];
    f32 frame_190;
    char pad_194[0x1A8 - 0x194];
    f32 speed_1A8;
    char pad_1AC[0x1C8 - 0x1AC];
    EffectActorTaskCreateInput *input_1C8;
} EffectActorTaskCreatePayload;

typedef struct EffectActorTaskCreateTask {
    char pad_00[0x18];
    u8 flags_18;
    char pad_19[0x24 - 0x19];
    EffectActorTaskCreatePayload *payload_24;
    char pad_28[0x40 - 0x28];
    EffectActorTaskCreatePayload payload_40;
} EffectActorTaskCreateTask;

extern f32 lbl_80348DD0;
extern f32 lbl_80348DD4;
extern f32 lbl_80348DD8;

extern EffectActorTaskCreateTask *task_create_payload_after_parent(void *allocator, void *kind, s32 size);
extern void *field_record_model_textures(void **out, EffectActorTaskCreateInput *input, s32 index);

/* Creates a 0x270-byte effect task (callback `kind`) and initialises its
 * inline payload from `input`: position, angles in 16-bit units, id and
 * resource tables. Hangs if the allocation fails. */
EffectActorTaskCreateTask *effect_actor_task_create(void *allocator, void *kind, u16 arg2, EffectActorTaskCreateInput *input) {
    EffectActorTaskCreateTask *task;
    EffectActorTaskCreatePayload *payload;
    EffectActorTaskCreateList *list;
    f32 speed;
    f32 scale;
    f32 frame;
    f32 x;
    f32 y;
    f32 z;
    unsigned int utemp;
    s32 temp;

    task = task_create_payload_after_parent(allocator, kind, 0x270);
    if (task == 0) {
        while (1) {
        }
    }

    task->flags_18 |= 1;
    frame = lbl_80348DD0;
    task->payload_24 = &task->payload_40;
    speed = lbl_80348DD4;
    payload = task->payload_24;
    scale = lbl_80348DD8;

    payload->unk_30 = 8;
    payload->unk_34 = 6;
    payload->mode_2C = 1;
    payload->frame_190 = frame;
    payload->speed_1A8 = speed;
    payload->input_1C8 = input;
    input->task_38 = task;
    payload->arg_178 = arg2;
    payload->id_17A = input->id_04;
    payload->id_00 = input->id_04;
    x = input->x_44;
    y = input->y_48;
    z = input->z_4C;
    payload->z_40 = z;
    payload->y_3C = y;
    payload->x_38 = x;
    temp = (s32)(scale * input->field_50);
    payload->field_44 = temp;
    temp = (s32)(scale * input->field_54);
    payload->field_48 = temp;
    temp = (s32)(scale * input->field_58);
    payload->field_4C = temp;
    x = input->field_5C;
    y = input->field_60;
    z = input->field_64;
    payload->field_58 = z;
    payload->field_54 = y;
    payload->field_50 = x;

    list = input->list_10;
    /* Optional list: entry 7 (+0x1C) nonzero clears mode +0x2C; entry 8 (+0x20)
     * goes to +0x16E. */
    if (list != 0) {
        if (list->count_00 > 6) {
            utemp = list->field_1C;
        } else {
            utemp = 0;
        }
        if (utemp != 0) {
            payload->mode_2C = 0;
        }

        if (list->count_00 > 7) {
            utemp = list->field_20;
        } else {
            utemp = 0;
        }
        payload->field_16E = utemp;
    }

    payload->field_E4 = 0;
    payload->backref_100 = 0;
    if (input != 0) {
        payload->field_E4 = field_record_model_textures(&payload->backref_100, input, 0);
        if (input->table_1C->count_00 != 0) {
            payload->table_0_E8 = input->table_1C->field_04;
            if (input->table_1C->count_00 > 1) {
                payload->table_1_EC = input->table_1C->field_08;
            }
        }
    }

    return task;
}

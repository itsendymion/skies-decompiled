typedef unsigned char u8;
typedef short s16;
typedef int s32;
typedef unsigned int u32;
typedef float f32;

typedef struct Vec {
    f32 x, y, z;
} Vec;

typedef struct Angles {
    s32 x, y, z;
} Angles;

typedef struct Config {
    u8 pad0[0x18];
    s16 start;
    s16 end;
    Vec base;
    s16 ids[2];
    Vec points[2];
    s16 mode;
    u8 pad46[2];
    f32 scale;
    Vec offset;
    u8 pad58[0x14];
    u8 records[1];
} Config;

typedef struct Entity {
    u8 id;
    u8 pad1[0x4F];
    u32 flags;
    u8 pad54[0x98];
    u32 flagsEC;
    u8 padF0[0x174];
    f32 scale;
    Vec vector;
    Vec base;
    Angles angles;
    u8 mode;
    u8 pad28D[3];
    void *records;
} Entity;

typedef struct OwnerData {
    void *model;
    u8 pad4[0x10];
    s16 count;
    u8 pad16[0x16];
    s32 angle;
    u8 pad30[0x1C];
    Entity *entity;
} OwnerData;

typedef struct Owner {
    u8 pad0[0x24];
    OwnerData *data;
} Owner;

typedef struct Data {
    s16 frame;
    u8 pad2[2];
    f32 scale;
    Owner *owner;
    void *handles[2];
    u8 id;
    u8 pad15[3];
    Angles angles;
    Vec vector;
    s16 mode;
    u8 pad32[2];
    void *records;
    Config *config;
} Data;

typedef struct Task {
    u8 pad0[0x18];
    u8 flags;
    u8 state;
    u8 pad1A[0xA];
    Data *data;
} Task;

typedef struct Globals {
    u8 pad_000[0x1C4];
    s32 pending_1C4;
} Globals;

extern Globals battle_state;
extern const f32 lbl_8034886C;
extern const f32 lbl_80348880;

extern void battle_effect_attachment_matrix_create(u32 kind, Owner *owner, u32 id, void **handle);
extern void battle_effect_attachment_matrix_free(u32 kind, Owner *owner, u32 id, void **handle);
extern void battle_vector_copy(const Vec *source, Vec *destination);
extern void battle_vector_add(const Vec *source, Vec *destination);
extern void battle_point_transform_optional(const Vec *source, Vec *destination, void *handle);
extern void direction_angles_from_a_to_b(Angles *angles, const Vec *from, const Vec *to);
extern void ninja_records_allocate_from_object(void *model, void **records);
extern void ninja_records_apply_selection_bitset(void *model, void *records, s16 count, void *source, s16 size);
extern void arena_free_list0_clone(void *records);
extern s32 battle_command_task_abort_check(Config *config, u8 *state);

void battle_command_set_pose_task(Task *task)
{
    Data *d = task->data;
    Entity *e = d->owner->data->entity;
    /* Matching-only storage: retail's frame is 0x50
     * (stmw r25 at +0x34) but only the two points at +0x08/+0x14 are used.  The
     * locals block must be 29..44 bytes and CW drops unused locals that are not
     * address-taken, so the address-taken array carries the reservation.
     * Element 2 is never accessed. */
    Vec points[3];
    s16 i;

    if ((e->flagsEC & 0x400000) && !(e->flags & 0x80000)) {
        task->state = 250;
    }

    switch (task->state) {
    case 0:
        d->id = e->id;
        switch (d->config->mode) {
        case 0:
        case 1:
            for (i = 0; i < 2; i++) {
                if (d->config->ids[i]) {
                    battle_effect_attachment_matrix_create(2, d->owner, d->config->ids[i], &d->handles[i]);
                }
            }
            break;
        }
        d->scale = d->config->scale;
        e->scale = d->config->scale;
        d->scale = d->config->scale;
        battle_vector_copy(&d->config->base, &e->base);
        ninja_records_allocate_from_object(d->owner->data->model, &d->records);
        e->records = d->records;
        ninja_records_apply_selection_bitset(d->owner->data->model, d->records, d->owner->data->count, d->config->records, 0x1E0);
        task->state = 1;
        break;
    case 1:
        if (d->frame < d->config->start) {
            break;
        }
        e->mode = d->config->mode;
        d->mode = d->config->mode;
        switch (e->mode) {
        case 0:
        case 1:
            for (i = 0; i < 2; i++) {
                if (d->handles[i]) {
                    battle_point_transform_optional(&d->config->points[i], &points[i], d->handles[i]);
                } else {
                    battle_vector_copy(&d->config->points[i], &points[i]);
                }
                points[i].y = d->config->points[0].y;
            }
            direction_angles_from_a_to_b(&d->angles, &points[0], &points[1]);
            d->angles.y -= d->owner->data->angle;
            switch (e->mode) {
            case 0:
                d->angles.z = 0x4000;
                break;
            default:
                d->angles.z = -0x4000;
                break;
            }
            d->vector.x = lbl_8034886C;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_80348880;
            break;
        case 3:
            d->angles.x = 0x4000;
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_8034886C;
            break;
        case 4:
            d->angles.x = -0x4000;
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_8034886C;
            break;
        case 2:
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_8034886C;
            d->vector.z = lbl_80348880;
            break;
        }
        battle_vector_add(&d->config->offset, &d->vector);
        task->state = 2;
    case 2:
        e->flags |= 0x04000000U;
        if (d->frame >= d->config->end && d->config->end > d->config->start) {
            task->state = 250;
        }
        if (d->config->scale != d->scale) {
            e->scale = d->config->scale;
            d->scale = d->config->scale;
        }
        if (e->mode != d->mode) {
            switch (e->mode) {
            case 0:
            case 1:
                for (i = 0; i < 2; i++) {
                    if (!d->handles[i]) {
                        if (d->config->ids[i]) {
                            battle_effect_attachment_matrix_create(2, d->owner, d->config->ids[i], &d->handles[i]);
                        }
                    }
                }
                break;
            }
            task->state = 1;
            d->mode = e->mode;
            return;
        }
        switch (e->mode) {
        case 0:
        case 1:
            d->vector.x = lbl_8034886C;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_80348880;
            break;
        case 3:
            d->angles.x = 0x4000;
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_8034886C;
            break;
        case 4:
            d->angles.x = -0x4000;
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_80348880;
            d->vector.z = lbl_8034886C;
            break;
        case 2:
            d->vector.x = lbl_80348880;
            d->vector.y = lbl_8034886C;
            d->vector.z = lbl_80348880;
            break;
        }
        battle_vector_add(&d->config->offset, &d->vector);
        battle_vector_copy(&d->vector, &e->vector);
        battle_vector_copy(&d->config->base, &e->base);
        e->angles.x = d->angles.x;
        e->angles.y = d->angles.y;
        e->angles.z = d->angles.z;
        d->mode = e->mode;
        break;
    case 249:
    case 250:
        for (i = 0; i < 2; i++) {
            if (d->handles[i]) {
                battle_effect_attachment_matrix_free(2, d->owner, d->config->ids[i], &d->handles[i]);
            }
        }
        if (d->records) {
            if (e->records == d->records) {
                e->records = 0;
            }
            arena_free_list0_clone(d->records);
        }
        e->flags &= ~0x04000000U;
        task->flags |= 0x40;
        battle_state.pending_1C4--;
        return;
    }
    d->frame++;
    battle_command_task_abort_check(d->config, &task->state);
}

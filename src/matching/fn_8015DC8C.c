typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef float f32;

typedef struct ActorMorphStepVec {
    f32 x;
    f32 y;
    f32 z;
} ActorMorphStepVec;

typedef struct ActorMorphStepEntry {
    s32 x;
    s32 y;
    s32 z;
} ActorMorphStepEntry;

typedef struct ActorMorphStepTable {
    ActorMorphStepEntry *entries_00;
} ActorMorphStepTable;

typedef struct ActorMorphStepModel {
    u8 pad_00[0x20];
    ActorMorphStepTable *table_20;
} ActorMorphStepModel;

typedef struct ActorMorphStepLink {
    u8 pad_00[0x2C];
    s32 *record_2C;
} ActorMorphStepLink;

typedef struct ActorMorphStepObject ActorMorphStepObject;

typedef struct ActorMorphStepMorph {
    u32 flags_00;
    void *argument_04;
    ActorMorphStepObject *target_08;
    u8 pad_0C[0x10];
    u16 state_1C;
    s16 index_1E;
    f32 speed_20;
    u8 pad_24[0x18];
    s32 angles_3C[3];
    u8 pad_48[0x18];
    s32 offsets_60[3];
    u8 pad_6C[8];
    ActorMorphStepEntry *entry_74;
    u8 pad_78[0x0C];
    ActorMorphStepLink *link_84;
    u8 pad_88[0x0C];
    s32 field_94;
    u8 pad_98[0x48];
    s32 field_E0;
    u8 pad_E4[0x48];
    s32 field_12C;
    u8 pad_130[0x1A4 - 0x130];
    u8 tail_1A4[0xBC];
    u8 pad_260[0x31C - 0x260];
    void (*callback_31C)(void *argument, ActorMorphStepObject *target);
} ActorMorphStepMorph;

struct ActorMorphStepObject {
    u8 pad_00[0x1C];
    f32 blend_1C;
    u8 pad_20[0x18];
    ActorMorphStepVec position_38;
    s32 rotation_44[3];
    ActorMorphStepVec scale_50;
    s32 pad_5C[3];
    s32 pad_68[3];
    u8 pad_74[0x74];
    s32 field_E8;
    s32 pad_EC;
    s32 field_F0;
    u8 pad_F4[0x1C];
    s32 target_110[3];
    u8 pad_11C[0x4C];
    s16 phase_168;
    u8 pad_16A[0x22];
    f32 field_18C;
    f32 rate_190;
    u8 pad_194[0x0C];
    f32 field_1A0;
    u8 pad_1A4[0x14];
    void *resource_1B8;
    void *render_1BC;
    u8 pad_1C0[8];
    ActorMorphStepModel *model_1C8;
    u8 pad_1CC[8];
    s32 field_1D4;
    ActorMorphStepMorph *morph_1D8;
};

extern s32 fade_toward_black;
extern ActorMorphStepObject *player_actor;
extern s32 player_script_held;

extern void actor_script_reset_finish(ActorMorphStepObject *target);
extern ActorMorphStepEntry *actor_chain_find_texture_name(ActorMorphStepObject *object, ActorMorphStepEntry *entries);
extern s32 rotation_max_difference_steps(s32 *rotation, s32 *target);
extern void angle_triple_set_steps(ActorMorphStepObject *target, s32 value);
extern s32 actor_step_angles_publish(f32 speed, ActorMorphStepObject *target);
extern s32 actor_angle_delta_unwind_step(ActorMorphStepObject *object, s32 axis);
extern void collision_sorted_node_insert(void *render);
extern void collision_list_unlink(void *render);
extern void arena_free_list0(void *resource);
extern void *words_clear_block(void *destination, s32 size);
extern void *memset(void *destination, int value, u32 size);

s32 actor_morph_step(ActorMorphStepObject *object)
{
    ActorMorphStepMorph *morph;
    ActorMorphStepObject *target;
    ActorMorphStepTable *table;
    ActorMorphStepEntry *entry;
    s32 *record;
    s32 value;
    s32 result;
    f32 x;
    f32 y;
    f32 z;

    morph = object->morph_1D8;
    target = morph->target_08;
    if (target == 0) {
        return 0;
    }
    actor_script_reset_finish(target);
    morph->field_12C = 0;
    morph->field_E0 = 0;
    morph->field_94 = 0;
    table = object->model_1C8->table_20;
    if (table != 0) {
        if (morph->index_1E == -1) {
            entry = morph->entry_74;
            if (entry != 0) {
                *entry = table->entries_00[0];
            }
        } else {
            entry = morph->entry_74;
            if (entry != 0) {
                *entry = table->entries_00[morph->index_1E];
            } else {
                morph->entry_74 = actor_chain_find_texture_name(object, table->entries_00);
                entry = morph->entry_74;
                if (entry != 0) {
                    *entry = object->model_1C8->table_20->entries_00[morph->index_1E];
                }
            }
        }
    }
    if ((morph->flags_00 & 4) != 0) {
        if (target->position_38.x == object->position_38.x &&
            target->position_38.y == object->position_38.y &&
            target->position_38.z == object->position_38.z) {
            switch (morph->state_1C) {
            case 0:
                memset(target->pad_68, 0, 0xC);
                memset(target->pad_5C, 0, 0xC);
                target->rotation_44[0] = (s16)target->rotation_44[0];
                target->rotation_44[1] = (s16)target->rotation_44[1];
                target->rotation_44[2] = (s16)target->rotation_44[2];
                target->target_110[0] = (s16)morph->angles_3C[0];
                target->target_110[1] = (s16)morph->angles_3C[1];
                target->target_110[2] = (s16)morph->angles_3C[2];
                value = rotation_max_difference_steps(target->rotation_44, target->target_110);
                angle_triple_set_steps(target, value);
                morph->speed_20 = target->rate_190;
                target->rate_190 = target->rate_190 / 2.0f;
                morph->state_1C = 1;
            case 1:
                if (fade_toward_black == 0) {
                    if (actor_step_angles_publish(morph->speed_20, target) != 0) {
                        morph->state_1C = 2;
                    }
                } else {
                    object->rotation_44[0] = morph->angles_3C[0];
                    object->rotation_44[1] = morph->angles_3C[1];
                    object->rotation_44[2] = morph->angles_3C[2];
                    morph->state_1C = 2;
                }
                break;
            case 2:
            default:
                break;
            }
        }
    } else {
        morph->state_1C = 2;
    }
    if (morph->link_84 != 0) {
        switch (target->phase_168) {
        case 0:
            target->phase_168 = 1;
        case 1:
            if (fade_toward_black == 0) {
                if (actor_angle_delta_unwind_step(object, 0) != 0 && actor_angle_delta_unwind_step(object, 1) != 0) {
                    return 1;
                }
                if (actor_angle_delta_unwind_step(object, 0) != 0) {
                    return 1;
                }
                if (actor_angle_delta_unwind_step(object, 1) != 0) {
                    return 1;
                }
            } else if (morph->link_84 != 0) {
                record = morph->link_84->record_2C;
                if (record != 0) {
                    record[5] -= morph->offsets_60[0];
                    record[6] -= morph->offsets_60[1];
                    record[7] -= morph->offsets_60[2];
                }
            }
            target->phase_168 = 2;
            break;
        case 2:
        default:
            break;
        }
    } else {
        target->phase_168 = 2;
    }
    if (morph->state_1C != 2 || target->phase_168 != 2) {
        result = 1;
    } else {
        x = target->position_38.x;
        y = target->position_38.y;
        z = target->position_38.z;
        object->position_38.z = z;
        object->position_38.y = y;
        object->position_38.x = x;
        object->rotation_44[0] = target->rotation_44[0];
        object->rotation_44[1] = target->rotation_44[1];
        object->rotation_44[2] = target->rotation_44[2];
        x = target->scale_50.x;
        y = target->scale_50.y;
        z = target->scale_50.z;
        object->scale_50.z = z;
        object->scale_50.y = y;
        object->scale_50.x = x;
        object->field_F0 = target->field_E8;
        object->field_1A0 = target->field_18C;
        if ((morph->flags_00 & 8) == 0) {
            if (target->render_1BC == 0) {
                collision_sorted_node_insert(object->render_1BC);
                target->render_1BC = object->render_1BC;
            }
            object->blend_1C = 0.0f;
        } else {
            collision_list_unlink(object->render_1BC);
            target->render_1BC = 0;
            object->blend_1C = -1.0f;
        }
        if ((morph->flags_00 & 2) != 0) {
            if (target->resource_1B8 != 0) {
                arena_free_list0(target->resource_1B8);
                target->resource_1B8 = 0;
            }
            morph->flags_00 &= 0xFFFFFFFD;
        }
        if (morph->callback_31C != 0) {
            morph->callback_31C(morph->argument_04, target);
        }
        if (morph->target_08 != 0) {
            arena_free_list0(morph->target_08);
            morph->target_08 = 0;
        }
        words_clear_block(morph->tail_1A4, 0xBC);
        morph->flags_00 &= 0xFFFFFFFB;
        object->field_1D4 = 0;
        if (player_actor == object) {
            player_script_held = 0;
        }
        result = 0;
    }
    return result;
}

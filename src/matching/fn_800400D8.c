typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
    char pad0[0x154];
    void *field_154;
} BattleEffectAttachmentMatrixFreeInner;

typedef struct {
    char pad0[0x4C];
    BattleEffectAttachmentMatrixFreeInner *field_4C;
} BattleEffectAttachmentMatrixFreeMid;

typedef struct {
    char pad0[0x24];
    BattleEffectAttachmentMatrixFreeMid *field_24;
} BattleEffectAttachmentMatrixFreeObj;

extern void battle_motion_matrix_remove_by_node(void *arg0, void *arg1, u16 arg2);
extern void arena_free_list0_clone(void *arg0);

/*
 * Teardown counterpart of battle_effect_attachment_matrix_create: unregister a joint-attached
 * matrix (modes other than 0/4/5) and free the buffer. *handle is
 * not cleared.
 */
void battle_effect_attachment_matrix_free(u32 flags, BattleEffectAttachmentMatrixFreeObj *obj, u32 arg2, void **handle) {
    void *value = *handle;

    if (value != 0) {
        switch (flags & 0xF) {
        /* World-space matrices: nothing to unregister. */
        case 0:
        case 4:
        case 5:
            break;
        default:
            battle_motion_matrix_remove_by_node(value, obj->field_24->field_4C->field_154, (u16)arg2);
            break;
        }

        arena_free_list0_clone(*handle);
    }
}

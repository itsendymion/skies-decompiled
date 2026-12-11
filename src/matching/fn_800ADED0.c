typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct EffectAttachUpdateRecord {
    char pad_00[0x24];
    char field_24[0x20];
    s32 field_44;
} EffectAttachUpdateRecord;

typedef struct EffectAttachUpdateContainer {
    char pad_00[0x10];
    EffectAttachUpdateRecord *record_10;
} EffectAttachUpdateContainer;

typedef struct EffectAttachUpdateRoot {
    char pad_000[0x16c];
    s16 field_16c;
    char pad_16e[0x5a];
    EffectAttachUpdateContainer *container_1c8;
    char pad_1cc[0x2e];
    s8 flag_1fa;
} EffectAttachUpdateRoot;

typedef struct EffectAttachUpdateChild {
    char pad_000[0x178];
    s32 state_178;
} EffectAttachUpdateChild;

extern double __fabs(double value);
extern void effect_attach_record_apply(EffectAttachUpdateRoot *root, void *record);
extern void attached_actor_pose(EffectAttachUpdateRoot *root);

void effect_attach_update(EffectAttachUpdateRoot *root, EffectAttachUpdateChild *child) {
    EffectAttachUpdateRecord *record = root->container_1c8->record_10;
    float absolute = __fabs((float)record->field_44);
    s32 value = (s32)absolute;

    if (value == 1) {
        effect_attach_record_apply(root, record->field_24);
    } else if (value == 0) {
        s32 state = child->state_178;

        if (state == 1 || state == 3) {
            if (root->flag_1fa == 0) {
                child->state_178 = 2;
                attached_actor_pose(root);
            }
            child->state_178 = 0;
            root->field_16c = 0;
        }
    }
}

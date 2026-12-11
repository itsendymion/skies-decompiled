typedef signed int s32;

typedef struct EffectAttachApplyIfFixedRecord {
    char pad_00[0x24];
    char field_24[0x20];
    s32 field_44;
} EffectAttachApplyIfFixedRecord;

typedef struct EffectAttachApplyIfFixedContainer {
    char pad_00[0x10];
    EffectAttachApplyIfFixedRecord *record;
} EffectAttachApplyIfFixedContainer;

typedef struct EffectAttachApplyIfFixedOwner {
    char pad_00[0x1c8];
    EffectAttachApplyIfFixedContainer *container;
} EffectAttachApplyIfFixedOwner;

extern double __fabs(double value);
extern void effect_attach_record_apply(EffectAttachApplyIfFixedOwner *owner, void *record);

void effect_attach_apply_if_fixed(EffectAttachApplyIfFixedOwner *owner) {
    EffectAttachApplyIfFixedRecord *record = owner->container->record;
    float absolute = __fabs((float)record->field_44);

    if ((s32)absolute == 1) {
        effect_attach_record_apply(owner, record->field_24);
    }
}

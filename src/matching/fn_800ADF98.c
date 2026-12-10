typedef signed int s32;

typedef struct Fn800ADF98Record {
    char pad_00[0x24];
    char field_24[0x20];
    s32 field_44;
} Fn800ADF98Record;

typedef struct Fn800ADF98Container {
    char pad_00[0x10];
    Fn800ADF98Record *record;
} Fn800ADF98Container;

typedef struct Fn800ADF98Owner {
    char pad_00[0x1c8];
    Fn800ADF98Container *container;
} Fn800ADF98Owner;

extern double __fabs(double value);
extern void effect_attach_record_apply(Fn800ADF98Owner *owner, void *record);

void effect_attach_apply_if_fixed(Fn800ADF98Owner *owner) {
    Fn800ADF98Record *record = owner->container->record;
    float absolute = __fabs((float)record->field_44);

    if ((s32)absolute == 1) {
        effect_attach_record_apply(owner, record->field_24);
    }
}

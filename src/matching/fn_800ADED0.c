typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn800ADED0Record {
    char pad_00[0x24];
    char field_24[0x20];
    s32 field_44;
} Fn800ADED0Record;

typedef struct Fn800ADED0Container {
    char pad_00[0x10];
    Fn800ADED0Record *record_10;
} Fn800ADED0Container;

typedef struct Fn800ADED0Root {
    char pad_000[0x16c];
    s16 field_16c;
    char pad_16e[0x5a];
    Fn800ADED0Container *container_1c8;
    char pad_1cc[0x2e];
    s8 flag_1fa;
} Fn800ADED0Root;

typedef struct Fn800ADED0Child {
    char pad_000[0x178];
    s32 state_178;
} Fn800ADED0Child;

extern double __fabs(double value);
extern void effect_attach_record_apply(Fn800ADED0Root *root, void *record);
extern void attached_actor_pose(Fn800ADED0Root *root);

void effect_attach_update(Fn800ADED0Root *root, Fn800ADED0Child *child) {
    Fn800ADED0Record *record = root->container_1c8->record_10;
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

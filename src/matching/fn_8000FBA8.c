typedef unsigned int u32;

typedef struct ChildValueBlock {
    char pad0[0x28];
    u32 flags_28;
} ChildValueBlock;

typedef struct ChildInner {
    char pad0[0x4c];
    ChildValueBlock *values;
} ChildInner;

typedef struct ChildObject {
    char pad0[0x24];
    ChildInner *inner;
} ChildObject;

typedef struct ValueBlock {
    char pad0[0x1e0];
    ChildObject *value_1e0;
    ChildObject *value_1e4;
    ChildObject *value_1e8;
} ValueBlock;

typedef struct Inner {
    char pad0[0x4c];
    ValueBlock *values;
} Inner;

typedef struct Outer {
    char pad0[0x24];
    Inner *inner;
} Outer;

/* Sets flag 0x00400000 on each of the object's three attachment objects
   (+0x1E0/+0x1E4/+0x1E8). */
void battle_character_flag_attachment_tasks(Outer *obj) {
    ValueBlock *values;
    ChildObject *child;

    values = obj->inner->values;

    child = values->value_1e0;
    if (child != 0) {
        child->inner->values->flags_28 |= 0x00400000u;
    }

    child = values->value_1e4;
    if (child != 0) {
        child->inner->values->flags_28 |= 0x00400000u;
    }

    child = values->value_1e8;
    if (child != 0) {
        child->inner->values->flags_28 |= 0x00400000u;
    }
}

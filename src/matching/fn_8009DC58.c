typedef unsigned short u16;

typedef struct StateEntry {
    char pad_00[0x44];
    void *field_44;
} StateEntry;

typedef struct StateOwner {
    char pad_00[0x10];
    StateEntry *entry_10;
} StateOwner;

typedef struct StateObject {
    char pad_00[0x1C8];
    StateOwner *owner_1C8;
    char pad_1CC[0x23A - 0x1CC];
    u16 flags_23A;
} StateObject;

void effect_object_param_flags(StateObject *object) {
    StateEntry *entry = object->owner_1C8->entry_10;

    object->flags_23A = 0;
    if (entry->field_44 != 0) {
        object->flags_23A |= 1;
        entry++;
    } else {
        entry++;
    }
    if (*(void **)entry != 0) {
        object->flags_23A |= 4;
    }
}

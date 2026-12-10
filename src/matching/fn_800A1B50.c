typedef struct Fn800A1B50Entry {
    void* field_0;
    void* field_4;
} Fn800A1B50Entry;

typedef struct Fn800A1B50Child {
    char pad_0[0x20];
    Fn800A1B50Entry* entry;
} Fn800A1B50Child;

typedef struct Fn800A1B50Owner {
    char pad_0[0x100];
    void* fallback;
    char pad_104[0xC4];
    Fn800A1B50Child* child;
} Fn800A1B50Owner;

void* object_texture_list(Fn800A1B50Owner* owner) {
    void* result = 0;

    if (owner != 0) {
        Fn800A1B50Child* child = owner->child;

        result = child != 0 && child->entry != 0 && child->entry->field_4 != 0
                     ? child->entry
                     : owner->fallback;
    }

    return result;
}

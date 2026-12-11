typedef struct ObjectTextureListEntry {
    void* field_0;
    void* field_4;
} ObjectTextureListEntry;

typedef struct ObjectTextureListChild {
    char pad_0[0x20];
    ObjectTextureListEntry* entry;
} ObjectTextureListChild;

typedef struct ObjectTextureListOwner {
    char pad_0[0x100];
    void* fallback;
    char pad_104[0xC4];
    ObjectTextureListChild* child;
} ObjectTextureListOwner;

void* object_texture_list(ObjectTextureListOwner* owner) {
    void* result = 0;

    if (owner != 0) {
        ObjectTextureListChild* child = owner->child;

        result = child != 0 && child->entry != 0 && child->entry->field_4 != 0
                     ? child->entry
                     : owner->fallback;
    }

    return result;
}

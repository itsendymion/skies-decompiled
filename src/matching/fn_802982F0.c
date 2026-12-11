typedef unsigned int u32;

typedef struct RenderTextureFindRecordByKeyLinkedObject {
    void *owner;
} RenderTextureFindRecordByKeyLinkedObject;

typedef struct RenderTextureFindRecordByKeyRecord {
    u32 field00;
    u32 field04;
    u32 key;
    RenderTextureFindRecordByKeyLinkedObject *object;
    u32 field10;
    u32 field14;
} RenderTextureFindRecordByKeyRecord;

extern int texture_record_count;
extern RenderTextureFindRecordByKeyRecord *texture_record_table;

int render_texture_find_record_by_key(void *owner) {
    int i;
    for (i = 0; i < texture_record_count; i++) {
        if (texture_record_table[i].object != 0 &&
            owner == texture_record_table[i].object->owner) {
            return i;
        }
    }
    return -1;
}

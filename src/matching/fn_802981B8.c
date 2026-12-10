typedef unsigned int u32;

typedef struct LinkedObject {
    void *owner;
} LinkedObject;

typedef struct Record {
    u32 field_00;
    u32 field_04;
    u32 key;
    LinkedObject *object;
    u32 field_10;
    u32 field_14;
} Record;

extern int texture_record_count;
extern Record *texture_record_table;

int render_texture_find_record_by_key_and_mode(void *owner, u32 key)
{
    int i;
    Record *record;

    record = texture_record_table;
    for (i = 0; i < texture_record_count; record++, i++) {
        if (record->key == key && record->object != 0 &&
            record->object->owner == owner) {
            return i;
        }
    }
    return -1;
}

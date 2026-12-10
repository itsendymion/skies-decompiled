typedef unsigned int u32;

typedef struct Fn802982F0LinkedObject {
    void *owner;
} Fn802982F0LinkedObject;

typedef struct Fn802982F0Record {
    u32 field00;
    u32 field04;
    u32 key;
    Fn802982F0LinkedObject *object;
    u32 field10;
    u32 field14;
} Fn802982F0Record;

extern int texture_record_count;
extern Fn802982F0Record *texture_record_table;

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

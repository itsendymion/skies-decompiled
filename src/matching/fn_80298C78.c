typedef unsigned int u32;
typedef signed int s32;

typedef struct Fn80298C78Resource {
    unsigned char data[0x18];
} Fn80298C78Resource;

typedef struct Fn80298C78Record {
    u32 value;
    s32 flags;
    Fn80298C78Resource *resource;
} Fn80298C78Record;

typedef struct Fn80298C78Object {
    Fn80298C78Record *records;
} Fn80298C78Object;

extern Fn80298C78Resource *texture_record_table;

void render_texture_bind_record_to_entry_wrapper(Fn80298C78Object *object, int record_index, int resource_index) {
    object->records[record_index].resource = &texture_record_table[resource_index];
    object->records[record_index].flags |= 0x200000;
}

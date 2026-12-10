typedef signed int s32;
typedef unsigned int u32;

typedef struct {
    char pad_0[0x8];
    u32 field_8;
    u32 *field_C;
    char pad_10[0x8];
} Entry18;

typedef struct {
    char pad_0[0x48];
    u32 field_48;
    u32 field_4C;
} CacheState;

extern Entry18 *texture_record_table;
extern CacheState render_state_current;

s32 render_texture_find_record_by_key(void *owner);
void render_texture_init_gx_object(u32 *arg0, s32 arg1);

s32 render_texture_bind_by_key(void *arg0) {
    s32 index = render_texture_find_record_by_key(arg0);
    Entry18 *entry;
    u32 *value;
    u32 current;

    if (index < 0) {
        return -1;
    }

    entry = &texture_record_table[index];
    value = entry->field_C;
    current = *value;

    if (render_state_current.field_48 != current) {
        render_state_current.field_48 = current;
        render_state_current.field_4C = entry->field_8;
        render_texture_init_gx_object(value + 1, 0);
    }

    return 1;
}

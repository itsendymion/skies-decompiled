typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn80226DC4Node { u32 id_00; } Fn80226DC4Node;
typedef struct Fn80226DC4Lookahead {
    char pad_00[0x0C];
    Fn80226DC4Node *node_0c;
} Fn80226DC4Lookahead;
typedef struct Fn80226DC4State { char pad_00[0x08]; s32 field_08; } Fn80226DC4State;

extern Fn80226DC4Lookahead *texture_cache_records;
extern s32 texture_cache_found_index;
extern s32 render_texture_live_count;
extern Fn80226DC4State capture_texture;
extern s32 render_texture_free_slot_image(Fn80226DC4Lookahead *entry);
extern void texture_cache_clear_record(Fn80226DC4Lookahead *entry);

void capture_release_texture(void) {
    Fn80226DC4Lookahead *entry = texture_cache_records;
    s32 i;

    for (i = 0; i < 0x400;
         entry = (Fn80226DC4Lookahead *)((char *)entry + 0x18), i++) {
        Fn80226DC4Node *node = entry->node_0c;
        if (node != 0 && node->id_00 == 0x1869E) {
            texture_cache_found_index = i;
            goto found;
        }
    }

    entry = 0;
found:
    if (entry != 0 && render_texture_free_slot_image(entry) == 1) {
        texture_cache_clear_record(entry);
        capture_texture.field_08 = 0;
        if (render_texture_live_count == texture_cache_found_index + 1) {
            render_texture_live_count--;
        }
    }
}

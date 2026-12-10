typedef unsigned int u32;
typedef unsigned short u16;

extern u32 floor_mesh_id_pair[];

extern void fade_layer_set_target_id(u16 value);

/* Sets the entry id pair floor_mesh_id_pair[0..1]; 0x7FFFFFFF leaves a word
   unchanged. Word 0 is also passed on to fade_layer_set_target_id. */
void warp_entry_ids_set(u32 value, u32 next_value) {
    /* 0x7FFFFFFF = keep the current value. */
    if (value != 0x7FFFFFFF) {
        floor_mesh_id_pair[0] = value;
        fade_layer_set_target_id((u16)value);
    }

    if (next_value != 0x7FFFFFFF) {
        floor_mesh_id_pair[1] = next_value;
    }
}

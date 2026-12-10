typedef signed short s16;
typedef int s32;
typedef unsigned char u8;

/* Sets bit 8 (the hide flag that battle_ninja_tree_show_or_hide toggles) in word 0 of
   node `index` of two flat 0x34-byte node arrays (the battle_ninja_tree_copy_to_array copy
   layout). Caller: battle_member_apply_model_records (index 0x50). */
void ninja_node_arrays_hide_node(u8* left, u8* right, s16 index) {
    s32 offset = index * 0x34;

    *(s32*)(left + offset) |= 8;
    *(s32*)(right + offset) |= 8;
}

typedef unsigned int u32;

/* Serialized links are byte offsets from each link field; zero stays null. */
typedef struct RelocationBlock {
    u32 tag;
    u32 data;
    unsigned char unknown_08[0x24];
    u32 child;
    u32 sibling;
} RelocationBlock;

void model_file_relocate_linked_tree(RelocationBlock *block)
{
    if (block->data != 0) {
        u32 *base = (u32 *)((char *)block + block->data);
        u32 *entry = base + 1;
        block->data = (u32)entry;
        if (base[1] != 0) {
            entry[0] = base[1] + (u32)entry;
        }
        if (entry[1] != 0) {
            entry[1] += (u32)&entry[1];
        }
    }

    if (block->child != 0) {
        block->child += (u32)&block->child;
        model_file_relocate_linked_tree((RelocationBlock *)block->child);
    }
    if (block->sibling != 0) {
        block->sibling += (u32)&block->sibling;
        model_file_relocate_linked_tree((RelocationBlock *)block->sibling);
    }
}

typedef unsigned int u32;

typedef struct RelocationData {
    unsigned char unknown_00[0x10];
    u32 link;
} RelocationData;

typedef struct RelocationBlock {
    u32 data;
    unsigned char unknown_04[0x28];
    u32 child;
    u32 sibling;
} RelocationBlock;

void model_file_relocate_block_tree(RelocationBlock *block)
{
    if (block->data != 0) {
        RelocationData *data = (RelocationData *)(block->data + (u32)block);
        block->data = (u32)data;
        if (data->link != 0) {
            data->link = data->link + (u32)&data->link;
        }
    }
    if (block->child != 0) {
        block->child = block->child + (u32)&block->child;
        model_file_relocate_block_tree((RelocationBlock *)block->child);
    }
    if (block->sibling != 0) {
        block->sibling = block->sibling + (u32)&block->sibling;
        model_file_relocate_block_tree((RelocationBlock *)block->sibling);
    }
}

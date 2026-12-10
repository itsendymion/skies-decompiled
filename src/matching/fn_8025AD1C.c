typedef unsigned long size_t;

typedef struct Block {
    struct Block *prev;
    struct Block *next;
    size_t max_size;
    size_t size;
} Block;

typedef struct SubBlock {
    size_t size;
    Block *block;
    struct SubBlock *prev;
    struct SubBlock *next;
} SubBlock;

void fn_8025AD1C(SubBlock *block, SubBlock **start)
{
    SubBlock *next;
    size_t size;

    next = (SubBlock *)((char *)block + (block->size & 0xFFFFFFF8));

    if (!(next->size & 2)) {
        size = (block->size & 0xFFFFFFF8) + (next->size & 0xFFFFFFF8);

        block->size &= ~0xFFFFFFF8;
        block->size |= size & 0xFFFFFFF8;

        if (!(block->size & 2)) {
            *(size_t *)((char *)block + size - 4) = size;
        }

        if (!(block->size & 2)) {
            *(size_t *)((char *)block + size) &= ~4;
        } else {
            *(size_t *)((char *)block + size) |= 4;
        }

        if (*start == next) {
            *start = (*start)->next;
        }

        if (*start == next) {
            *start = 0;
        }

        next->next->prev = next->prev;
        next->prev->next = next->next;
    }
}

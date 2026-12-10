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

extern void fn_8025AD1C(SubBlock *, SubBlock **);

static inline SubBlock *merge_previous(SubBlock *block, SubBlock **start)
{
    size_t previous_size;
    SubBlock *previous;

    if (!(block->size & 4)) {
        previous_size = *(size_t *)((char *)block - 4);
        if (previous_size & 2) {
            return block;
        }

        previous = (SubBlock *)((char *)block - previous_size);
        previous->size &= ~0xFFFFFFF8;
        previous->size |=
            (previous_size + (block->size & 0xFFFFFFF8)) & 0xFFFFFFF8;
        if (!(previous->size & 2)) {
            *(size_t *)((char *)previous + previous_size +
                        (block->size & 0xFFFFFFF8) - 4) =
                previous_size + (block->size & 0xFFFFFFF8);
        }

        if (*start == block) {
            *start = (*start)->next;
        }
        block->next->prev = block->prev;
        block->next->prev->next = block->next;
        return previous;
    }

    return block;
}

void fn_8025ADD8(Block *owner, SubBlock *block)
{
    SubBlock **start;
    size_t size = block->size & 0xFFFFFFF8;

    block->size &= ~2;
    *(size_t *)((char *)block + size) &= ~4;
    *(size_t *)((char *)block + size - 4) = size;
    start = (SubBlock **)((char *)owner + (owner->size & 0xFFFFFFF8) - 4);

    if (*start != 0) {
        block->prev = (*start)->prev;
        block->prev->next = block;
        block->next = *start;
        (*start)->prev = block;
        *start = block;
        *start = merge_previous(*start, start);
        fn_8025AD1C(*start, start);
    } else {
        *start = block;
        block->prev = block;
        block->next = block;
    }

    if (owner->max_size < ((*start)->size & 0xFFFFFFF8)) {
        owner->max_size = (*start)->size & 0xFFFFFFF8;
    }
}

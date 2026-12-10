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

typedef struct FixedBlock FixedBlock;

typedef struct FixedSubBlock {
    FixedBlock *block;
    struct FixedSubBlock *next;
} FixedSubBlock;

struct FixedBlock {
    FixedBlock *prev;
    FixedBlock *next;
    size_t client_size;
    FixedSubBlock *start;
    size_t allocated;
};

typedef struct FixedStart {
    FixedBlock *tail;
    FixedBlock *head;
} FixedStart;

typedef struct MemoryPool {
    Block *start;
    FixedStart fixed[6];
} MemoryPool;

extern const size_t lbl_802DA0E8[];
extern void fn_8025ADD8(Block *, SubBlock *);
extern void fn_8025A880(void *);

#define SUBBLOCK_SIZE(block) ((block)->size & 0xFFFFFFF8)
#define SUBBLOCK_IS_FREE(block) !((block)->size & 2)
#define BLOCK_SIZE(block) ((block)->size & 0xFFFFFFF8)
#define BLOCK_EMPTY(block)                                                \
    (_subblock = (SubBlock *)((char *)(block) + 16)),                    \
        SUBBLOCK_IS_FREE(_subblock) &&                                   \
            SUBBLOCK_SIZE(_subblock) == BLOCK_SIZE(block) - 24

static inline Block *unlink_block(MemoryPool *pool, Block *block)
{
    Block *result = block->next;

    if (result == block) {
        result = 0;
    }
    if (pool->start == block) {
        pool->start = result;
    }
    if (result != 0) {
        result->prev = block->prev;
        result->prev->next = result;
    }

    block->next = 0;
    block->prev = 0;
    return result;
}

static inline void deallocate_variable(MemoryPool *pool, void *pointer)
{
    SubBlock *subblock = (SubBlock *)((char *)pointer - 8);
    SubBlock *_subblock;
    Block *block = (Block *)((size_t)subblock->block & ~1);

    fn_8025ADD8(block, subblock);

    if (BLOCK_EMPTY(block)) {
        unlink_block(pool, block);
        fn_8025A880(block);
    }
}

void fn_8025AB20(MemoryPool *pool, void *pointer, size_t size)
{
    size_t index = 0;
    FixedSubBlock *subblock;
    FixedBlock *block;
    FixedStart *start;

    while (size > lbl_802DA0E8[index]) {
        ++index;
    }

    start = &pool->fixed[index];
    subblock = (FixedSubBlock *)((char *)pointer - 4);
    block = subblock->block;

    if (block->start == 0 && start->head != block) {
        if (start->tail == block) {
            start->head = start->head->prev;
            start->tail = start->tail->prev;
        } else {
            block->prev->next = block->next;
            block->next->prev = block->prev;
            block->next = start->head;
            block->prev = block->next->prev;
            block->prev->next = block;
            block->next->prev = block;
            start->head = block;
        }
    }

    subblock->next = block->start;
    block->start = subblock;

    if (--block->allocated == 0) {
        if (start->head == block) {
            start->head = block->next;
        }
        if (start->tail == block) {
            start->tail = block->prev;
        }

        block->prev->next = block->next;
        block->next->prev = block->prev;

        if (start->head == block) {
            start->head = 0;
        }
        if (start->tail == block) {
            start->tail = 0;
        }

        deallocate_variable(pool, block);
    }
}

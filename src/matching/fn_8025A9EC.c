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

typedef struct FixedBlock {
    struct FixedBlock *prev;
    struct FixedBlock *next;
    size_t client_size;
    void *start;
    size_t allocated;
} FixedBlock;

typedef struct FixedStart {
    FixedBlock *tail;
    FixedBlock *head;
} FixedStart;

typedef struct MemoryPool {
    Block *start;
    FixedStart fixed[6];
} MemoryPool;

extern MemoryPool lbl_8031D310;
extern unsigned char lbl_80347C08;

extern void *memset(void *, int, size_t);
extern void fn_8025AB20(MemoryPool *, void *, size_t);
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

static inline MemoryPool *get_pool(void)
{
    if (!lbl_80347C08) {
        memset(&lbl_8031D310, 0, sizeof(MemoryPool));
        lbl_80347C08 = 1;
    }

    return &lbl_8031D310;
}

static inline void pool_free(MemoryPool *pool, void *pointer)
{
    size_t size;

    if (pointer == 0) {
        return;
    }

    size = !(*(size_t *)((char *)pointer - 4) & 1)
               ? (*(FixedBlock **)((char *)pointer - 4))->client_size
               : (*(size_t *)((char *)pointer - 8) & 0xFFFFFFF8) - 8;

    if (size <= 68) {
        fn_8025AB20(pool, pointer, size);
    } else {
        deallocate_variable(pool, pointer);
    }
}

void fn_8025A9EC(void *pointer)
{
    pool_free(get_pool(), pointer);
}

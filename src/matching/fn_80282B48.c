typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct CachedBlock {
    u8 payload_00[0x20];
    u16 cached_20;
    u8 pad_22[2];
} CachedBlock;

typedef struct CachedBlockState {
    u8 pad_000[0x121];
    u8 field_121;
    u8 field_122;
    u8 pad_123[0xF1];
    u32 flags_214;
    CachedBlock blocks_218[13];
} CachedBlockState;

extern u32 fn_80282390(CachedBlockState* state, u8* payload, u8 first,
                       u8 second);

u32 fn_80282B48(CachedBlockState* state) {
    u32 flags = state->flags_214;

    if ((flags & 0x1000) == 0) {
        return state->blocks_218[12].cached_20;
    }

    state->flags_214 = flags & ~0x1000U;
    return fn_80282390(state, state->blocks_218[12].payload_00,
                       state->field_121, state->field_122);
}

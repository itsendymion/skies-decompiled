typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn80282830Block {
    u8 payload_00[0x20];
    u16 cached_20;
    u8 pad_22[2];
} Fn80282830Block;

typedef struct Fn80282830State {
    u8 pad_000[0x121];
    u8 field_121;
    u8 field_122;
    u8 pad_123[0xF1];
    u32 flags_214;
    Fn80282830Block blocks_218[12];
} Fn80282830State;

extern u32 fn_80282390(Fn80282830State* state, u8* payload, u8 first,
                       u8 second);

u32 fn_80282830(Fn80282830State* state) {
    u32 flags = state->flags_214;

    if ((flags & 1) == 0) {
        return state->blocks_218[0].cached_20;
    }

    state->flags_214 = flags & ~1U;
    return fn_80282390(state, state->blocks_218[0].payload_00,
                       state->field_121, state->field_122);
}

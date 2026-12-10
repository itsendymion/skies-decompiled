typedef unsigned int u32;

typedef struct StateRecord {
    u32 word0;
    float value;
    u32 word8;
    u32 wordC;
    u32 word10;
    u32 count;
} StateRecord;

extern StateRecord *vertex_stream_active;

void vertex_stream_step(void) {
    StateRecord *state;
    u32 *words;

    state = vertex_stream_active;
    state->word0 += 8;

    state = vertex_stream_active;
    words = (u32 *)state->word0;
    state->wordC = words[1];

    state = vertex_stream_active;
    words = (u32 *)state->word0;
    state->word10 = words[0];
}

typedef unsigned int u32;

typedef struct InputRecord {
    u32 word0;
    u32 word4;
} InputRecord;

typedef struct StateRecord {
    u32 word0;
    float value;
    u32 word8;
    u32 wordC;
    u32 word10;
    u32 count;
} StateRecord;

extern StateRecord *vertex_stream_active;

void vertex_stream_start(InputRecord *input, float value) {
    StateRecord *state;

    state = vertex_stream_active;
    state->word0 = input->word0;

    vertex_stream_active->word8 = input->word4;
    vertex_stream_active->value = value;
    vertex_stream_active->count++;

    state = vertex_stream_active;
    state->wordC = *(u32 *)(state->word0 + 4);

    state = vertex_stream_active;
    state->word10 = *(u32 *)state->word0;
}

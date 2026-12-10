typedef unsigned int u32;
typedef float f32;

typedef struct StateRecord {
    u32 word0;
    f32 value;
    u32 word8;
    u32 wordC;
    u32 word10;
    u32 count;
    u32 field18;
} StateRecord;

extern StateRecord vertex_stream_states[];
extern StateRecord *vertex_stream_active;

void vertex_stream_select_state(u32 index) {
    index *= sizeof(StateRecord);
    vertex_stream_active = (StateRecord *)((char *)vertex_stream_states + index);
}

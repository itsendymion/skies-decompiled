typedef unsigned char u8;
typedef unsigned int u32;

typedef struct EffectTransitionBuffersAllocateRecord {
    u8 bytes[0xB4];
} EffectTransitionBuffersAllocateRecord;

extern void *effect_transition_scatter_params;
extern EffectTransitionBuffersAllocateRecord *effect_transition_root_instance;
extern u32 effect_transition_instance_count;
extern EffectTransitionBuffersAllocateRecord *effect_transition_next_instance;
extern EffectTransitionBuffersAllocateRecord *effect_transition_instances;
extern EffectTransitionBuffersAllocateRecord *effect_transition_instance_buffer;
extern void *effect_transition_next_batch;
extern void *effect_transition_batch_buffer;
extern void *effect_transition_next_vertex_record;
extern void *effect_transition_vertex_records;
extern void *effect_transition_buffers;

extern void *arena_allocate_tracked(u32 size);
extern void *memset(void *destination, int value, u32 length);

void effect_transition_buffers_allocate(void) {
    void *allocation;

    allocation = arena_allocate_tracked(0xBB1C);
    effect_transition_buffers = allocation;
    memset(allocation, 0, 0xBB1C);

    allocation = arena_allocate_tracked(0x459C1);
    effect_transition_vertex_records = allocation;
    memset(allocation, 0, 0x459C1);

    effect_transition_next_vertex_record = effect_transition_vertex_records;
    allocation = arena_allocate_tracked(0x90000);
    effect_transition_batch_buffer = allocation;
    memset(allocation, 0, 0x90000);

    effect_transition_next_batch = effect_transition_batch_buffer;
    allocation = arena_allocate_tracked(0x43969);
    effect_transition_instance_buffer = allocation;
    memset(allocation, 0, 0x43969);

    effect_transition_instance_count = 0;
    effect_transition_instances =
        (effect_transition_root_instance = effect_transition_instance_buffer, &effect_transition_instance_buffer[1]);
    effect_transition_next_instance = effect_transition_instances;
    effect_transition_scatter_params = 0;
}

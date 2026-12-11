typedef signed int s32;
typedef unsigned int u32;
typedef unsigned long long u64;

typedef struct PositionalSfxListResetManager {
    u32 activeCount;
    u32 pendingCount;
    u32 firstSequence;
    u32 lastSequence;
    u32 currentGeneration;
    u32 nextGeneration;
} PositionalSfxListResetManager;

extern u64 sound_emitter_previous_pans;
extern u64 sound_emitter_pans;
extern s32 sfx_sequence_serial;
extern void *sound_emitter_list;
extern PositionalSfxListResetManager sfx_slot_table;
void *memset(void *destination, int value, u32 length);

void positional_sfx_list_reset(void) {
    sound_emitter_list = 0;
    sfx_sequence_serial = 0;
    sfx_slot_table.activeCount = sfx_slot_table.pendingCount = 0;
    sfx_slot_table.firstSequence = sfx_slot_table.lastSequence = 0;
    sfx_slot_table.currentGeneration = sfx_slot_table.nextGeneration = 0;
    memset(&sound_emitter_pans, 0x40, sizeof(sound_emitter_pans));
    memset(&sound_emitter_previous_pans, 0x40, sizeof(sound_emitter_previous_pans));
}

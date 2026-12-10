typedef int s32;
typedef unsigned char u8;

extern u8* battle_results_state;
extern s32 battle_results_run_state;
extern s32 battle_results_done;

void* arena_allocate_tracked(s32 size);
void* memset(void* ptr, s32 value, unsigned int size);

/* Allocates and zeroes the 0x1610-byte result screen block battle_results_state and
   resets its state and done flag (called by battle_results_begin). */
void battle_results_allocate(void) {
    u8* state = arena_allocate_tracked(0x1610);

    battle_results_state = state;
    memset(state, 0, 0x1610);

    battle_results_done = 0;
    battle_results_run_state = 0;
    /* HRS_BEND.BIN loaded flag (already zero after the memset). */
    *(s32*)(battle_results_state + 0x160C) = 0;
}

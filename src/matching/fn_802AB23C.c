typedef unsigned int u32;
typedef signed int s32;

typedef struct State {
    s32 flags;
} State;

extern s32 chunk_scan_weighted_seen;
extern s32 chunk_scan_attribute_8_seen;
extern void chunk_scan_weighted_vertices(void);
extern void chunk_cpu_walk_tree_without_motion(State *state, void (*callback)(void));

void chunk_scan_note_tree_features(State *state)
{
    if ((state->flags & 0x10000) == 0) {
        chunk_scan_weighted_seen = 0;
        chunk_scan_attribute_8_seen = 0;
        chunk_cpu_walk_tree_without_motion(state, chunk_scan_weighted_vertices);
        if (chunk_scan_weighted_seen != 1) {
            state->flags |= 0x4000;
        }
        if (chunk_scan_attribute_8_seen != 1) {
            state->flags |= 0x8000;
        }
        state->flags |= 0x10000;
    }
}

typedef signed int s32;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct ActorPathAimAtEntryVector {
    f32 x;
    f32 y;
    f32 z;
} ActorPathAimAtEntryVector;

typedef struct ActorPathAimAtEntryEntry {
    ActorPathAimAtEntryVector position;
    u8 pad_0C[0x0C];
    f32 duration_18;
    u8 pad_1C[0x0C];
    u32 resource_28;
    u8 pad_2C[4];
} ActorPathAimAtEntryEntry;

typedef struct ActorPathAimAtEntryCandidate {
    u8 pad_00[0x1C];
    u32 count_1C;
    ActorPathAimAtEntryEntry *entries_20;
} ActorPathAimAtEntryCandidate;

typedef struct ActorPathAimAtEntryState {
    u8 pad_000[0x38];
    ActorPathAimAtEntryVector position_038;
    u8 pad_044[0x18];
    ActorPathAimAtEntryVector output_05C;
    u8 pad_068[0x9C];
    ActorPathAimAtEntryVector target_104;
    u8 pad_110[0x54];
    f32 field_164;
    u8 pad_168[0x50];
    void *resource_1B8;
} ActorPathAimAtEntryState;

typedef struct ActorPathAimAtEntryOwner {
    u8 pad_00[8];
    ActorPathAimAtEntryState *state_08;
    u8 pad_0C[0x0E];
    signed short index_1A;
} ActorPathAimAtEntryOwner;

typedef struct ActorPathAimAtEntrySelf {
    u8 pad_000[0x1D8];
    ActorPathAimAtEntryOwner *owner_1D8;
} ActorPathAimAtEntrySelf;

extern void *ground_floor_named_mesh(ActorPathAimAtEntryVector *position,
                         void *resource,
                         s32 limit,
                         u16 value);
extern void direction_to_rotation(ActorPathAimAtEntryVector *vector, s32 rotation[3]);
extern void vector_rotate_by_angles(const void *input,
                        void *output,
                        s32 x,
                        s32 y,
                        s32 z);
extern const f32 lbl_8034AAF4;
extern const f32 lbl_8034AAF8;
extern f32 actor_path_aim_step[3];

static inline s32 fn_8016679CHasCandidate(ActorPathAimAtEntryOwner *owner,
                                          ActorPathAimAtEntryCandidate *candidate) {
    if (owner != 0 && candidate != 0 && candidate->entries_20 != 0 &&
        candidate->count_1C != 0 && candidate->count_1C > owner->index_1A) {
        return 1;
    }
    return 0;
}

void actor_path_aim_at_entry(ActorPathAimAtEntrySelf *self, ActorPathAimAtEntryCandidate *candidate) {
    ActorPathAimAtEntryState *state = self->owner_1D8->state_08;
    ActorPathAimAtEntryEntry *entry;
    s32 valid = fn_8016679CHasCandidate(self->owner_1D8, candidate);

    if (valid != 0) {
        goto valid_candidate;
    }

    {
        state->output_05C.z = lbl_8034AAF4;
        state->output_05C.y = lbl_8034AAF4;
        state->output_05C.x = lbl_8034AAF4;
        {
            f32 x = state->position_038.x;
            f32 y = state->position_038.y;
            f32 z = state->position_038.z;
            state->target_104.z = z;
            state->target_104.y = y;
            state->target_104.x = x;
        }
        goto done;
    }

valid_candidate:
    entry = candidate->entries_20 + self->owner_1D8->index_1A;

    if (entry->resource_28 != 0x7FFFFFFF && state != 0 &&
        state->resource_1B8 != 0) {
        ground_floor_named_mesh(&state->position_038,
                    state->resource_1B8,
                    0xFFFF,
                    (u16)entry->resource_28);
    }

    state->target_104.x = entry->position.x;
    state->target_104.y = entry->position.y;
    state->target_104.z = entry->position.z;
    if (lbl_8034AAF8 == entry->position.y) {
        state->target_104.y = state->position_038.y;
    }

    {
        s32 rotation[3];
        ActorPathAimAtEntryVector transformed;
        ActorPathAimAtEntryVector delta;

        if (&state->position_038 != 0 && &state->target_104 != 0) {
            delta.x = state->target_104.x - state->position_038.x;
            delta.y = state->target_104.y - state->position_038.y;
            delta.z = state->target_104.z - state->position_038.z;
            direction_to_rotation(&delta, rotation);
        }

        state->field_164 = entry->duration_18;
        actor_path_aim_step[2] = state->field_164;
        vector_rotate_by_angles(actor_path_aim_step,
                    &transformed,
                    rotation[0],
                    rotation[1],
                    rotation[2]);
        state->output_05C.x = transformed.x;
        state->output_05C.y = transformed.y;
        state->output_05C.z = transformed.z;
    }

done:;
}

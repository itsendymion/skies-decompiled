typedef signed int s32;
typedef signed short s16;
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef float f32;

typedef struct Fn80166138Inner Fn80166138Inner;
typedef struct Fn80166138Owner Fn80166138Owner;
typedef struct Fn80166138Candidate Fn80166138Candidate;
typedef struct Fn80166138Entry Fn80166138Entry;
typedef struct Fn80166138Self Fn80166138Self;

struct Fn80166138Inner {
    u8 pad_000[0x170];
    u16 route_170;
    u16 route_172;
    u8 pad_174[0x24];
    s32 mode_198;
};

struct Fn80166138Owner {
    u8 pad_00[0x8];
    Fn80166138Inner *inner_08;
    u8 pad_0C[0xE];
    s16 index_1A;
};

struct Fn80166138Entry {
    u8 pad_00[0x2C];
    u32 mode_2C;
};

struct Fn80166138Candidate {
    u8 pad_00[0x1C];
    u32 count_1C;
    Fn80166138Entry *entries_20;
};

struct Fn80166138Self {
    u8 pad_000[0x1D8];
    Fn80166138Owner *owner_1D8;
};

extern s32 script_cmd_move_velocity_goal(Fn80166138Self *self, Fn80166138Candidate *candidate);
extern void actor_switch_motion(s32 index, Fn80166138Inner *inner, f32 value);
extern const f32 lbl_8034AAF0;

static inline s32 fn_80166138HasCandidate(Fn80166138Owner *owner,
                                           Fn80166138Candidate *candidate) {
    if (owner != 0 && candidate != 0 && candidate->entries_20 != 0 &&
        candidate->count_1C != 0 && candidate->count_1C > owner->index_1A) {
        return 1;
    }
    return 0;
}

s32 actor_path_move_goal_and_motion(Fn80166138Self *self, Fn80166138Candidate *candidate) {
    Fn80166138Owner *owner = self->owner_1D8;
    Fn80166138Inner *inner = owner->inner_08;
    s32 result = script_cmd_move_velocity_goal(self, candidate);

    if (fn_80166138HasCandidate(self->owner_1D8, candidate)) {
        Fn80166138Entry *entry = candidate->entries_20 + owner->index_1A;
        if (inner->route_170 != inner->route_172 && entry->mode_2C != 1 &&
            inner->mode_198 != 0) {
            actor_switch_motion(inner->route_172, inner, lbl_8034AAF0);
        }
    }

    return result;
}

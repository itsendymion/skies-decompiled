typedef signed short s16;
typedef unsigned int u32;

typedef struct Fn8016645CInner {
    char pad_00[0x1A];
    s16 limit_1A;
} Fn8016645CInner;

typedef struct Fn8016645COwner {
    char pad_00[0x1D8];
    Fn8016645CInner *inner_1D8;
} Fn8016645COwner;

typedef struct Fn8016645CCandidate {
    char pad_00[0x1C];
    u32 value_1C;
    void *present_20;
} Fn8016645CCandidate;

int actor_path_has_points_left(Fn8016645COwner *owner, Fn8016645CCandidate *candidate) {
    Fn8016645CInner *inner = owner->inner_1D8;

    if (inner != 0 && candidate != 0 && candidate->present_20 != 0 &&
        candidate->value_1C != 0 && candidate->value_1C > inner->limit_1A) {
        return 1;
    }
    return 0;
}

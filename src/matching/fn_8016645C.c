typedef signed short s16;
typedef unsigned int u32;

typedef struct ActorPathHasPointsLeftInner {
    char pad_00[0x1A];
    s16 limit_1A;
} ActorPathHasPointsLeftInner;

typedef struct ActorPathHasPointsLeftOwner {
    char pad_00[0x1D8];
    ActorPathHasPointsLeftInner *inner_1D8;
} ActorPathHasPointsLeftOwner;

typedef struct ActorPathHasPointsLeftCandidate {
    char pad_00[0x1C];
    u32 value_1C;
    void *present_20;
} ActorPathHasPointsLeftCandidate;

int actor_path_has_points_left(ActorPathHasPointsLeftOwner *owner, ActorPathHasPointsLeftCandidate *candidate) {
    ActorPathHasPointsLeftInner *inner = owner->inner_1D8;

    if (inner != 0 && candidate != 0 && candidate->present_20 != 0 &&
        candidate->value_1C != 0 && candidate->value_1C > inner->limit_1A) {
        return 1;
    }
    return 0;
}

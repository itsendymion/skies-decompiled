typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct CollisionListFindTouchingIdNode {
    unsigned char pad_00[0x12];
    u16 id_12;
    s16 status_14;
    unsigned char pad_16[0x1A];
    struct CollisionListFindTouchingIdNode *next_30;
} CollisionListFindTouchingIdNode;

extern CollisionListFindTouchingIdNode *collision_volume_list;
extern s32 collision_lists_touch(CollisionListFindTouchingIdNode *excluded, CollisionListFindTouchingIdNode *candidate);

CollisionListFindTouchingIdNode *collision_list_find_touching_id(u16 id, CollisionListFindTouchingIdNode *excluded)
{
    CollisionListFindTouchingIdNode *candidate = collision_volume_list;

    while (candidate != 0) {
        if (candidate != excluded && candidate->status_14 >= 0 &&
            id == candidate->id_12 && collision_lists_touch(excluded, candidate) == 1) {
            return candidate;
        }
        candidate = candidate->next_30;
    }
    return 0;
}

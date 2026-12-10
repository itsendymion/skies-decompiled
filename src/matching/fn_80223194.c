typedef unsigned short u16;
typedef signed short s16;
typedef signed int s32;

typedef struct Node80223194 {
    unsigned char pad_00[0x10];
    u16 mask_10;
    u16 id_12;
    s16 status_14;
    unsigned char pad_16[0x1A];
    struct Node80223194 *next_30;
} Node80223194;

extern Node80223194 *collision_volume_list;
extern s32 collision_lists_touch(Node80223194 *excluded, Node80223194 *candidate);

Node80223194 *collision_list_find_touching_mask(u16 mask, Node80223194 *excluded)
{
    Node80223194 *candidate = collision_volume_list;

    while (candidate != 0) {
        if (candidate != excluded && candidate->status_14 >= 0 &&
            mask == (mask & candidate->mask_10) &&
            collision_lists_touch(excluded, candidate) == 1) {
            return candidate;
        }
        candidate = candidate->next_30;
    }
    return 0;
}

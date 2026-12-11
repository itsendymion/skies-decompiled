typedef signed short s16;
typedef signed int s32;

typedef struct CollisionListTouchNotifyNode CollisionListTouchNotifyNode;
typedef s32 (*NodeCallback8022300C)(CollisionListTouchNotifyNode *, CollisionListTouchNotifyNode *);

struct CollisionListTouchNotifyNode {
    NodeCallback8022300C callback_00;
    unsigned char pad_04[0x10];
    s16 status_14;
    unsigned char pad_16[0x1A];
    CollisionListTouchNotifyNode *next_30;
};

extern CollisionListTouchNotifyNode *collision_volume_list;
extern s32 collision_lists_touch(CollisionListTouchNotifyNode *source, CollisionListTouchNotifyNode *candidate);

CollisionListTouchNotifyNode *collision_list_touch_notify(CollisionListTouchNotifyNode *source)
{
    CollisionListTouchNotifyNode *candidate = collision_volume_list;

    while (candidate != 0) {
        if (candidate != source && candidate->status_14 >= 0 &&
            collision_lists_touch(source, candidate) == 1) {
            if (source->callback_00 != 0) {
                if (source->callback_00(source, candidate) != 0) {
                    source->status_14 |= 0x4000;
                }
            } else {
                source->status_14 |= 0x4000;
            }

            if (candidate->callback_00 != 0) {
                if (candidate->callback_00(candidate, source) != 0) {
                    candidate->status_14 |= 0x4000;
                }
            } else {
                candidate->status_14 |= 0x4000;
            }
            return candidate;
        }
        candidate = candidate->next_30;
    }
    return 0;
}

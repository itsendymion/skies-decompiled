typedef signed int s32;
typedef unsigned int u32;

typedef struct Fn801DDC48Entry {
    char pad_00[8];
    void *field_08;
} Fn801DDC48Entry;

typedef struct Fn801DDC48Resource {
    Fn801DDC48Entry *entries_00;
    u32 count_04;
} Fn801DDC48Resource;

#pragma scheduling off

/*
 * Returns 1 when both resources have the same entry count and every
 * entry pair has an equal, non-null +0x08 word (empty resources match).
 */
s32 texture_slot_compare_lists(Fn801DDC48Resource *arg0, Fn801DDC48Resource *arg1) {
    u32 count;
    Fn801DDC48Entry *left;
    Fn801DDC48Entry *right;
    void *value;
    s32 result;

    count = arg0->count_04;
    if (count == arg1->count_04) {
        left = arg0->entries_00;
        result = 1;
        right = arg1->entries_00;
        while ((s32)count > 0) {
            value = left->field_08;
            if ((value == 0) || (value != right->field_08)) {
                result = 0;
                break;
            }
            left++;
            right++;
            count--;
        }

        return result;
    }

    return 0;
}

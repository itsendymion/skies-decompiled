typedef unsigned char u8;

#pragma scheduling off
/* Returns the first child task in the slot list whose state (+0x19) is 3
 * (finished), so a spawner can reuse it; null when there is none. */
u8 *slot_list_find_finished(u8 ***root, int count) {
    u8 **cursor;

    if (root == 0) {
        return 0;
    }

    cursor = *root;
    while (count > 0) {
        if (*cursor != 0) {
            if ((*cursor)[0x19] == 3) {
                return *cursor;
            }
        }
        cursor++;
        count--;
    }

    return 0;
}
#pragma scheduling reset

typedef unsigned char u8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct PacketRecord {
    s16 count;
    s16 type;
    s16 value;
    s16 next;
} PacketRecord;

extern void *command_record_find_key(void *record, s16 value);
extern void words_copy_block(void *dst, void *src, u32 size);
extern s32 route_points_morph_step(void *arg0);

/* Sequence step 1 of route_path_task: with a type-2 record matching the current
   point list and a type-5 record, snaps the points to record 2 and targets
   record 5 (snap when the task state is 0, else interpolate, state 3). */
void route_sequence_snap_points(void *arg0, void *arg1) {
    s32 matched = 0;
    PacketRecord *record = 0;
    void *data = *(void **)((u8 *)arg1 + 0x1C8);

    if (data != 0) {
        u8 *base = *(u8 **)((u8 *)data + 0x10);

        if (*(s32 *)base > 8) {
            record = command_record_find_key(base + 0x24, 2);
        }
    }

    if (record != 0) {
        s16 value = record->value;
        s32 found;
        s16 count = record->count;

        *(s32 *)((u8 *)arg1 + 0x264) = *(s32 *)((u8 *)arg1 + 0x20C) = (found = 0);

        /* Record size in words must match its point count. */
        if (count == (u32)((value * 8) + 4) >> 2) {
            void *current = *(void **)((u8 *)arg1 + 0x260);

            if (current != 0 && *(s32 *)current == record->value) {
                *(s32 *)((u8 *)arg1 + 0x20C) = record->next;
                *(u32 *)((u8 *)arg1 + 0x264) = (u32)&record->value;
                found = 1;
            }
        }
        matched = found;
    }

    data = *(void **)((u8 *)arg1 + 0x1C8);
    record = 0;
    if (data != 0) {
        u8 *base = *(u8 **)((u8 *)data + 0x10);

        if (*(s32 *)base > 8) {
            record = command_record_find_key(base + 0x24, 5);
        }
    }

    if (matched != 0 && record != 0) {
        u32 *current = *(u32 **)((u8 *)arg1 + 0x260);
        void *stored = *(void **)((u8 *)arg1 + 0x264);

        /* Copy the type-2 points (x/y pairs) into the current list. */
        words_copy_block(current + 1, (u8 *)stored + 4, *current << 3);
        *(u32 *)((u8 *)arg1 + 0x264) = (u32)&record->value;

        if (*(u8 *)((u8 *)arg0 + 0x19) == 0) {
            *(u32 *)((u8 *)arg1 + 0x20C) = 1;
            route_points_morph_step(arg1);
            *(u8 *)((u8 *)arg0 + 0x19) = 1;
        } else {
            /* Flag 8: route_path_update interpolates; +0x20A = state afterwards. */
            *(u32 *)((u8 *)arg1 + 0x188) |= 8;
            *(s16 *)((u8 *)arg1 + 0x20A) = 1;
            *(u8 *)((u8 *)arg0 + 0x19) = 3;
        }
    } else {
        *(u8 *)((u8 *)arg0 + 0x19) = 1;
    }
}

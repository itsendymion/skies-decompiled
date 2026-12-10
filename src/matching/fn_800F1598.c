typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

extern void *object_command_record_next(void *record, s16 value);
extern s32 route_actor_message_handler(void *owner, s16 type, s16 value, void *payload);

/* Walks the route's setup records and dispatches every type except 0/2/3 to
   route_actor_message_handler; stops at type 0, at the end or on a 0 result. Returns the
   last result. */
s32 route_setup_packets_dispatch(void *owner) {
    s32 remaining;
    s8 *record;
    s32 result = 0;
    void *data = *(void **)((s8 *)owner + 0x1C8);

    if (data != 0) {
        s8 *base = *(s8 **)((s8 *)data + 0x10);

        if (*(s32 *)base > 8) {
            remaining = *(s32 *)base - 8;
            record = base + 0x24;

            for (;;) {
                s16 type = *(s16 *)(record + 2);

                if (type == 0) {
                    break;
                }

                {
                    s16 value = *(s16 *)record;

                    /* Types 2 and 3 are consumed later (route_sequence_snap_points). */
                    if (type != 2 && type != 3) {
                        result = route_actor_message_handler(owner, type, value, record + 4);
                    }

                    record = object_command_record_next(record, (s16)remaining);
                    remaining -= value + 1;
                }

                if (remaining <= 0) {
                    break;
                }

                if (result == 0) {
                    break;
                }
            }
        }
    }

    return result;
}

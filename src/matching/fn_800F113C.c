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

typedef struct MatchState {
    s32 found;
    s16 count;
    s16 value;
} MatchState;

extern void *command_record_find_key(void *record, s16 value);
extern s32 route_points_morph_step(void *arg0);

void route_sequence_match_packet(void *arg0, void *arg1) {
    s32 matched = 0;
    PacketRecord *record = 0;
    void *data = *(void **)((u8 *)arg1 + 0x1C8);

    if (data != 0) {
        u8 *base = *(u8 **)((u8 *)data + 0x10);

        if (*(s32 *)base > 8) {
            record = command_record_find_key(base + 0x24, 3);
        }
    }

    if (record != 0) {
        MatchState state;

        state.found = 0;
        state.count = record->count;
        state.value = record->value;

        *(s32 *)((u8 *)arg1 + 0x20C) = state.found;
        *(s32 *)((u8 *)arg1 + 0x264) = state.found;

        if (state.count == (u32)((state.value * 8) + 4) >> 2) {
            void *current = *(void **)((u8 *)arg1 + 0x260);

            if (current != 0 && *(s32 *)current == record->value) {
                *(s32 *)((u8 *)arg1 + 0x20C) = record->next;
                *(u32 *)((u8 *)arg1 + 0x264) = (u32)&record->value;
                state.found = 1;
            }
        }
        matched = state.found;
    }

    if (matched != 0) {
        if (*(u8 *)((u8 *)arg0 + 0x19) == 0) {
            *(u32 *)((u8 *)arg1 + 0x20C) = 1;
            route_points_morph_step(arg1);
            *(u8 *)((u8 *)arg0 + 0x19) = 2;
        } else {
            *(u32 *)((u8 *)arg1 + 0x188) |= 8;
            *(s16 *)((u8 *)arg1 + 0x20A) = 2;
            *(u8 *)((u8 *)arg0 + 0x19) = 3;
        }
    } else {
        *(u8 *)((u8 *)arg0 + 0x19) = 2;
    }
}

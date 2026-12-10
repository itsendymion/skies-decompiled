typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct Fn8015E470Query {
    s32 kind_00;
    s32 id_04;
    u32 flags_08;
    s32 pad_0C;
} Fn8015E470Query;

typedef struct Fn8015E470Data {
    u8 pad_00[0x1C];
    void *threshold_1C;
} Fn8015E470Data;

typedef struct Fn8015E470Found {
    u8 pad_00[8];
    u32 index_08;
    Fn8015E470Data *data_0C;
} Fn8015E470Found;

typedef struct Fn8015E470Target {
    u8 pad_00[0x0E];
    s16 state_0E;
    void *mode_10;
    s16 id_14;
    s16 value_16;
} Fn8015E470Target;

typedef struct Fn8015E470Owner {
    u8 pad_00[0x1D8];
    Fn8015E470Target *target_1D8;
} Fn8015E470Owner;

extern s32 actor_placement_record_match(void *entry);
extern Fn8015E470Found *field_record_find_matching_below(void *match, Fn8015E470Query *query, s32 cursor);
/* route_threshold_compare is the route threshold compare `int (int mode, int value,
   int threshold)`; the pointer-typed parameters here are word-sized
   carriers only. */
extern s32 route_threshold_compare(void *mode, s32 value, void *threshold);

void actor_target_resolve_placement(Fn8015E470Owner *owner)
{
    Fn8015E470Query second;
    Fn8015E470Query first;
    Fn8015E470Query third;
    Fn8015E470Target *target;
    Fn8015E470Found *found;
    s32 cursor;
    s32 missFirst;
    s32 missSecond;
    s32 missThird;
    s16 state;
    s32 result;

    cursor = 0xFFFF;
    missThird = 0;
    missSecond = 0;
    missFirst = 0;
    target = owner->target_1D8;
    first.kind_00 = second.kind_00 = third.kind_00 = 7;
    first.id_04 = second.id_04 = third.id_04 = target->id_14;
    first.flags_08 = 0x40000;
    second.flags_08 = 0;
    third.flags_08 = 0x10000;
    do {
        found = field_record_find_matching_below(actor_placement_record_match, &first, cursor);
        if (found != 0) {
            result = route_threshold_compare(target->mode_10, target->value_16, found->data_0C->threshold_1C);
            state = 1;
            if (result == 1) {
                state = 2;
            }
            target->state_0E = state;
            cursor = (u16)found->index_08 - 1;
        } else {
            missFirst++;
        }
        found = field_record_find_matching_below(actor_placement_record_match, &second, cursor);
        if (found != 0) {
            result = route_threshold_compare(target->mode_10, target->value_16, found->data_0C->threshold_1C);
            state = 1;
            if (result == 1) {
                state = 2;
            }
            target->state_0E = state;
            cursor = (u16)found->index_08 - 1;
        } else {
            missSecond++;
        }
        found = field_record_find_matching_below(actor_placement_record_match, &third, cursor);
        if (found != 0) {
            result = route_threshold_compare(target->mode_10, target->value_16, found->data_0C->threshold_1C);
            state = 2;
            if (result == 1) {
                state = 1;
            }
            target->state_0E = state;
            cursor = (u16)found->index_08 - 1;
        } else {
            missThird++;
        }
    } while (missFirst == 0 || missSecond == 0 || missThird == 0);
}

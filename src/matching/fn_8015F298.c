typedef int s32;
typedef unsigned int u32;

typedef struct ActorPlacementRecordMatchRecord {
    u32 kind_00;
    u32 id_04;
    u32 packed_08;
} ActorPlacementRecordMatchRecord;

/*
 * Pool-walker predicate for actor_target_resolve_placement: true when both records are kind 7
 * with the same id and the same high half of packed_08 (the low half is the
 * priority field_record_find_matching_below orders by).
 */
s32 actor_placement_record_match(ActorPlacementRecordMatchRecord* lhs, ActorPlacementRecordMatchRecord* rhs) {
    if (lhs->kind_00 != rhs->kind_00) {
        goto fail;
    }
    if (lhs->kind_00 != 7) {
        goto fail;
    }
    if (lhs->id_04 != rhs->id_04) {
        goto fail;
    }
    if ((lhs->packed_08 & 0xFFFF0000) != (rhs->packed_08 & 0xFFFF0000)) {
        goto fail;
    }

    return 1;

fail:
    return 0;
}

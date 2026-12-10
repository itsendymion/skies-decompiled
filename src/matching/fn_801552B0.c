typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;

typedef struct InputTriplet {
    u32 first;
    u32 second;
    u32 timer;
} InputTriplet;

typedef struct InputPair {
    u32 first;
    u32 second;
} InputPair;

typedef struct QueueEntry {
    u8 first;
    u8 second;
    u16 timer;
} QueueEntry;

typedef struct Payload {
    u32 owner;
    u32 field_04;
    u16 index;
    u16 count;
    u32 field_0C;
    s32 field_10;
    u32 field_14;
    u32 field_18;
    u8 active;
    u8 field_1D;
    u8 current_first;
    u8 current_second;
    u8 field_20;
    u8 pad_21[3];
    QueueEntry entries[31];
    InputPair pairs[31];
    u8 tail[0xA0];
} Payload;

typedef struct Owner {
    u8 pad_00[0x18];
    u8 flags;
    u8 pad_19[0x0B];
    Payload *payload;
} Owner;

extern s32 rumble_channel_available(s32 value);
extern Owner *task_create_payload_after_parent(void *owner, void (*callback)(Owner *), u32 size);
extern void *arena_allocate_counted_list0(s32 heap, u32 size);
extern void ship_rumble_sequence_step(Owner *owner);
extern void *task_layer6;

Owner *ship_timed_queue_task_create(void *owner, const InputTriplet *triplets,
                   const InputPair *pairs) {
    Owner *result;
    void *raw_payload;
    s32 count;
    Payload *payload;
    QueueEntry *destination;
    InputPair *pair_destination;

    if (rumble_channel_available((s32)owner) == 0) {
        return 0;
    }

    result = task_create_payload_after_parent(task_layer6, ship_rumble_sequence_step, 0x28);
    if (result == 0) {
        return 0;
    }

    raw_payload = arena_allocate_counted_list0(1, 0x198);
    result->payload = raw_payload;
    if (raw_payload == 0) {
        result->flags |= 0x40;
        return 0;
    }

    payload = result->payload;
    payload->owner = (u32)owner;
    payload->index = 0;
    payload->field_0C = 0;
    payload->field_04 = 0;
    for (count = 0, destination = payload->entries,
         pair_destination = payload->pairs;
         count < 31; count++) {
        destination->first = (u8)triplets->first;
        destination->second = (u8)triplets->second;
        destination->timer = (u16)triplets->timer;
        pair_destination->first = pairs->first;
        pair_destination->second = pairs->second;
        if (destination->timer == 0) {
            payload->field_10 = (s32)(signed char)destination->second;
            payload->count = (u16)(count + 1);
            break;
        }
        destination++;
        triplets++;
        pair_destination++;
        pairs++;
    }

    if (count >= 31) {
        destination[-1].timer = 0;
        payload->count = 31;
        payload->field_10 = (s32)(signed char)destination[-1].second;
    }

    payload->active = 1;
    payload->field_1D = 0;
    payload->field_20 = 0;
    payload->current_first = payload->entries[0].first;
    payload->current_second = payload->entries[0].second;
    return result;
}

typedef signed char s8;

typedef struct Fn8003EB1CPayload {
    s8 index_00;
    char pad_01[0x17];
} Fn8003EB1CPayload;

typedef struct Fn8003EB1CTask {
    char pad_00[0x18];
    unsigned char flags_18;
    char pad_19[0x0B];
    Fn8003EB1CPayload *payload_24;
} Fn8003EB1CTask;

typedef struct Fn8003EB1CSlot {
    void *resource_00;
    char state_04;
    char pad_05[0x0B];
} Fn8003EB1CSlot;

typedef struct Fn8003EB1CGlobal {
    char pad_00[0xCC];
    Fn8003EB1CSlot slots[2];
} Fn8003EB1CGlobal;

extern Fn8003EB1CGlobal battle_state;
extern int sound_handle_is_playing(void *resource);

void battle_stream_wait_cached(Fn8003EB1CTask *task) {
    Fn8003EB1CSlot *slots =
        ((Fn8003EB1CGlobal *)&battle_state)->slots;
    Fn8003EB1CPayload *payload = task->payload_24;

    if (slots[(s8)payload->index_00].resource_00 != 0) {
        if (sound_handle_is_playing(slots[(s8)payload->index_00].resource_00) == 0) {
            Fn8003EB1CGlobal *global = &battle_state;

            slots[(s8)payload->index_00].resource_00 = 0;
            global->slots[(s8)payload->index_00].state_04 = -1;
        }
    }

    if (slots[(s8)payload->index_00].resource_00 == 0) {
        task->flags_18 |= 0x40;
    }
}

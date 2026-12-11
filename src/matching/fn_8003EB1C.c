typedef signed char s8;

typedef struct BattleStreamWaitCachedPayload {
    s8 index_00;
    char pad_01[0x17];
} BattleStreamWaitCachedPayload;

typedef struct BattleStreamWaitCachedTask {
    char pad_00[0x18];
    unsigned char flags_18;
    char pad_19[0x0B];
    BattleStreamWaitCachedPayload *payload_24;
} BattleStreamWaitCachedTask;

typedef struct BattleStreamWaitCachedSlot {
    void *resource_00;
    char state_04;
    char pad_05[0x0B];
} BattleStreamWaitCachedSlot;

typedef struct BattleStreamWaitCachedGlobal {
    char pad_00[0xCC];
    BattleStreamWaitCachedSlot slots[2];
} BattleStreamWaitCachedGlobal;

extern BattleStreamWaitCachedGlobal battle_state;
extern int sound_handle_is_playing(void *resource);

void battle_stream_wait_cached(BattleStreamWaitCachedTask *task) {
    BattleStreamWaitCachedSlot *slots =
        ((BattleStreamWaitCachedGlobal *)&battle_state)->slots;
    BattleStreamWaitCachedPayload *payload = task->payload_24;

    if (slots[(s8)payload->index_00].resource_00 != 0) {
        if (sound_handle_is_playing(slots[(s8)payload->index_00].resource_00) == 0) {
            BattleStreamWaitCachedGlobal *global = &battle_state;

            slots[(s8)payload->index_00].resource_00 = 0;
            global->slots[(s8)payload->index_00].state_04 = -1;
        }
    }

    if (slots[(s8)payload->index_00].resource_00 == 0) {
        task->flags_18 |= 0x40;
    }
}

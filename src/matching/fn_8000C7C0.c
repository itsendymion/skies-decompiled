typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;

typedef struct CommandRecord {
    s16 type;
    char pad_02[0xA];
    void *payload;
} CommandRecord;

typedef struct CommandBuffer {
    u32 count;
    CommandRecord records[1];
} CommandBuffer;

typedef struct CommandState {
    char pad_00[0x24];
    void *payload_end;
} CommandState;

extern CommandState battle_stage_state;
extern void battle_stage_run_command_list(CommandRecord *records);

void battle_stage_layout_command_buffer(int mode, CommandBuffer *buffer) {
    u32 count;
    u8 index;
    CommandRecord *records;
    u8 *payload;

    payload = (u8 *)buffer->records;
    index = 0;
    records = buffer->records;
    count = buffer->count;
    payload += (count + 1) * sizeof(CommandRecord);

    while (index < count) {
        CommandRecord *record = &records[index];
        record->payload = payload;

        switch (record->type) {
        case 0:
            payload += 0x4C;
            break;
        case 1:
            payload += 0xD0;
            break;
        case 2:
            payload += 0x44;
            break;
        case 3:
            payload += 0x08;
            break;
        case 4:
            payload += 0x18;
            break;
        case 6:
            payload += 0x10;
            break;
        case 7:
            payload += 0x14;
            break;
        case 8:
            payload += 0x14;
            break;
        case 9:
            payload += 0x0C;
            break;
        case 10:
            payload += 0x18;
            break;
        case 11:
            payload += 0x18;
            break;
        }
        index++;
    }

    if (mode == 1) {
        battle_stage_state.payload_end = payload;
    }

    battle_stage_run_command_list(records);
}

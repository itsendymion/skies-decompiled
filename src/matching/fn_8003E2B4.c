typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleStvLoadTaskPayload {
    u32 flags_00;
    u8 pad_04[4];
    void *operation_08;
    u8 pad_0C[0x20];
    char name_2c[0x40];
    char names_6c[2][0x10];
    s16 index_8c;
    u8 pad_8e[0x0E];
    void *resource_9c;
} BattleStvLoadTaskPayload;

typedef struct BattleStvLoadTaskTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    BattleStvLoadTaskPayload *payload_24;
} BattleStvLoadTaskTask;

typedef struct BattleStvLoadTaskGlobals {
    u8 pad_00[0x6C];
    u32 flags_6c;
    u32 pad_70;
    u32 sizes_74[2];
    void *resources_7c[2];
    char names_84[16][0x20];
} BattleStvLoadTaskGlobals;

extern BattleStvLoadTaskGlobals battle_state;
extern char battle_stv_path_format[];

extern int file_request_is_complete(void *operation);
extern void *file_request_take_result(void *operation);
extern void *file_request_queue_read(char *name);
extern void sound_track_load_and_wait(char *name, void *resource, int size);
extern void fn_8025CB24(char *dst, const char *format, ...);
extern char *fn_8025F120(char *dst, const char *src);

void battle_stv_load_task(BattleStvLoadTaskTask *task) {
    BattleStvLoadTaskPayload *payload = task->payload_24;

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
    case 1:
        fn_8025CB24(payload->name_2c, battle_stv_path_format,
                    payload->names_6c[payload->index_8c]);
        payload->operation_08 = file_request_queue_read(payload->name_2c);
        task->state_19 = 2;
        break;

    case 2:
        if (file_request_is_complete(payload->operation_08) == 1) {
            payload->resource_9c = file_request_take_result(payload->operation_08);
            battle_state.resources_7c[payload->index_8c] = payload->resource_9c;
            battle_state.sizes_74[payload->index_8c] = 0x20;
            fn_8025F120(battle_state.names_84[payload->index_8c], payload->name_2c);

            if ((payload->flags_00 & 0x80000000U) != 0) {
                sound_track_load_and_wait(payload->name_2c, payload->resource_9c, 0x20);

                if ((payload->flags_00 & 0x40000000U) != 0 && payload->index_8c == 0) {
                    payload->index_8c++;
                    task->state_19 = 1;
                } else {
                    task->state_19 = 3;
                }
            } else {
                if ((payload->flags_00 & 0x40000000U) != 0 && payload->index_8c == 0) {
                    payload->index_8c++;
                    task->state_19 = 1;
                } else {
                    task->state_19 = 3;
                }
            }
        }
        break;

    case 3:
        battle_state.flags_6c = battle_state.flags_6c << 1 >> 1;
        task->flags_18 |= 0x40;
        break;
    }
}

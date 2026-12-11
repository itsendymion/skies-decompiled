typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleLoaderFetchModelArchivesTaskPayload {
    char pad_00[8];
    void *field_08;
    char pad_0C[0x80];
    s16 field_8C;
    char pad_8E[6];
    void *field_94;
    s16 field_98;
    s16 field_9A;
    void *field_9C;
    s16 field_A0;
    char pad_A2[2];
    void *field_A4;
} BattleLoaderFetchModelArchivesTaskPayload;

typedef struct BattleLoaderFetchModelArchivesTaskObject {
    char pad_00[0x18];
    u8 field_18;
    u8 field_19;
    char pad_1A[0x0A];
    BattleLoaderFetchModelArchivesTaskPayload *payload;
} BattleLoaderFetchModelArchivesTaskObject;

extern s32 battle_state[];
extern char battle_action_archive_format[];
extern char battle_action_archive_plain_format[];

extern void battle_character_action_archive_name(void *arg0, s16 arg1, s16 arg2, void *out);
extern void battle_string_strip_extension(void *arg0);
extern int file_exists_on_disc(const char *text);
extern void *file_request_queue_read(const char *text);
extern int file_request_is_complete(void *handle);
extern void *file_request_take_result(void *handle);
extern int battle_resource_block_keys_unique(void *resource);
extern int battle_archive_load_next_run(void *resource, void *out, int count, void *next);
extern int battle_archive_load_next_few(void *resource, void *out, void *cursor, int count);
extern void arena_free_list0_clone(void *resource);
extern int fn_8025CB24(char *destination, const char *format, ...);

void battle_loader_fetch_model_archives_task(BattleLoaderFetchModelArchivesTaskObject *object) {
    BattleLoaderFetchModelArchivesTaskPayload *payload;
    void *next;
    char result[0x20];
    char name[0x40];

    payload = object->payload;
    switch (object->field_19) {
    case 0:
        object->field_19 = 1;
    case 1:
        battle_character_action_archive_name(payload->field_94, payload->field_98, payload->field_9A, result);
        battle_string_strip_extension(result);
        fn_8025CB24(name, battle_action_archive_format, result, payload->field_8C);
        if (file_exists_on_disc(name) == 0 && payload->field_8C == 0) {
            fn_8025CB24(name, battle_action_archive_plain_format, result);
        }
        if (file_exists_on_disc(name) == 0) {
            object->field_19 = 5;
            break;
        }
        payload->field_08 = file_request_queue_read(name);
        object->field_19 = 2;
        break;
    case 2:
        if (file_request_is_complete(payload->field_08) == 1) {
            payload->field_9C = file_request_take_result(payload->field_08);
            if (battle_resource_block_keys_unique(payload->field_9C) != 0) {
                object->field_19 = 3;
                break;
            }
            battle_character_action_archive_name(payload->field_94, payload->field_98, payload->field_9A, result);
            object->field_19 = 4;
        }
        break;
    case 3:
        if (battle_archive_load_next_run(payload->field_9C, &payload->field_A0,
                        0x0A, &next) == 0) {
            payload->field_9C = next;
            arena_free_list0_clone(payload->field_9C);
            payload->field_A0 = 0;
            payload->field_8C++;
            object->field_19 = 1;
        } else {
            payload->field_9C = next;
        }
        break;
    case 4:
        if (battle_archive_load_next_few(payload->field_9C, &payload->field_A4,
                        &payload->field_A0, 0x0A) == 0) {
            arena_free_list0_clone(payload->field_9C);
            payload->field_A0 = 0;
            payload->field_8C++;
            object->field_19 = 1;
        }
        break;
    case 5:
        payload->field_8C = 0;
        object->field_19 = 6;
        break;
    case 6:
        battle_state[0x6C / 4] &= 0x7FFFFFFF;
        object->field_18 |= 0x40;
        break;
    }
}

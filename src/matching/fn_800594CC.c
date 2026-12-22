typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct BattleCharacterReadFilesAheadTask {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *payload_24;
} BattleCharacterReadFilesAheadTask;

typedef struct BattleCharacterReadFilesAheadPayload {
    u8 pad_00[0x10];
    s16 index_10;
    u8 pad_12[0x02];
    void *operation_14;
} BattleCharacterReadFilesAheadPayload;

typedef struct BattleCharacterReadFilesAheadGlobal {
    u8 pad_00[0x6C];
    u32 flags_6C;
    u8 pad_70[0x88];
    void *resource_F8;
    void *resource_FC;
    void *resource_100;
    void *resource_104;
} BattleCharacterReadFilesAheadGlobal;

typedef struct BattleCharacterReadFilesAheadTableState {
    u8 pad_00[0x02];
    s16 value_02;
} BattleCharacterReadFilesAheadTableState;

typedef struct BattleCharacterReadFilesAheadTableObject {
    u8 pad_00[0x24];
    BattleCharacterReadFilesAheadTableState *state_24;
} BattleCharacterReadFilesAheadTableObject;

extern BattleCharacterReadFilesAheadTableObject *battle_piece_tasks[];
extern BattleCharacterReadFilesAheadGlobal battle_state;
extern const char battle_chara_file_format[];
__declspec(section ".sdata2") extern const char battle_character_read_files_ahead_format[];

extern void battle_resource_directory_prefix(char *out, BattleCharacterReadFilesAheadPayload *payload);
extern int file_request_is_complete(void *operation);
extern void *file_request_take_result(void *operation);
extern void *file_request_queue_read(const char *path);
extern s16 battle_action_id_range_group(s16 value);
extern int file_exists_on_disc(const char *text);
extern int fn_8025CB24(char *out, const char *format, ...);
extern char *fn_8025F120(char *out, const char *in);
extern void battle_string_strip_extension(char *text);
extern void battle_archive_load_all_models(void *resource);
extern void arena_free_list0_clone(void *resource);

void battle_character_read_files_ahead(BattleCharacterReadFilesAheadTask *task) {
    BattleCharacterReadFilesAheadPayload *payload = task->payload_24;
    const char *format = battle_chara_file_format;
    char scratch[0x10];
    char name[0x40];
    char path[0x40];

    switch (task->state_19) {
    case 0:
        if (battle_piece_tasks[payload->index_10] != 0) {
            battle_resource_directory_prefix(scratch, payload);
            fn_8025CB24(name, battle_character_read_files_ahead_format, scratch, payload);
            payload->operation_14 = file_request_queue_read(name);
            task->state_19 = 1;
        } else {
            task->state_19 = 6;
        }
        break;
    case 1:
        if (file_request_is_complete(payload->operation_14) == 1) {
            battle_state.resource_F8 = file_request_take_result(payload->operation_14);
            fn_8025F120(path, (char *)payload);
            battle_string_strip_extension(path);
            fn_8025CB24(name, format + 0x18, path);
            payload->operation_14 = file_request_queue_read(name);
            task->state_19 = 2;
        }
        break;
    case 2:
        if (file_request_is_complete(payload->operation_14) == 1) {
            battle_state.resource_FC = file_request_take_result(payload->operation_14);
            fn_8025F120(path, (char *)payload);
            battle_string_strip_extension(path);
            fn_8025CB24(name, format + 0x28, path);
            payload->operation_14 = file_request_queue_read(name);
            task->state_19 = 3;
        }
        break;
    case 3:
        if (file_request_is_complete(payload->operation_14) == 1) {
            BattleCharacterReadFilesAheadTableObject *object;

            battle_state.resource_100 = file_request_take_result(payload->operation_14);
            object = battle_piece_tasks[payload->index_10];
            if (object != 0) {
                fn_8025CB24(path, format + 0x38,
                            battle_action_id_range_group(object->state_24->value_02));
                fn_8025CB24(name, format + 0x48, path);
                if (file_exists_on_disc(name) == 0) {
                    task->state_19 = 5;
                    break;
                }
                payload->operation_14 = file_request_queue_read(name);
                task->state_19 = 4;
            } else {
                task->state_19 = 6;
            }
        }
        break;
    case 4:
        if (file_request_is_complete(payload->operation_14) == 1) {
            battle_state.resource_104 = file_request_take_result(payload->operation_14);
            battle_archive_load_all_models(battle_state.resource_104);
            arena_free_list0_clone(battle_state.resource_104);
            task->state_19 = 5;
        }
        break;
    case 5:
    case 6:
        battle_state.flags_6C &= ~0x80000000u;
        task->flags_18 |= 0x40;
        return;
    default:
        break;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;

typedef struct Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    void *payload_24;
} Task;

typedef struct WaitInfo {
    u8 pad_00[0x14];
    s16 ready_14;
    s16 value_16;
    s16 value_18;
} WaitInfo;

typedef struct ObjectState {
    s16 value_00;
    s16 value_02;
    u8 pad_04[0x1E];
    s16 slot_22;
} ObjectState;

typedef struct Object {
    u8 pad_00[0x24];
    ObjectState *state_24;
} Object;

typedef struct PlayerData {
    s8 index_00;
    u8 pad_01[0x1DB];
    void *resource_1DC;
} PlayerData;

typedef struct PlayerOwner2 {
    u8 pad_00[0x4C];
    PlayerData *data_4C;
} PlayerOwner2;

typedef struct PlayerOwner {
    u8 pad_00[0x24];
    PlayerOwner2 *owner_24;
} PlayerOwner;

typedef struct Payload {
    s8 slot_00;
    s8 player_01;
    u8 pad_02[0x02];
    PlayerOwner *owner_04;
    s16 progress_08;
    char name_0A[0x12];
    void *operation_1C;
    WaitInfo *wait_20;
} Payload;

typedef struct SlotRecord {
    u8 pad_00[0x04];
    s8 slot_04;
    u8 pad_05[0x0B];
} SlotRecord;

typedef struct GlobalState {
    u8 pad_00[0x08];
    Object *object_08;
    u8 pad_0C[0x04];
    void *field_10;
    u8 pad_14[0xE4];
    void *resource_F8;
    void *resource_FC;
    void *resource_100;
    void *resource_104;
    u8 pad_108[0x7C];
    void *field_184;
    u8 pad_188[0x3C];
    s32 pending_1C4;
} GlobalState;

extern Object *battle_piece_tasks[];
extern SlotRecord battle_slots[];
extern GlobalState battle_state;
extern Task *battle_debug_root;
extern s16 battle_slot_wait_bits;
extern const char battle_chara_file_format[];
__declspec(section ".sdata2") extern const char battle_character_read_files_ahead_format[];

extern s32 battle_character_model_name_format(char *out, s16, s16);
extern s32 battle_resource_node_name_exists(const char *);
extern void battle_character_load_records(const char *, const char *);
extern s8 battle_table_first_null_slot(void);
extern void battle_character_attach_records(const char *, const char *);
extern void battle_resource_directory_prefix(char *, const char *);
extern s32 file_request_is_complete(void *);
extern void *file_request_take_result(void *);
extern void *file_request_queue_read(const char *);
extern s16 battle_action_id_range_group(s16);
extern s32 file_exists_on_disc(const char *);
extern s32 fn_8025CB24(char *, const char *, ...);
extern char *fn_8025F120(char *, const char *);
extern void battle_string_strip_extension(char *);
extern void battle_archive_load_all_models(void *);
extern void arena_free_list0_clone(void *);
extern Object *battle_character_find_by_id(u8);
extern void battle_match_dispatch_list_nodes(Object *, s32, s32, void *, void *);
extern s16 battle_resources_pending_total(s32);

void battle_command_call_chara_task(Task *task) {
    Payload *payload = task->payload_24;
    const char *format = battle_chara_file_format;
    char scratch[0x10];
    char name[0x40];
    char path[0x40];

    switch (task->state_19) {
    case 0: {
        PlayerData *player = payload->owner_04->owner_24->data_4C;
        payload->player_01 = player->index_00;
        if (player->resource_1DC != 0) {
            Object *object;
            battle_slot_wait_bits |= 1 << player->index_00;
            payload->slot_00 = battle_slots[player->index_00].slot_04;
            object = battle_piece_tasks[payload->slot_00];
            if (object != 0) {
                battle_character_model_name_format(payload->name_0A, object->state_24->value_02,
                            object->state_24->value_00);
            }
        } else {
            battle_character_model_name_format(payload->name_0A, payload->wait_20->value_18,
                        payload->wait_20->value_16);
        }
        if (battle_resource_node_name_exists(payload->name_0A) != 0 || battle_debug_root != 0) {
            task->state_19 = 3;
        } else {
            task->state_19 = 12;
        }
        break;
    }
    case 3:
        if (payload->progress_08 >= payload->wait_20->ready_14) {
            if (battle_debug_root != 0) {
                ObjectState *state = ((Object *)battle_debug_root)->state_24;
                if (state->slot_22 < 8) {
                    battle_character_load_records(format + 0x54, payload->name_0A);
                    state->slot_22 = battle_table_first_null_slot();
                    payload->slot_00 = state->slot_22 - 1;
                    task->state_19 = 1;
                } else {
                    task->state_19 = 0xFA;
                }
            } else {
                Object *object = battle_piece_tasks[payload->slot_00];
                if (object != 0) {
                    if (battle_character_model_name_format(payload->name_0A,
                                    object->state_24->value_02,
                                    object->state_24->value_00) != 0) {
                        battle_state.object_08 = object;
                        battle_character_attach_records(format + 0x54, payload->name_0A);
                    }
                    task->state_19 = 4;
                } else {
                    task->state_19 = 0xFA;
                }
            }
        }
        break;
    case 6:
        if (payload->progress_08 >= payload->wait_20->ready_14) {
            if (battle_piece_tasks[payload->slot_00] != 0) {
                battle_resource_directory_prefix(scratch, payload->name_0A);
                fn_8025CB24(name, battle_character_read_files_ahead_format, scratch, payload->name_0A);
                payload->operation_1C = file_request_queue_read(name);
                task->state_19 = 7;
            } else {
                task->state_19 = 0xFA;
            }
        }
        break;
    case 7:
        if (file_request_is_complete(payload->operation_1C) == 1) {
            battle_state.resource_F8 = file_request_take_result(payload->operation_1C);
            fn_8025F120(path, payload->name_0A);
            battle_string_strip_extension(path);
            fn_8025CB24(name, format + 0x18, path);
            payload->operation_1C = file_request_queue_read(name);
            task->state_19 = 8;
        }
        break;
    case 8:
        if (file_request_is_complete(payload->operation_1C) == 1) {
            battle_state.resource_FC = file_request_take_result(payload->operation_1C);
            fn_8025F120(path, payload->name_0A);
            battle_string_strip_extension(path);
            fn_8025CB24(name, format + 0x28, path);
            payload->operation_1C = file_request_queue_read(name);
            task->state_19 = 9;
        }
        break;
    case 9:
        if (file_request_is_complete(payload->operation_1C) == 1) {
            Object *object;
            battle_state.resource_100 = file_request_take_result(payload->operation_1C);
            object = battle_piece_tasks[payload->slot_00];
            if (object != 0) {
                fn_8025CB24(path, format + 0x38,
                            battle_action_id_range_group(object->state_24->value_02));
                fn_8025CB24(name, format + 0x48, path);
                if (file_exists_on_disc(name) == 0) {
                    task->state_19 = 11;
                    break;
                }
                payload->operation_1C = file_request_queue_read(name);
                task->state_19 = 10;
            } else {
                task->state_19 = 0xFA;
            }
        }
        break;
    case 10:
        if (file_request_is_complete(payload->operation_1C) == 1) {
            battle_state.resource_104 = file_request_take_result(payload->operation_1C);
            battle_archive_load_all_models(battle_state.resource_104);
            arena_free_list0_clone(battle_state.resource_104);
            task->state_19 = 11;
        }
        break;
    case 11: {
        Object *object = battle_piece_tasks[payload->slot_00];
        if (object != 0) {
            if (battle_piece_tasks[payload->slot_00] != 0) {
                battle_state.object_08 = object;
                battle_character_attach_records(format + 0x54, payload->name_0A);
            }
            task->state_19 = 4;
        } else {
            task->state_19 = 0xFA;
        }
        break;
    }
    case 12:
        if (payload->progress_08 >= payload->wait_20->ready_14) {
            task->state_19 = 11;
        }
        break;
    case 4:
        task->state_19 = 1;
        break;
    case 1: {
        Object *object = battle_character_find_by_id(payload->slot_00);
        if (object != 0) {
            battle_match_dispatch_list_nodes(object, 0x1E, 0x28, battle_state.field_10,
                        battle_state.field_184);
        }
        if (battle_debug_root != 0) {
            task->state_19 = 0xFA;
        } else {
            task->state_19 = 5;
        }
        break;
    }
    case 5:
        if (battle_resources_pending_total(1) == 0) {
            battle_slot_wait_bits &= ~(1 << payload->player_01);
            task->state_19 = 0xFA;
        }
        break;
    case 0xFA:
        task->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }
    payload->progress_08++;
}

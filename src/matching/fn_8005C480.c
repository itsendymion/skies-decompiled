typedef unsigned char u8;
typedef signed char s8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;

typedef struct Fn8005C480Record {
    u8 kind_00;
    u8 pad_01[0x05];
    s16 type_06;
} Fn8005C480Record;

typedef struct Fn8005C480Model {
    u8 pad_00[0x4C];
    Fn8005C480Record *record_4C;
} Fn8005C480Model;

typedef struct Fn8005C480Object {
    u8 pad_00[0x24];
    Fn8005C480Model *payload_24;
} Fn8005C480Object;

typedef struct Fn8005C480Owner {
    u8 pad_00[0x1C];
    s16 end_1C;
} Fn8005C480Owner;

typedef struct Fn8005C480Payload {
    s16 frame_00;
    s16 slot_02;
    Fn8005C480Object *object_04;
    Fn8005C480Owner *owner_08;
} Fn8005C480Payload;

typedef struct Fn8005C480Node {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn8005C480Payload *payload_24;
} Fn8005C480Node;

typedef struct Fn8005C480Slot {
    u32 handle_00;
    s8 kind_04;
    s8 mode_05;
    s16 type_06;
    u8 pad_08[0x08];
} Fn8005C480Slot;

typedef struct {
    u8 pad_00[0xCC];
    Fn8005C480Slot slots_CC[2];
    u8 pad_EC[0xD8];
    s32 pending_1C4;
} Fn8005C480Globals;

extern Fn8005C480Globals battle_state;

extern void battle_mld_add_reference(s32 kind);
extern void battle_mld_file_id_release(s32 kind);
extern void audio_stream_start_by_handle(u32 handle);
extern s32 sound_handle_is_playing(u32 handle);
extern void sound_request_stop_by_id(u32 handle);
extern void battle_command_task_abort_check(void *owner, u8 *state);

void battle_command_stream_set_task(Fn8005C480Node *node)
{
    Fn8005C480Payload *payload;
    Fn8005C480Record *record;
    s8 i;
    s8 found;
    s32 matched;

    found = -1;
    matched = 0;
    payload = node->payload_24;
    record = payload->object_04->payload_24->record_4C;
    switch (node->state_19) {
    case 0:
        for (i = 0; i < 2; i++) {
            if ((s8)record->kind_00 == battle_state.slots_CC[i].kind_04 && battle_state.slots_CC[i].handle_00 != 0) {
                switch (battle_state.slots_CC[i].mode_05) {
                case 5:
                    if (record->type_06 == 1) {
                        matched = 1;
                    }
                    break;
                default:
                    if (battle_state.slots_CC[i].type_06 == record->type_06) {
                        matched = 1;
                    } else if (record->type_06 == 0x17 && battle_state.slots_CC[i].type_06 == 0x10) {
                        matched = 1;
                    }
                    break;
                }
                if (matched != 0) {
                    found = i;
                    break;
                }
            }
        }
        if (found < 0) {
            node->state_19 = 4;
        } else {
            payload->slot_02 = found;
        }
        break;
    }

    switch (node->state_19) {
    case 0:
        battle_mld_add_reference(1);
        node->state_19 = 1;
        /* fall through */
    case 1:
        if (payload->frame_00 >= payload->owner_08->end_1C) {
            audio_stream_start_by_handle(battle_state.slots_CC[payload->slot_02].handle_00);
            node->state_19 = 3;
        }
        break;
    case 3:
        if (sound_handle_is_playing(battle_state.slots_CC[payload->slot_02].handle_00) == 0) {
            battle_state.slots_CC[payload->slot_02].handle_00 = 0;
            battle_state.slots_CC[payload->slot_02].kind_04 = -1;
            node->state_19 = 250;
        }
        break;
    case 249:
        if (sound_handle_is_playing(battle_state.slots_CC[payload->slot_02].handle_00) != 0) {
            sound_request_stop_by_id(battle_state.slots_CC[payload->slot_02].handle_00);
        }
        battle_state.slots_CC[payload->slot_02].handle_00 = 0;
        battle_state.slots_CC[payload->slot_02].kind_04 = -1;
        /* fall through */
    case 250:
        battle_mld_file_id_release(1);
        /* fall through */
    case 4:
        node->flags_18 |= 0x40;
        battle_state.pending_1C4--;
        return;
    default:
        break;
    }

    payload->frame_00++;
    battle_command_task_abort_check(payload->owner_08, &node->state_19);
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Fn80085ADCRecord {
    char pad_00[0x1C];
    u32 flags_1C;
} Fn80085ADCRecord;

typedef struct Fn80085ADCStatus {
    char pad_00[0x08];
    s8 value_08;
    s8 value_09;
    char pad_0A[6];
} Fn80085ADCStatus;

typedef struct Fn80085ADCData {
    s16 index_00;
    char pad_02[2];
    u32 flags_04;
    char pad_08[0x34];
    s32 value_3C;
} Fn80085ADCData;

typedef struct Fn80085ADCObject Fn80085ADCObject;

struct Fn80085ADCObject {
    void (*callback)(void);
    char pad_04[0x15];
    u8 state_19;
    char pad_1A[0x0A];
    Fn80085ADCData* data_24;
};

extern Fn80085ADCRecord* battle_members[];
extern Fn80085ADCStatus battle_slots[];
extern Fn80085ADCObject* battle_piece_tasks[];

extern int battle_slot_readiness_filter(s16 index, int mode);
extern void battle_slot_pick_idle_state(s16 index, int mode);
extern void battle_slot_state_change(s16 index, int mode);
extern int battle_party_slot_record_value_1c(s16 index);
extern void battle_effect_apply_to_slot(s16 index, int mode, int value);
extern void battle_piece_task_idle_forward(void);

void battle_command_focus(Fn80085ADCObject* object)
{
    s16 index;
    Fn80085ADCData* data = object->data_24;
    index = data->index_00;

    switch (object->state_19) {
    case 0:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 10;
        }
        break;

    case 10:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            battle_slot_state_change(index, 9);
            if ((battle_members[index]->flags_1C & 0x3100) != 0) {
                battle_slots[index].value_08 = 0;
                data->value_3C = 0;
            } else {
                battle_slots[index].value_08 = 1;
                data->value_3C = (s16)battle_party_slot_record_value_1c(index);
            }
            battle_effect_apply_to_slot(index, 15, 101);
            object->state_19 = 1;
        }
        break;

    case 1:
        if (battle_slot_readiness_filter(index, 9) != 0) {
            battle_slot_pick_idle_state(index, 0);
            object->state_19 = 2;
        }
        break;

    case 2:
        if (battle_slot_readiness_filter(index, 0) != 0) {
            data->flags_04 |= 1;
            battle_piece_tasks[index]->callback = battle_piece_task_idle_forward;
            battle_piece_tasks[index]->state_19 = 0;
        }
        break;
    }
}

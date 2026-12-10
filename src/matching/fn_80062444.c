typedef unsigned char u8;
typedef signed short s16;

typedef struct Fn80062444Resource {
    u8 pad_00[6];
    s16 value_06;
} Fn80062444Resource;

typedef struct Fn80062444Inner {
    u8 pad_00[0x4C];
    Fn80062444Resource *value_4C;
} Fn80062444Inner;

typedef struct Fn80062444Context {
    u8 pad_00[0x24];
    Fn80062444Inner *inner_24;
} Fn80062444Context;

typedef struct Fn80062444Payload {
    Fn80062444Context *context_00;
    s16 value_04;
    u8 pad_06[2];
} Fn80062444Payload;

typedef struct Fn80062444Task {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    Fn80062444Payload *payload_24;
} Fn80062444Task;

typedef struct Fn80062444SharedState {
    u8 pad_00[0x88];
    s16 value_88;
    s16 value_8A;
    s16 value_8C;
} Fn80062444SharedState;

extern Fn80062444SharedState *battle_cut_record;
extern int battle_character_start_action_motion(Fn80062444Context *context, int action, int slot);

void battle_command_nomdamage_task(Fn80062444Task *task)
{
    Fn80062444Payload *payload = task->payload_24;

    if (payload->context_00->inner_24->value_4C->value_06 != payload->value_04) {
        task->state_19 = 2;
    }

    switch (task->state_19) {
    case 0:
        task->state_19 = 1;
        battle_character_start_action_motion(payload->context_00, 0x20, -1);
        battle_cut_record->value_88 = 1;
        battle_cut_record->value_8A = 0;
        battle_cut_record->value_8C = 0xF;
        break;
    case 2:
    case 3:
        task->flags_18 |= 0x40;
        break;
    }
}

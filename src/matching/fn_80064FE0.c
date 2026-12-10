typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef signed int s32;
typedef float f32;

typedef struct CallbackRecord CallbackRecord;
typedef struct CallbackContextInner CallbackContextInner;
typedef struct CallbackContext CallbackContext;
typedef struct CallbackPayload CallbackPayload;
typedef struct CallbackNode CallbackNode;
typedef struct SharedState SharedState;

struct CallbackRecord { u8 pad_00[6]; s16 value_06; };
struct CallbackContextInner { u8 pad_00[0x4C]; CallbackRecord *value_4C; };
struct CallbackContext { u8 pad_00[0x24]; CallbackContextInner *inner_24; };
struct CallbackPayload {
    CallbackContext *context_00;
    u8 pad_04[0x60];
    f32 value_64;
    f32 value_68;
    u8 pad_6C[0x14];
    s16 value_80;
};
struct CallbackNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    CallbackPayload *payload_24;
};
struct SharedState {
    u8 pad_00[0x0C];
    f32 value_0C;
    u8 pad_10[0x50];
    s32 value_60;
    u8 pad_64[0x18];
    u32 flags_7C;
};

extern SharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern const f32 lbl_8034893C;
extern f32 angle_sine_16bit(s32 angle);

void battle_command_bound_task(CallbackNode *node)
{
    CallbackPayload *payload = node->payload_24;
    CallbackRecord *record = payload->context_00->inner_24->value_4C;

    if (record->value_06 != payload->value_80 && node->state_19 != 3) {
        if (payload->value_80 != 7) {
            node->state_19 = 2;
        } else {
            battle_cut_record->value_0C = lbl_803488F0;
            battle_cut_record->value_60 = 0;
            node->state_19 = 3;
        }
    }
    if ((battle_cut_record->flags_7C & 0x40000000) != 0) return;

    switch (node->state_19) {
    case 0:
        node->state_19 = 1;
    case 1:
        battle_cut_record->value_0C = payload->value_68 * angle_sine_16bit(battle_cut_record->value_60);
        battle_cut_record->value_60 += (s32)(lbl_8034893C * payload->value_64);
        return;
    case 2:
        if (battle_cut_record->value_0C > 0.0f) {
            battle_cut_record->value_0C = angle_sine_16bit(battle_cut_record->value_60) * payload->value_68;
            battle_cut_record->value_60 += 0x71C;
            if (battle_cut_record->value_0C <= 0.0f) {
                battle_cut_record->value_0C = 0.0f;
                battle_cut_record->value_60 = 0;
                node->state_19 = 3;
            }
        } else {
            battle_cut_record->value_0C = angle_sine_16bit(battle_cut_record->value_60) * payload->value_68;
            battle_cut_record->value_60 += 0x71C;
            if (battle_cut_record->value_0C >= 0.0f) {
                battle_cut_record->value_0C = 0.0f;
                battle_cut_record->value_60 = 0;
                node->state_19 = 3;
            }
        }
        return;
    case 3:
        node->flags_18 |= 0x40;
        return;
    default:
        return;
    }
}

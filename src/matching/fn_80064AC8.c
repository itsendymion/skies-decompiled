typedef unsigned char u8;
typedef unsigned int u32;
typedef signed short s16;
typedef float f32;

typedef struct CallbackRecord CallbackRecord;
typedef struct CallbackContextInner CallbackContextInner;
typedef struct CallbackContext CallbackContext;
typedef struct CallbackPayload CallbackPayload;
typedef struct CallbackNode CallbackNode;
typedef struct SharedState SharedState;

struct CallbackRecord {
    u8 pad_00[6];
    s16 value_06;
};

struct CallbackContextInner {
    u8 pad_00[0x4C];
    CallbackRecord *value_4C;
};

struct CallbackContext {
    u8 pad_00[0x24];
    CallbackContextInner *inner_24;
};

struct CallbackPayload {
    CallbackContext *context_00;
    u8 pad_04[0x20];
    f32 values_24[3];
    u8 pad_30[0x50];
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
    u8 pad_00[0x24];
    f32 values_24[3];
    u8 pad_30[0x4C];
    u32 flags_7C;
};

extern SharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern const f32 lbl_80348928;

void battle_command_pub_ang_task(CallbackNode *node)
{
    CallbackPayload *payload = node->payload_24;
    CallbackRecord *record = payload->context_00->inner_24->value_4C;
    int i;

    if (node->state_19 != 3 && record->value_06 != payload->value_80) {
        node->state_19 = 2;
    }

    if ((battle_cut_record->flags_7C & 0x40000000) != 0) {
        return;
    }

    switch (node->state_19) {
    case 0:
        node->state_19 = 1;
        /* fall through */
    case 1:
        for (i = 0; i < 3; i++) {
            battle_cut_record->values_24[i] += payload->values_24[i];
            if (payload->values_24[i] > lbl_803488F0) {
                while (battle_cut_record->values_24[i] >= lbl_80348928) {
                    battle_cut_record->values_24[i] -= lbl_80348928;
                }
            } else {
                while (battle_cut_record->values_24[i] < lbl_803488F0) {
                    battle_cut_record->values_24[i] += lbl_80348928;
                }
            }
        }
        break;
    case 2:
        node->state_19 = 3;
        break;
    case 3:
        node->flags_18 |= 0x40;
        break;
    default:
        break;
    }
}

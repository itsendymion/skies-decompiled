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
    u8 pad_04[0x38];
    f32 values_3C[3];
    u8 pad_48[0x38];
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
    u8 pad_00[0x3C];
    f32 values_3C[3];
    u8 pad_48[0x34];
    u32 flags_7C;
};

extern SharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern const f32 lbl_80348900;
extern const f32 lbl_80348928;

void battle_command_set_ang2_task(CallbackNode *node)
{
    CallbackPayload *payload = node->payload_24;
    CallbackRecord *record = payload->context_00->inner_24->value_4C;

    if (node->state_19 != 3 && record->value_06 != payload->value_80) {
        if (payload->value_80 != 7) {
            node->state_19 = 2;
        } else {
            battle_cut_record->values_3C[0] = lbl_803488F0;
            battle_cut_record->values_3C[1] = lbl_803488F0;
            battle_cut_record->values_3C[2] = lbl_803488F0;
            node->state_19 = 3;
        }
    }

    if ((battle_cut_record->flags_7C & 0x40000000) != 0) {
        return;
    }

    switch (node->state_19) {
    case 0:
        node->state_19 = 1;
        /* fall through */
    case 1:
        battle_cut_record->values_3C[0] += payload->values_3C[0];
        battle_cut_record->values_3C[1] += payload->values_3C[1];
        battle_cut_record->values_3C[2] += payload->values_3C[2];
        return;
    case 2: {
        int i;
        int count = 0;

        for (i = 0; i < 3; i++) {
            if (battle_cut_record->values_3C[i] > lbl_803488F0) {
                battle_cut_record->values_3C[i] += lbl_80348900;
                if (battle_cut_record->values_3C[i] >= lbl_80348928) {
                    battle_cut_record->values_3C[i] = lbl_803488F0;
                    count++;
                }
            } else {
                battle_cut_record->values_3C[i] -= lbl_80348900;
                if (battle_cut_record->values_3C[i] <= lbl_803488F0) {
                    battle_cut_record->values_3C[i] = lbl_803488F0;
                    count++;
                }
            }
        }
        if (count == 3) {
            node->state_19 = 3;
        }
        return;
    }
    case 3:
        node->flags_18 |= 0x40;
        return;
    default:
        return;
    }
}

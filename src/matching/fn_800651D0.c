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
typedef struct SharedStateElement SharedStateElement;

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
    u8 pad_04[4];
    f32 values_08[3];
    u8 pad_14[0x0C];
    f32 value_20;
    f32 values_24[3];
    u8 pad_30[0x0C];
    f32 values_3C[3];
    u8 pad_48[0x38];
    s16 value_80;
    u8 pad_82[2];
    s16 value_84;
};

struct CallbackNode {
    u8 pad_00[0x18];
    u8 flags_18;
    u8 state_19;
    u8 pad_1A[0x0A];
    CallbackPayload *payload_24;
};

struct SharedState {
    u8 pad_00[8];
    f32 values_08[3];
    f32 value_14;
    f32 value_18;
    f32 value_1C;
    f32 values_20[3];
    u8 pad_2C[0x10];
    f32 values_3C[3];
    u8 pad_48[0x18];
    u32 value_60;
    u8 pad_64[0x18];
    u32 flags_7C;
};

struct SharedStateElement {
    u8 pad_00[8];
    f32 value_08;
    u8 pad_0C[8];
    f32 value_14;
};

extern SharedState *battle_cut_record;
extern const f32 lbl_803488F0;
extern const f32 lbl_80348924;

void battle_command_set_pos_task(CallbackNode *node)
{
    CallbackPayload *payload = node->payload_24;
    CallbackRecord *record = payload->context_00->inner_24->value_4C;
    SharedState *shared;
    u32 flags;

    if (node->state_19 != 3) {
        shared = battle_cut_record;
        flags = shared->flags_7C;
        if ((flags & 0x04000000) == 0) {
            if (record->value_06 == payload->value_80 &&
                (flags & 0x20000000) == 0) {
                goto state_dispatch;
            }

            shared->flags_7C &= 0xDFFFFFFF;
            node->state_19 = 2;
        } else {
            shared->flags_7C = flags & ~0x04000000;
            battle_cut_record->flags_7C &= 0xDFFFFFFF;
            battle_cut_record->values_08[0] = lbl_803488F0;
            battle_cut_record->values_20[1] = lbl_803488F0;
            battle_cut_record->values_3C[0] = lbl_803488F0;
            battle_cut_record->values_08[1] = lbl_803488F0;
            battle_cut_record->values_20[2] = lbl_803488F0;
            battle_cut_record->values_3C[1] = lbl_803488F0;
            battle_cut_record->values_08[2] = lbl_803488F0;
            battle_cut_record->values_20[3] = lbl_803488F0;
            battle_cut_record->values_3C[2] = lbl_803488F0;
            battle_cut_record->values_08[0] = battle_cut_record->value_14;
            battle_cut_record->values_20[0] = battle_cut_record->value_18;
            battle_cut_record->value_60 = 0;
            node->state_19 = 3;
        }
    }

state_dispatch:
    switch (node->state_19) {
    case 0:
        {
        int i;
        for (i = 0; i < 3; i++) {
            battle_cut_record->values_08[i] = payload->values_08[i];
            battle_cut_record->values_20[i + 1] = payload->values_24[i];
            battle_cut_record->values_3C[i] = payload->values_3C[i];
        }
        battle_cut_record->values_20[0] = payload->value_20;
        node->state_19 = 1;
        payload->value_84 = 0;
        return;
        }
    case 2:
        if (payload->value_84 < 5) {
            int offset;
            u8 *cursor;
            int i;
            cursor = (u8 *)payload;
            i = 0;
            offset = 0;

            for (; i < 3; i++) {
                f32 *value;
                f32 *value_24;
                f32 *value_3C;

                if (i == 0) {
                    SharedStateElement *element =
                        (SharedStateElement *)((u8 *)battle_cut_record + offset);
                    element->value_08 -=
                        (*(f32 *)(cursor + 8) - element->value_14) /
                        lbl_80348924;
                } else {
                    value = (f32 *)((u8 *)battle_cut_record + offset + 8);
                    *value -= *(f32 *)(cursor + 8) / lbl_80348924;
                }
                value_24 = (f32 *)((u8 *)battle_cut_record + offset + 0x24);
                *value_24 -= *(f32 *)(cursor + 0x24) / lbl_80348924;
                value_3C = (f32 *)((u8 *)battle_cut_record + offset + 0x3C);
                *value_3C -= *(f32 *)(cursor + 0x3C) / lbl_80348924;
                offset += 4;
                cursor += 4;
            }
            shared = battle_cut_record;
            shared->values_20[0] -=
                (payload->value_20 - shared->value_18) / lbl_80348924;
        } else if (payload->value_84 == 5) {
            shared = battle_cut_record;
            shared->value_60 = 0;
            node->state_19 = 3;
        }
        payload->value_84++;
        return;
    case 3:
        node->flags_18 |= 0x40;
        return;
    default:
        return;
    }
}

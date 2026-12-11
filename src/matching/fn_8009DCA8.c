typedef unsigned short u16;
typedef unsigned int u32;
typedef signed int s32;
typedef float f32;

typedef struct EffectAttachRecordApplyPayload {
    char pad_000[0x178];
    s32 state_178;
    u32 value_17c;
    u32 value_180;
    f32 value_184;
    f32 value_188;
    f32 value_18c;
    s32 value_190;
    s32 value_194;
    s32 value_198;
} EffectAttachRecordApplyPayload;

typedef struct EffectAttachRecordApplyOwner {
    char pad_000[0x16c];
    u16 flag_16c;
    char pad_16e[0x178 - 0x16e];
    char pad_178[0x1d8 - 0x178];
    EffectAttachRecordApplyPayload *payload_1d8;
    s32 add_1dc;
} EffectAttachRecordApplyOwner;

typedef struct EffectAttachRecordApplyRecord {
    u32 value_00;
    u32 value_04;
    f32 value_08;
    f32 value_0c;
    f32 value_10;
    s32 value_14;
    s32 value_18;
    s32 value_1c;
} EffectAttachRecordApplyRecord;

extern const f32 lbl_80348D70;

void effect_attach_record_apply(EffectAttachRecordApplyOwner *owner, EffectAttachRecordApplyRecord *record) {
    u16 previous;
    EffectAttachRecordApplyPayload *payload;

    payload = owner->payload_1d8;
    if (payload == 0) {
        return;
    }

    previous = payload->value_17c;
    owner->flag_16c = 1;
    payload->value_17c = record->value_00 + owner->add_1dc;
    payload->value_180 = record->value_04;
    payload->value_184 = record->value_08;
    payload->value_188 = record->value_0c;
    payload->value_18c = record->value_10;
    payload->value_190 = record->value_14;
    payload->value_194 = record->value_18;
    payload->value_198 = record->value_1c;

    if (payload->value_184 == lbl_80348D70 && payload->value_188 == lbl_80348D70 &&
        payload->value_18c == lbl_80348D70 && payload->value_190 == 0 &&
        payload->value_194 == 0 && payload->value_198 == 0) {
        owner->flag_16c = 0;
    } else {
        owner->flag_16c = 1;
    }

    if (previous != payload->value_17c) {
        payload->state_178 = 1;
        return;
    }

    if (payload->state_178 == 3) {
        payload->value_17c |= 0xffff0000;
    } else {
        payload->state_178 = 1;
    }
}

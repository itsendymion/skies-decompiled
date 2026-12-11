typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct BattleLightTaskType2Slot {
    void *field_00;
    void *field_04;
    u32 field_08;
    u8 field_0C;
    char pad_0D[3];
} BattleLightTaskType2Slot;

typedef struct BattleLightTaskType2Control {
    u8 field_00;
    char pad_01[3];
    s32 field_04;
    s16 field_08;
    char pad_0A[6];
    f32 field_10;
    char pad_14[0x1C];
    f32 field_30;
    f32 field_34;
    f32 field_38;
    char pad_3C[0x0C];
    f32 field_48;
    f32 field_4C;
    char pad_50[0x14];
} BattleLightTaskType2Control;

typedef struct BattleLightTaskType2Obj {
    char pad_00[0x19];
    u8 field_19;
    char pad_1A[0x0A];
    void *field_24;
} BattleLightTaskType2Obj;

extern BattleLightTaskType2Slot battle_light_registry[];
extern const f32 lbl_803489C8;
extern const f32 lbl_803489CC;
extern const f32 lbl_803489D0;
extern const f32 lbl_803489D4;
extern const f32 lbl_803489D8;
extern const f32 lbl_803489DC;

void *memset(void *dest, s32 value, unsigned long count);
void battle_effect_channels_apply(BattleLightTaskType2Control *control);

void battle_light_task_type2(BattleLightTaskType2Obj *obj) {
    BattleLightTaskType2Control *control;
    u32 slot_value;

    control = (BattleLightTaskType2Control *)((char *)obj->field_24 + 0x28);

    switch (obj->field_19) {
    case 0:
        memset(control, 0, sizeof(BattleLightTaskType2Control));
        control->field_08 = 1;
        control->field_30 = lbl_803489C8;
        control->field_34 = lbl_803489CC;
        control->field_38 = lbl_803489D0;
        control->field_10 = lbl_803489D4;
        control->field_48 = lbl_803489D8;
        control->field_4C = lbl_803489DC;
        obj->field_19 = 1;
    case 1:
        control->field_04 |= 0x40000000;
        obj->field_19 = 3;
        break;
    case 3:
        battle_effect_channels_apply(control);
        if (control->field_08 >= 4) {
            slot_value = 0;
        } else {
            slot_value = battle_light_registry[control->field_08].field_08;
        }
        if (slot_value == 1) {
            obj->field_19 = 5;
        }
        break;
    case 5:
        if (control->field_08 >= 4) {
            slot_value = 0;
        } else {
            slot_value = battle_light_registry[control->field_08].field_08;
        }
        if (slot_value == 0) {
            obj->field_19 = 3;
        }
        break;
    }
}

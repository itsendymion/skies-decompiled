typedef signed short s16;
typedef unsigned int u32;
typedef unsigned int size_t;

typedef struct ShipGaugeWindowCreateInput {
    int field_00;
    int field_04;
    s16 slot;
    int field_0c;
    int field_10;
} ShipGaugeWindowCreateInput;

typedef struct ShipGaugeWindowCreateObject {
    char pad_00[0x24];
    void *state;
} ShipGaugeWindowCreateObject;

typedef struct ShipGaugeWindowCreateState {
    u32 flags;
    int field_04;
    int field_08;
    float field_0c;
    s16 slot_10;
    s16 field_12;
    char pad_14[0x4];
    int field_18;
    char pad_1c[0x4];
    float field_20;
    char pad_24[0x4];
    int field_28;
    int field_2c;
    int field_30;
    int field_34;
    char pad_38[0x12];
    s16 field_4a;
    char pad_4c[0x22];
    s16 field_6e;
    char pad_70[0x2];
    s16 field_72;
    int field_74;
    char pad_78[0x3c];
    s16 slot_b4;
    char pad_b6[0x22];
    s16 slot_d8;
    char pad_da[0x22];
    s16 slot_fc;
    char pad_fe[0x22];
    s16 slot_120;
    char pad_122[0x22];
    s16 slot_144;
    char pad_146[0x22];
    s16 slot_168;
    char pad_16a[0x22];
    s16 slot_18c;
    char pad_18e[0x22];
    s16 slot_1b0;
    char pad_1b2[0x22];
    s16 slot_1d4;
    char pad_1d6[0x1e];
    ShipGaugeWindowCreateObject *owner;
} ShipGaugeWindowCreateState;

extern ShipGaugeWindowCreateState *ship_display_slots[];
extern ShipGaugeWindowCreateObject *task_layer4;
extern double lbl_8034A938;
extern const float lbl_8034A940;

extern ShipGaugeWindowCreateObject *task_set_task(ShipGaugeWindowCreateObject *manager, void (*callback)(ShipGaugeWindowCreateObject *));
extern void *arena_allocate_tracked(size_t size);
extern void *memset(void *dest, int value, size_t count);
extern void ship_gauge_window_effect_callback(ShipGaugeWindowCreateObject *object);

void ship_gauge_window_create(ShipGaugeWindowCreateInput *input) {
    ShipGaugeWindowCreateObject *object = 0;
    ShipGaugeWindowCreateState *state;
    int value;
    float float_value;
    int int_value;
    float initial_float;

    if (ship_display_slots[input->slot] == 0) {
        object = task_set_task(task_layer4, ship_gauge_window_effect_callback);
        object->state = arena_allocate_tracked(0x204);
        memset(object->state, 0, 0x204);
        ship_display_slots[input->slot] = object->state;
    }

    state = object->state;
    initial_float = lbl_8034A940;
    state->owner = object;
    state->field_4a = 1;
    state->field_08 = 1;
    state->slot_10 = input->slot;
    state->field_04 = 0;
    state->field_12 = 1;
    state->field_0c = initial_float;
    state->field_6e = 0xff;
    state->field_2c = input->field_0c;

    value = input->field_10;
    state->field_30 = value;
    float_value = (float)value;
    int_value = (int)float_value;
    state->field_20 = float_value;
    state->field_28 = int_value;
    state->field_34 = int_value;
    state->field_18 = 0;
    state->field_74 = input->field_00;
    state->field_72 = input->field_04;
    state->slot_b4 = input->slot;
    state->slot_d8 = input->slot;
    state->slot_fc = input->slot;
    state->slot_120 = input->slot;
    state->slot_144 = input->slot;
    state->slot_168 = input->slot;
    state->slot_18c = input->slot;
    state->slot_1b0 = input->slot;
    state->slot_1d4 = input->slot;
}

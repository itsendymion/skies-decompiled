typedef unsigned int u32;
typedef float f32;

extern f32 lbl_803496AC;

typedef struct {
    char pad[0x190];
    f32 field_190;
    char pad_194[0x4];
    u32 field_198;
} GateCallbackFinishRecord;

extern f32 route_table_value_fraction_twin(GateCallbackFinishRecord *arg0, int arg1);
extern int route_parameter_count_at_least(GateCallbackFinishRecord *arg0, int arg1);

/* Route gate callback slot 3 "finish": stores minus the rate (1.0f or the
 * controller table value / 100) at +0x190 and clears completion. */
void gate_callback_finish(GateCallbackFinishRecord *arg0) {
    f32 value;

    if (arg0 == 0) {
        return;
    }

    value = lbl_803496AC;

    if (route_parameter_count_at_least(arg0, 0xA) != 0) {
        value = route_table_value_fraction_twin(arg0, 9);
    }

    arg0->field_190 = -value;
    arg0->field_198 = 0;
}

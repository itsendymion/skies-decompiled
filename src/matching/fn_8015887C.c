typedef signed short s16;
typedef unsigned int u32;

typedef struct ShipGaugeWindowRunPayload {
    u32 flags;
    int field_04;
    char pad_08[0x04];
    float field_0C;
    s16 field_10;
    s16 field_12;
    char pad_14[0x5E];
    s16 field_72;
    void *field_74;
    char pad_78[0x10];
    float field_88;
    float field_8C;
    char pad_90[0x08];
    void *field_98;
    char pad_9C[0x14C];
    float field_1E8;
    s16 field_1EC;
    char pad_1EE[0x0E];
    s16 field_1FC;
} ShipGaugeWindowRunPayload;

typedef struct ShipGaugeWindowRunObject {
    char pad_00[0x24];
    ShipGaugeWindowRunPayload *payload;
} ShipGaugeWindowRunObject;

extern void *ship_battle_model;
extern void *ship_gauge_textures;
extern double lbl_8034A938;
extern const float lbl_8034A944;
extern const float lbl_8034A948;
extern const float lbl_8034A94C;

extern void ship_gauge_payload_update(ShipGaugeWindowRunObject *object);
extern void ship_gauge_slot_value_step(ShipGaugeWindowRunObject *object);
extern void ship_gauge_slot_fade_step(ShipGaugeWindowRunObject *object);
extern void status_window_draw_layout(ShipGaugeWindowRunPayload *payload, void *model, s16 index);
extern void ship_gauge_window_draw_portraits(ShipGaugeWindowRunPayload *payload);

void ship_gauge_window_run(ShipGaugeWindowRunObject *object)
{
    ShipGaugeWindowRunPayload *payload = object->payload;
    int has_resource = 1;

    if (ship_battle_model == 0) {
        has_resource = 0;
    }

    if ((payload->flags & 0x00200000) != 0) {
        payload->field_1FC--;
        if (payload->field_1FC < 0) {
            payload->flags &= 0xC01FFFFF;
        }
    }

    if (has_resource != 0) {
        ship_gauge_payload_update(object);
    }

    if (payload->field_10 == 0) {
        payload->field_88 = lbl_8034A944;
        payload->field_8C = lbl_8034A948;
    } else {
        payload->field_88 = lbl_8034A94C;
        payload->field_8C = (float)(payload->field_10 * 40 + 74);
    }

    if (has_resource != 0) {
        ship_gauge_slot_value_step(object);
    }

    if (payload->field_04 == 1) {
        ship_gauge_slot_fade_step(object);
        payload->field_1E8 = payload->field_0C;

        if (has_resource != 0) {
            payload->field_98 = payload->field_74;
            payload->field_1EC = payload->field_72;
            status_window_draw_layout(payload, ship_gauge_textures, payload->field_12);
            ship_gauge_window_draw_portraits(payload);
        }
    }
}

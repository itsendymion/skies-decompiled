typedef signed short s16;
typedef unsigned char u8;

typedef struct Fn80159020State {
    char pad_00[0x0C];
    float value_0C;
} Fn80159020State;

typedef struct Fn80159020Payload {
    char pad_00[0x10];
    s16 index_10;
    s16 state_12;
} Fn80159020Payload;

typedef struct Fn80159020Object {
    char pad_00[0x24];
    Fn80159020Payload *payload;
} Fn80159020Object;

extern Fn80159020State *ship_display_slots[];
extern const float lbl_8034A940;
extern const float lbl_8034A95C;

extern u8 ship_gauge_payload_build_records(Fn80159020Payload *payload, int mode);

u8 ship_gauge_payload_update(Fn80159020Object *object)
{
    Fn80159020Payload *payload = object->payload;
    Fn80159020State *state;
    u8 result;

    if (payload->state_12 != 9) {
        result = ship_gauge_payload_build_records(payload, 1);

        if (payload->state_12 == 5 || payload->state_12 == 3 ||
            payload->state_12 == 7 || payload->state_12 == 10) {
            return 0;
        }

        if (result) {
            state = ship_display_slots[payload->index_10];

            if (state != 0) {
                state->value_0C = lbl_8034A95C;
            }
        } else {
            state = ship_display_slots[payload->index_10];

            if (state != 0) {
                state->value_0C = lbl_8034A940;
            }
        }

        return result;
    } else {
        ship_gauge_payload_build_records(payload, 0);
        return 0;
    }
}

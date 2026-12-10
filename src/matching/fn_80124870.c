typedef signed short s16;
typedef unsigned char u8;

typedef struct EventState {
    char pad_00[0x04];
    u8 type_04;
    char pad_05[0x2F];
    s16 field_34;
} EventState;

extern void ship_gate_draw_probe_pose(void *context, EventState *event, int value);
extern void script_request_queue_tag1(int value);

void ship_selector_event_apply_mode(void *context, EventState *event) {
    switch (event->type_04) {
    case 0x18:
        ship_gate_draw_probe_pose(context, event, 1);
        if (event->field_34 == 1) {
            script_request_queue_tag1(0x74CC);
        }
        break;
    }
}

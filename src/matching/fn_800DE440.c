typedef unsigned int u32;

typedef struct Fn800DE440Record Fn800DE440Record;

typedef struct GateRecordForObjectController {
    char pad_00[0x04];
    u32 value_04;
} GateRecordForObjectController;

typedef struct GateRecordForObjectObject {
    char pad_00[0x1C8];
    GateRecordForObjectController *controller_1C8;
} GateRecordForObjectObject;

extern int route_has_controller(GateRecordForObjectObject *object);
extern Fn800DE440Record *field_record_find_lowest(int kind, int id);

Fn800DE440Record *gate_record_for_object(GateRecordForObjectObject *object) {
    int id;
    Fn800DE440Record *result;
    int in_range;
    u32 value;

    result = 0;
    id = 0;
    if (route_has_controller(object) != 0) {
        id = 0;
        value = object->controller_1C8->value_04;
        if (value >= 0x4E20U && value < 0x6FB7U) {
            id = 1;
        }
    }
    if (id != 0) {
        id = -1;
        if (route_has_controller(object) != 0) {
            id = -1;
            in_range = 0;
            value = object->controller_1C8->value_04;
            if (value >= 0x4E20U && value < 0x6FB7U) {
                in_range = 1;
            }
            if (in_range != 0) {
                if (value < 0x59D8U) {
                    value -= 0x4E20U;
                } else if (value < 0x6590U) {
                    value -= 0x59D8U;
                } else {
                    value -= 0x6590U;
                }
                id = (value % 10000U) / 100U;
            }
        }

        result = field_record_find_lowest(7, id);
    }
    return result;
}

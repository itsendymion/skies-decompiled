typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct RouteLoaderNextStateLookup {
    u8 pad_00[0x24];
    u32 id_24;
} RouteLoaderNextStateLookup;

typedef struct RouteLoaderNextStateController {
    u8 pad_00[0x10];
    RouteLoaderNextStateLookup *lookup_10;
} RouteLoaderNextStateController;

typedef struct RouteLoaderNextStatePayload {
    s32 mode_00;
} RouteLoaderNextStatePayload;

typedef struct RouteLoaderNextStateRecord {
    u8 pad_00[0x08];
    u32 packed_08;
    RouteLoaderNextStatePayload *payload_0C;
} RouteLoaderNextStateRecord;

typedef struct RouteLoaderNextStateRoot {
    u8 pad_00[0x168];
    s16 result_168;
    u8 pad_16A[0x1C8 - 0x16A];
    RouteLoaderNextStateController *controller_1C8;
    u8 pad_1CC[0x1EC - 0x1CC];
    u8 value_1EC;
    u8 value_1ED;
    u8 value_1EE;
    u8 pad_1EF[0x260 - 0x1EF];
    void *state_260;
    void *state_264;
    RouteLoaderNextStatePayload *payload_268;
} RouteLoaderNextStateRoot;

extern s32 route_parameter_count_at_least(RouteLoaderNextStateRoot *root, u32 threshold);
extern RouteLoaderNextStateRecord *field_record_find_lowest(s32 kind, u32 id);
extern void gate_record_decode(RouteLoaderNextStateRecord *record, u8 *value0, u8 *value1, u8 *value2);

static inline void fn_800DE664_set_payload(RouteLoaderNextStateRoot *root, RouteLoaderNextStatePayload *payload) {
    if (root != 0) {
        root->payload_268 = payload;
        if (payload != 0) {
            payload->mode_00 = 1;
        }
    } else {
        if (root != 0) {
            root->payload_268 = 0;
        }
        if (payload != 0) {
            payload->mode_00 = 2;
        }
    }
}

static inline void fn_800DE664_clear_payload(RouteLoaderNextStateRoot *root, RouteLoaderNextStatePayload *payload) {
    if (root != 0) {
        root->payload_268 = 0;
    }
    if (payload != 0) {
        payload->mode_00 = 2;
    }
}

static inline void fn_800DE664_update_values(RouteLoaderNextStateRoot *root, RouteLoaderNextStateRecord *record) {
    if (root != 0) {
        if (record != 0) {
            gate_record_decode(record, &root->value_1EC, &root->value_1ED, &root->value_1EE);
        }
    }
}

/* Maps the route's kind-7 record (field_record_find_lowest) to the next state of the
 * route loader route_loader_machine, attaching or detaching the record payload at
 * +0x268 and decoding its values into +0x1EC..+0x1EE by record type. */
u16 route_loader_next_state(RouteLoaderNextStateRoot *root) {
    u16 result = 1;
    RouteLoaderNextStateRecord *record;

    if (root != 0) {
        result = root->result_168;
        record = 0;

        if (route_parameter_count_at_least(root, 9) != 0) {
            record = field_record_find_lowest(7, root->controller_1C8->lookup_10->id_24);
        }

        if (record != 0) {
            RouteLoaderNextStatePayload *payload = record->payload_0C;
            u32 type = record->packed_08 >> 16;

            if (payload != 0) {
                switch (type) {
                case 0:
                    fn_800DE664_update_values(root, record);
                    fn_800DE664_set_payload(root, payload);
                    result = 7;
                    break;
                case 1:
                    fn_800DE664_update_values(root, record);
                    fn_800DE664_set_payload(root, payload);
                    result = 10;
                    break;
                case 2:
                    if (root->state_260 == 0) {
                        fn_800DE664_set_payload(root, payload);
                        result = 2;
                    } else {
                        fn_800DE664_clear_payload(root, payload);
                    }
                    break;
                case 3:
                    fn_800DE664_clear_payload(root, payload);
                    if (root->state_260 == 0) {
                        result = 4;
                    }
                    break;
                case 4:
                    fn_800DE664_clear_payload(root, payload);
                    fn_800DE664_update_values(root, record);
                    break;
                case 5:
                    if (root->state_264 == 0) {
                        if (root->state_260 != 0) {
                            fn_800DE664_set_payload(root, payload);
                            result = 6;
                        } else {
                            fn_800DE664_clear_payload(root, payload);
                        }
                    } else {
                        fn_800DE664_clear_payload(root, payload);
                    }
                    break;
                default:
                    fn_800DE664_update_values(root, record);
                    break;
                }
            }
        }
    }

    return result;
}

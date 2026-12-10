typedef unsigned char u8;
typedef signed int s32;

typedef struct RouteTask RouteTask;
typedef struct RouteObject RouteObject;
typedef struct RouteGroup RouteGroup;
typedef struct RouteGroupData RouteGroupData;
typedef struct RouteRecord RouteRecord;

struct RouteTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    RouteObject *route_24;
};

struct RouteGroupData {
    s32 count_00;
    u8 pad_04[0x38];
    void *value_3C;
};

struct RouteGroup {
    u8 pad_00[0x10];
    RouteGroupData *data_10;
    u8 pad_14[0xC];
    void *value_20;
};

struct RouteObject {
    u8 pad_00[0x1C8];
    RouteGroup *group_1C8;
};

struct RouteRecord {
    void *value_00;
    void *value_04;
};

extern RouteRecord ship_route_records[];
extern s32 ship_route_record_count;
extern void route_task_release(RouteTask *task);

void ship_party_register_record_value(RouteTask *task) {
    RouteGroupData *data;
    void *auxiliary;

    switch (task->state_19) {
    case 0:
    case 0xFE:
        data = task->route_24->group_1C8->data_10;
        auxiliary = data->count_00 > 0xE ? data->value_3C : 0;

        ship_route_records[ship_route_record_count].value_04 = auxiliary;
        ship_route_records[ship_route_record_count].value_00 = task->route_24->group_1C8->value_20;
        ship_route_record_count++;
        task->state_19 = 1;
        break;
    case 1:
        break;
    case 0xFF:
        route_task_release(task);
        break;
    }
}

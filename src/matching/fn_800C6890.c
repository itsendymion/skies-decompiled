typedef signed int s32;
typedef signed short s16;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct FieldObjectFlashSequenceTask FieldObjectFlashSequenceTask;
typedef struct FieldObjectFlashSequenceRoute FieldObjectFlashSequenceRoute;
typedef struct FieldObjectFlashSequenceGroup FieldObjectFlashSequenceGroup;
typedef struct FieldObjectFlashSequenceEntry FieldObjectFlashSequenceEntry;

struct FieldObjectFlashSequenceTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0xA];
    FieldObjectFlashSequenceRoute *route_24;
};

struct FieldObjectFlashSequenceRoute {
    u8 pad_00[0x1C];
    f32 value_1C;
    u8 pad_20[0xC4];
    u32 value_E4;
    u8 pad_E8[0x80];
    s16 index_168;
    u8 pad_16A[0x16];
    s32 count_180;
    u8 pad_184[0x44];
    FieldObjectFlashSequenceGroup *group_1C8;
};

struct FieldObjectFlashSequenceGroup {
    u8 pad_00[0x14];
    FieldObjectFlashSequenceEntry **list_14;
};

struct FieldObjectFlashSequenceEntry {
    u32 value_00;
};

typedef struct FieldObjectFlashSequenceTable {
    f32 values[13];
} FieldObjectFlashSequenceTable;

extern FieldObjectFlashSequenceTable flash_sequence_fades[4];
extern const f32 lbl_80349154;
extern const f32 lbl_80349158;
extern const f32 lbl_8034915C;
extern void route_object_draw_plain_wrapped(FieldObjectFlashSequenceRoute *route);
extern void route_task_release(FieldObjectFlashSequenceTask *task);

void field_object_flash_sequence(void *arg0)
{
    FieldObjectFlashSequenceTask *task = (FieldObjectFlashSequenceTask *)arg0;
    FieldObjectFlashSequenceRoute *route;
    s32 i;

    route = task->route_24;
    switch (task->state_19) {
    case 0:
    {
        FieldObjectFlashSequenceTable *table = flash_sequence_fades;

        for (i = 0; i < 4; i++) {
            if (lbl_80349154 != table[i].values[route->count_180 / 2]) {
                route->value_E4 = route->group_1C8->list_14[(route->index_168 * 4) + i + 1]->value_00;
                route->value_1C = (table[i].values[route->count_180 / 2] / lbl_80349158) - lbl_8034915C;
                route_object_draw_plain_wrapped(route);
            }
        }
        if (++route->count_180 >= 24) {
            task->state_19 = 0xFF;
        }
        break;
    }
    case 0xFE:
        break;
    case 0xFF:
        route_task_release(task);
        break;
    }
}

typedef signed char s8;
typedef signed short s16;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;
typedef float f32;

typedef struct EsahaitiTaskTask EsahaitiTaskTask;
typedef struct EsahaitiTaskOwner EsahaitiTaskOwner;
typedef struct EsahaitiTaskOwnerData EsahaitiTaskOwnerData;
typedef struct EsahaitiTaskConfig EsahaitiTaskConfig;

struct EsahaitiTaskTask {
    u8 pad_00[0x19];
    u8 state_19;
    u8 pad_1A[0x0A];
    EsahaitiTaskOwner *owner_24;
};

typedef struct EsahaitiTaskStream {
    u8 pad_00[0x24];
    u32 flag;
} EsahaitiTaskStream;

struct EsahaitiTaskOwnerData {
    u8 pad_00[0x10];
    EsahaitiTaskStream *stream;
    u8 pad_14[0x0c];
    void *resource_20;
};

struct EsahaitiTaskOwner {
    u8 pad_000[0x1C8];
    EsahaitiTaskOwnerData *data_1C8;
    u8 pad_1CC[0x21];
    s8 byte_1ED;
    u8 pad_1EE[0x0E];
    s16 field_1FC;
    s16 field_1FE;
    s16 field_200;
    s16 field_202;
    s16 field_204;
    s16 field_206;
    s16 field_208;
    u8 pad_20A[0x42];
    f32 field_24C;
    f32 field_250;
};

typedef struct EsahaitiTaskControl {
    u8 field_00;
    u8 flags_01;
    s8 level_02;
    u8 field_03;
    u8 field_04;
} EsahaitiTaskControl;

typedef struct EsahaitiTaskTable {
    s16 values[5];
} EsahaitiTaskTable;

struct EsahaitiTaskConfig {
    u8 pad_000[0x14c];
    EsahaitiTaskTable table0;
    u8 pad_156[2];
    EsahaitiTaskTable table1;
    u8 pad_162[2];
    EsahaitiTaskTable table2;
};

extern EsahaitiTaskConfig esahaiti_tables;
extern EsahaitiTaskOwner *player_actor;
extern s32 player_script_held;
extern u8 event_flag_bits[];
extern u8 game_progress[];
extern f32 lbl_803497F0;
extern f32 lbl_803497F4;
extern f32 lbl_803497F8;
extern f32 lbl_803497FC;

extern void actor_script_state_create(EsahaitiTaskTask *task);
extern s32 script_actor_step(EsahaitiTaskOwner *owner);
extern void texture_cache_register_list(void *resource);
extern void esahaiti_proximity_step(EsahaitiTaskOwner *global, EsahaitiTaskOwner *owner);
extern s32 rumble_set_duration(s32 channel, s32 duration_steps);
extern void rumble_apply_packet(s32 channel, void *packet);
extern void actor_script_state_free(EsahaitiTaskOwner *owner);
extern void route_task_release(EsahaitiTaskTask *task);

/* Index 0..4: +0x24C below 2, 4, 7 or 10 times +0x250. */
static inline s16 threshold_index(EsahaitiTaskOwner *owner) {
    if (owner->field_24C < lbl_803497F4 * owner->field_250)
        return 0;
    if (owner->field_24C < lbl_803497F8 * owner->field_250)
        return 1;
    if (owner->field_24C < lbl_803497FC * owner->field_250)
        return 2;
    if (owner->field_24C < lbl_803497F0 * owner->field_250)
        return 3;
    return 4;
}

/* "esahaiti" handler (lbl_802E2888): after a 45-frame wait, emits
   pad rumble pulses (rumble_set_duration/fn_801D6CBC) whose level, duration and period
   depend on the ratio of +0x24C to +0x250, while the route's event flag is clear. */
void esahaiti_task(EsahaitiTaskTask *task) {
    EsahaitiTaskOwner *owner;
    EsahaitiTaskTable table0;
    EsahaitiTaskTable table1;
    EsahaitiTaskTable table2;
    EsahaitiTaskControl control;
    s16 index0;
    s16 index1;
    s16 index2;
    u8 state;
    u32 flag;

    state = task->state_19;
    /* Tables at +0x14C/+0x158/+0x164 lie in lbl_802B1B70: rumble duration steps {1,2,3,3,0},
       period {10,30,40,40,0}, level {5,3,2,1,0}. */
    table0 = esahaiti_tables.table0;
    table1 = esahaiti_tables.table1;
    table2 = esahaiti_tables.table2;
    owner = task->owner_24;

    switch (state) {
    case 0:
    case 0xFE:
        actor_script_state_create(task);
        task->state_19 = 1;
        owner->field_1FC = 0;
        owner->field_1FE = 0;
        owner->field_200 = 0;
        owner->field_202 = 0;
        owner->byte_1ED = 0;
        owner->field_204 = 0;
        owner->field_206 = 0;
        owner->field_208 = 0;
        if (owner->data_1C8->resource_20 != 0) {
            texture_cache_register_list(owner->data_1C8->resource_20);
        }
        /* fall through */
    case 1:
        if (player_actor == 0) {
            break;
        }
        script_actor_step(owner);
        esahaiti_proximity_step(player_actor, owner);
        /* 45-frame start-up delay; pinned at 45 below. */
        if (owner->field_208++ < 45) {
            break;
        }
        if ((*(u32 *)(event_flag_bits + 0x88) & 0x10) != 0 && player_script_held == 0) {
            /* Event flag bit in the event_flag_bits bit array. */
            flag = owner->data_1C8->stream->flag + 0xA00;
            {
                u32 active = ((u32 *)event_flag_bits)[flag >> 5] & (1U << (flag & 31));
                active = (u32)(-active | active) >> 31;
                if (active == 0) {
                    if (owner->field_204 == 0 &&
                        owner->field_24C < lbl_803497F0 * owner->field_250) {
                        control.field_00 = 0;
                        control.flags_01 = 1;
                        index0 = threshold_index(owner);
                        control.level_02 = table2.values[index0];
                        index1 = threshold_index(owner);
                        rumble_set_duration(0, table0.values[index1]);
                        rumble_apply_packet(0, &control);
                    }

                    index2 = threshold_index(owner);
                    if (owner->field_204++ >= table1.values[index2]) {
                        owner->field_204 = 0;
                    }
                }
            }
        }
        owner->field_208 = 45;
        break;
    case 2:
    case 0xFF:
        /* Clear the alert byte that esahaiti_proximity_step maintains. */
        game_progress[0xB4D] = 0;
        actor_script_state_free(owner);
        route_task_release(task);
        break;
    default:
        break;
    }
}

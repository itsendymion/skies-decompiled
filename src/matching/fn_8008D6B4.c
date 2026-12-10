typedef unsigned char u8;
typedef signed char s8;
typedef signed short s16;
typedef unsigned int u32;

typedef struct Data {
    s16 index;
    u8 pad2[2];
    u32 flags;
    u8 pad8[0x44];
    u32 saved;
    u8 state;
    s8 timer;
} Data;

typedef struct Object {
    u8 pad[0x19];
    u8 state;
    u8 pad1a[0xA];
    Data *data;
} Object;

typedef struct Entry {
    u32 value;
    s8 partner;
    u8 pad5[4];
    u8 active;
    u8 pada[3];
    s8 target;
    u8 pade[2];
} Entry;

extern Entry battle_slots[];
extern Object *battle_piece_tasks[];
extern void battle_slot_pick_idle_state(s16 index, int action);
extern int battle_slot_readiness_filter(s16 index, int action);
extern int battle_piece_touches_forward(s16 index, int target);
extern void battle_piece_task_interrupt(Object *object);
extern void battle_slot_state_change(s16 index, int action);

void battle_slot_task_paired_action(Object *object) {
    Data *data;
    Data *peer;
    s16 index;
    int target;

    data = object->data;
    index = data->index;
    target = battle_slots[index].target;
    peer = battle_piece_tasks[target]->data;
    switch (object->state) {
    case 0:
        battle_slot_pick_idle_state(index, 2);
        data->saved = battle_slots[index].value;
        data->state = 0;
        object->state = 1;
        data->timer = 0;
        break;
    case 1:
        if (battle_slot_readiness_filter(index, 2) != 0) {
            if (battle_piece_touches_forward(index, target) != 0) {
                data->state = 2;
                object->state = 2;
            } else {
                battle_piece_task_interrupt(object);
            }
        }
        break;
    case 2:
        if ((int)data->state == 2) {
            if ((s8)peer->state == 1) {
                data->timer = 8;
                data->state |= 0x20;
                peer->state |= 0x10;
                battle_slot_state_change(index, 0x11);
                battle_slots[index].partner = target;
                battle_slots[target].active = 0;
                peer->flags |= 0x20;
                battle_piece_tasks[target]->state = 0x14;
                object->state = 3;
                return;
            }
            if ((s8)peer->state == 2 && peer->timer >= data->timer) {
                if (data->timer <= 0) {
                    data->timer = 8;
                    data->state |= 0x20;
                    peer->state |= 0x10;
                    battle_slot_state_change(index, 0x11);
                    battle_slots[index].partner = target;
                    battle_slots[target].active = 0;
                    peer->flags |= 0x20;
                    object->state = 3;
                    battle_piece_tasks[target]->state = 0x14;
                    return;
                }
                data->timer--;
            }
        }
        battle_piece_task_interrupt(object);
        break;
    case 3:
        if (battle_slot_readiness_filter(index, 0x11) != 0) {
            object->state = 1;
            battle_piece_task_interrupt(object);
            battle_slot_pick_idle_state(index, 2);
        }
        break;
    case 0x14:
        if (battle_slot_readiness_filter(index, 0x12) != 0) {
            object->state = 1;
            battle_slot_pick_idle_state(index, 2);
            data->timer = 0;
            battle_piece_task_interrupt(object);
        }
        break;
    }
}

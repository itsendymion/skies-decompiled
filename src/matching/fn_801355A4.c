typedef signed char s8;
typedef signed int s32;
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct ShipResourceTransferTaskState {
    u8 pad0[0x19];
    u8 state;
    u8 pad1[2];
    u8 timer;
    u8 pad2[7];
    void *slot_a;
    void *slot_b;
} ShipResourceTransferTaskState;

typedef struct ShipResourceTransferTaskCallState {
    void *slot;
    s32 doubled_count;
} ShipResourceTransferTaskCallState;

extern s32 ship_rank_panel_in_modes_13_16(void);
extern void ship_rank_panel_cache_words(u32 *arg0);
extern void ship_rank_panel_set_selection_block(u32 *arg0);
extern s32 ship_rank_panel_flag_set(void);
extern void ship_rank_panel_set_mode(u8 value);
extern u8 *ship_party_record(void);
extern void ship_command_records_decode(void *arg0, s32 arg1, u32 *arg2, u32 *arg3);

void ship_resource_transfer_task(ShipResourceTransferTaskState *arg0)
{
    u32 high_b[8];
    u32 high_a[8];
    u32 low_b[8];
    u32 low_a[8];
    s32 ready;
    s32 count;
    u32 timer;
    u8 *base;
    ShipResourceTransferTaskCallState call_state;

    if (arg0 == 0) {
        return;
    }

    switch (arg0->state) {
    case 0:
        arg0->state = 1;
    case 1:
        arg0->timer = 0x1E;
        arg0->state = 2;
    case 2:
        timer = arg0->timer;
        if (timer != 0) {
            timer--;
        }
        arg0->timer = timer;
        if ((u8)timer == 0) {
            arg0->state = 3;
        }
        break;

    case 3:
        ready = 0;
        if (ship_rank_panel_flag_set() == 0 && ship_rank_panel_in_modes_13_16() == 0) {
            ready = 1;
        }
        if (ready == 0) {
            break;
        }
        count = 0;
        base = ship_party_record();
        if (base != 0) {
            count = 0;
            if ((s8)base[0] >= 0) {
                count = 1;
                if ((s8)base[1] >= 0) {
                    count = 2;
                    if ((s8)base[2] >= 0) {
                        count = 3;
                        if ((s8)base[3] >= 0) {
                            count = 4;
                        }
                    }
                }
            }
        }
        if (arg0->slot_a != 0 && arg0->slot_b != 0) {
            ship_command_records_decode(arg0->slot_a, count, high_b, high_a);
            ship_command_records_decode(arg0->slot_b, count, high_b + count, high_a + count);
            if (high_b != 0 && high_a != 0) {
                ship_rank_panel_cache_words(high_b);
                ship_rank_panel_set_selection_block(high_a);
            }
            ship_rank_panel_set_mode(0xD);
        }
        arg0->state = 4;
        break;

    case 4:
        ready = 0;
        if (ship_rank_panel_flag_set() == 0 && ship_rank_panel_in_modes_13_16() == 0) {
            ready = 1;
        }
        if (ready != 0) {
            arg0->state = 5;
        }
        break;

    case 5:
        arg0->timer = 0x1E;
        arg0->state = 6;
    case 6:
        timer = arg0->timer;
        if (timer != 0) {
            timer--;
        }
        arg0->timer = timer;
        if ((u8)timer == 0) {
            arg0->state = 7;
        }
        break;

    case 7:
        ready = 0;
        if (ship_rank_panel_flag_set() == 0 && ship_rank_panel_in_modes_13_16() == 0) {
            ready = 1;
        }
        if (ready == 0) {
            break;
        }
        count = 0;
        base = ship_party_record();
        if (base != 0) {
            count = 0;
            if ((s8)base[0] >= 0) {
                count = 1;
                if ((s8)base[1] >= 0) {
                    count = 2;
                    if ((s8)base[2] >= 0) {
                        count = 3;
                        if ((s8)base[3] >= 0) {
                            count = 4;
                        }
                    }
                }
            }
        }
        call_state.slot = arg0->slot_a;
        call_state.doubled_count = count * 2;
        if (call_state.slot != 0) {
            if (call_state.slot != 0) {
                ship_command_records_decode(call_state.slot, call_state.doubled_count,
                            low_a, low_b);
                if (low_a != 0 && low_b != 0) {
                    ship_rank_panel_cache_words(low_a);
                    ship_rank_panel_set_selection_block(low_b);
                }
            }
            ship_rank_panel_set_mode(0xD);
        }
        arg0->state = 8;
        break;

    case 8:
        ready = 0;
        if (ship_rank_panel_flag_set() == 0 && ship_rank_panel_in_modes_13_16() == 0) {
            ready = 1;
        }
        if (ready != 0) {
            arg0->state = 1;
        }
        break;

    case 9:
        break;
    }
}

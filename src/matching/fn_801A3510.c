#include "src/matching/CARDTypes.h"

extern u8 card_channel_busy[2];
extern void *card_work_areas[2];

extern s32 fn_80248708(s32 channel, void *memory_size, void *sector_size);
extern s32 memory_card_has_skies_save(s32 channel);
extern void reset_button_track(void);
extern s32 fn_80249008(s32 channel);
extern void arena_free_list0_clone(void *resource);
extern s32 fn_80245960(s32 channel);
extern s32 fn_80248DCC(s32 channel, void *work_area,
                       void *detach_callback,
                       void *attach_callback);
extern void memory_card_slot1_detached(void);
extern void memory_card_slot0_detached(void);
extern void *arena_allocate_tracked(s32 size);

s32 memory_card_service_channel(void) {
    u8 *flag = card_channel_busy;
    void **resource;
    u8 *first_flag;
    s32 index;
    s32 result;
    s32 continue_loop;

    for (continue_loop = 1, index = 0, first_flag = flag,
         result = 0, resource = card_work_areas;
         continue_loop != 0;
         flag++, resource++, index++) {
        s32 status;

        status = fn_80248708(index, 0, 0);
        if (status == -1) {
            *flag |= 0x20;
        } else if (status == 0) {
            if ((*flag & 1) != 0) {
                *flag &= ~0x20;
                if ((*flag & 2) != 0) {
                    result = 1;
                }
            } else if ((*flag & 8) != 0) {
                if (memory_card_has_skies_save(index) != 0) {
                    *flag |= 2;
                }
                reset_button_track();
                fn_80249008(index);
                if (*resource != 0) {
                    arena_free_list0_clone(*resource);
                    *resource = 0;
                }
                *flag |= 1;
                *flag &= ~0x20;
            } else if ((*flag & 4) != 0) {
                status = fn_80245960(index);
                if (status == 0) {
                    *flag &= ~4;
                    *flag |= 8;
                } else if (status != -1) {
                    *flag |= 0x10;
                    *flag |= 1;
                    *flag &= ~0x20;
                }
            } else if ((*flag & 0x10) == 0) {
                void *callback;

                callback = index == 0 ? memory_card_slot0_detached : memory_card_slot1_detached;
                if (*resource == 0) {
                    *resource = arena_allocate_tracked(0xA000);
                }
                fn_80248DCC(index, *resource, callback, 0);
                *flag |= 0x24;
            }
        } else {
            *flag = 0;
        }

        if (index == 0) {
            if ((*flag & 0x20) != 0) {
                continue_loop = 0;
                if ((first_flag[1] & 1) != 0 &&
                    (first_flag[1] & 2) != 0) {
                    result = 1;
                }
            }
        } else {
            continue_loop = 0;
        }
    }
    return result;
}

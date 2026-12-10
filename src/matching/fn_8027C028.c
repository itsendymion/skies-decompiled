#include "musyx_dspctrl_types.h"

extern void *lbl_80347D58;
extern void *lbl_80347D78;
extern void *lbl_80347D80;
extern s32 *lbl_80347D84;
extern s16 *lbl_80347D88;
extern DspVoice *lbl_80347D8C;
extern u8 lbl_80347DC4;
extern u8 lbl_80347DC5;

extern void *memset(void *destination, int value, u32 length);
extern void DCFlushRange(void *address, u32 length);
extern void DCFlushRangeNoSync(void *address, u32 length);
extern void DCInvalidateRange(void *address, u32 length);
extern void fn_80232EF0(void *address, u32 length);
extern u32 fn_802849D4(void);
extern void *fn_802855BC(u32 size);

extern void fn_8027C3DC(void);
extern void fn_8027C4F4(u8 studio, u32 is_master, s32 type);

u32 fn_8027C028(u8 voice_count, u8 studio_count, u32 default_studio_surround)
{
    u32 voice_index;
    u32 changed_index;
    u32 itd_address;

    lbl_80347DC5 = voice_count;
    lbl_80347DC4 = studio_count;
    lbl_80347D58 = (void *)fn_802849D4();

    if ((lbl_80347D78 = fn_802855BC(0x800)) != 0) {
        if ((lbl_80347D84 = fn_802855BC(0x280)) != 0) {
            memset(lbl_80347D84, 0, 0x280);
            DCFlushRange(lbl_80347D84, 0x280);

            if ((lbl_80347D8C = fn_802855BC(lbl_80347DC5 * sizeof(DspVoice))) != 0) {
                if ((lbl_80347D88 = fn_802855BC(lbl_80347DC5 * 0x40)) != 0) {
                    DCInvalidateRange(lbl_80347D88, lbl_80347DC5 * 0x40);
                    itd_address = (u32)lbl_80347D88;

                    for (voice_index = 0; voice_index < lbl_80347DC5; ++voice_index) {
                        lbl_80347D8C[voice_index].state = 0;
                        lbl_80347D8C[voice_index].post_break = 0;
                        lbl_80347D8C[voice_index].startup_break = 0;
                        lbl_80347D8C[voice_index].last_update.pitch = 0xFF;
                        lbl_80347D8C[voice_index].last_update.volume = 0xFF;
                        lbl_80347D8C[voice_index].last_update.volume_aux_a = 0xFF;
                        lbl_80347D8C[voice_index].last_update.volume_aux_b = 0xFF;
                        lbl_80347D8C[voice_index].parameter_block = fn_802855BC(0xBC);
                        memset(lbl_80347D8C[voice_index].parameter_block, 0, 0xBC);
                        lbl_80347D8C[voice_index].patch_data = fn_802855BC(0x80);
                        lbl_80347D8C[voice_index].parameter_block->current_high =
                            (u32)lbl_80347D8C[voice_index].parameter_block >> 16;
                        lbl_80347D8C[voice_index].parameter_block->current_low =
                            (u16)lbl_80347D8C[voice_index].parameter_block;
                        lbl_80347D8C[voice_index].parameter_block->update.data_high =
                            (u32)lbl_80347D8C[voice_index].patch_data >> 16;
                        lbl_80347D8C[voice_index].parameter_block->update.data_low =
                            (u16)lbl_80347D8C[voice_index].patch_data;
                        lbl_80347D8C[voice_index].parameter_block->itd.buffer_high =
                            itd_address >> 16;
                        lbl_80347D8C[voice_index].parameter_block->itd.buffer_low = itd_address;
                        lbl_80347D8C[voice_index].itd_buffer = (void *)itd_address;
                        itd_address += 0x40;
                        lbl_80347D8C[voice_index].virtual_sample_id = 0xFFFFFFFF;
                        fn_80232EF0(lbl_80347D8C[voice_index].parameter_block, 0xBC);

                        for (changed_index = 0; changed_index < 5; ++changed_index) {
                            lbl_80347D8C[voice_index].changed[changed_index] = 0;
                        }
                    }

                    for (voice_index = 0; voice_index < lbl_80347DC4; ++voice_index) {
                        lbl_8033A598[voice_index].state = 0;
                        if ((lbl_8033A598[voice_index].parameter_block = fn_802855BC(0x36)) == 0) {
                            return 0;
                        }
                        if ((lbl_8033A598[voice_index].main_buffer[0] = fn_802855BC(0x3C00)) == 0) {
                            return 0;
                        }

                        memset(lbl_8033A598[voice_index].main_buffer[0], 0, 0x3C00);
                        DCFlushRangeNoSync(lbl_8033A598[voice_index].main_buffer[0], 0x3C00);
                        lbl_8033A598[voice_index].main_buffer[1] =
                            lbl_8033A598[voice_index].main_buffer[0] + 0x1E0;
                        lbl_8033A598[voice_index].aux_a_buffer[0] =
                            lbl_8033A598[voice_index].main_buffer[1] + 0x1E0;
                        lbl_8033A598[voice_index].aux_a_buffer[1] =
                            lbl_8033A598[voice_index].aux_a_buffer[0] + 0x1E0;
                        lbl_8033A598[voice_index].aux_a_buffer[2] =
                            lbl_8033A598[voice_index].aux_a_buffer[1] + 0x1E0;
                        lbl_8033A598[voice_index].aux_b_buffer[0] =
                            lbl_8033A598[voice_index].aux_a_buffer[2] + 0x1E0;
                        lbl_8033A598[voice_index].aux_b_buffer[1] =
                            lbl_8033A598[voice_index].aux_b_buffer[0] + 0x1E0;
                        lbl_8033A598[voice_index].aux_b_buffer[2] =
                            lbl_8033A598[voice_index].aux_b_buffer[1] + 0x1E0;

                        memset(lbl_8033A598[voice_index].parameter_block, 0, 0x36);
                        lbl_8033A598[voice_index].host_depop_sum.left =
                            lbl_8033A598[voice_index].host_depop_sum.right =
                                lbl_8033A598[voice_index].host_depop_sum.surround = 0;
                        lbl_8033A598[voice_index].host_depop_sum.aux_a_left =
                            lbl_8033A598[voice_index].host_depop_sum.aux_a_right =
                                lbl_8033A598[voice_index].host_depop_sum.aux_a_surround = 0;
                        lbl_8033A598[voice_index].host_depop_sum.aux_b_left =
                            lbl_8033A598[voice_index].host_depop_sum.aux_b_right =
                                lbl_8033A598[voice_index].host_depop_sum.aux_b_surround = 0;
                        DCFlushRangeNoSync(lbl_8033A598[voice_index].parameter_block, 0x36);
                    }

                    fn_8027C4F4(0, 1, default_studio_surround != 0 ? 1 : 0);
                    if ((lbl_80347D80 = fn_802855BC(0x100)) == 0) {
                        return 0;
                    }

                    fn_8027C3DC();
                    return 1;
                }
            }
        }
    }

    return 0;
}

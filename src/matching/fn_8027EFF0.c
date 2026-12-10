#include "musyx_dspctrl_types.h"

void fn_8027EFF0(DspVoice *voice, u8 studio)
{
    if (voice->state != 0) {
        fn_8027F090(voice);
        voice->changed[0] |= 0x20;
    }

    voice->post_break = 0;
    if ((voice->next = lbl_8033A598[studio].voice_root) != 0) {
        voice->next->previous = voice;
    }

    voice->previous = 0;
    lbl_8033A598[studio].voice_root = voice;
    voice->startup_break = 0;
    voice->state = 1;
    voice->studio = studio;
}

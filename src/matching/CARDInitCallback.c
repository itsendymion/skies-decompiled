#include "src/matching/CARDTypes.h"

void fn_80243E30(u32 mail);
u32 fn_80243DF8(void);

void fn_80246A94(void *task)
{
    s32 channel;
    CARDControl *card;
    void *parameters;

    for (channel = 0; channel < 2; ++channel) {
        card = &lbl_80318360[channel];
        if ((void *)&card->task == task) {
            break;
        }
    }
    parameters = card->work_area;

    fn_80243E30(0xFF000000);
    while (fn_80243DF8()) {
    }

    fn_80243E30((u32)parameters);
    while (fn_80243DF8()) {
    }
}

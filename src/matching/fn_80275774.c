#include "channel_apply_inline.h"

void fn_80275774(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x00200000ULL, (char *)state + 0x284, 0x008);
}

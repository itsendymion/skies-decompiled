#include "channel_apply_inline.h"

void fn_80275E90(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x80000000ULL, (char *)state + 0x3A4, 0x800);
}

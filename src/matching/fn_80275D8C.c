#include "channel_apply_inline.h"

void fn_80275D8C(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x40000000ULL, (char *)state + 0x380, 0x400);
}

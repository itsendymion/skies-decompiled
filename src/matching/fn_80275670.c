#include "channel_apply_inline.h"

void fn_80275670(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x00100000ULL, (char *)state + 0x23C, 0x002);
}

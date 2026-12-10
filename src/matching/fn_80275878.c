#include "channel_apply_inline.h"

void fn_80275878(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x00400000ULL, (char *)state + 0x2CC, 0x020);
}

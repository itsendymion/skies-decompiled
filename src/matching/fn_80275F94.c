#include "channel_apply_inline.h"

void fn_80275F94(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x04000000ULL, (char *)state + 0x260, 0x004);
}

#include "channel_apply_inline.h"

void fn_8027597C(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x02000000ULL, (char *)state + 0x2F0, 0x040);
}

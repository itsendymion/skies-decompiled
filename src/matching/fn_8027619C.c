#include "channel_apply_inline.h"

void fn_8027619C(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x10000000ULL, (char *)state + 0x3C8, 0x1000);
}

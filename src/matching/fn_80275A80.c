#include "channel_apply_inline.h"

void fn_80275A80(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x01000000ULL, (char *)state + 0x314, 0x080);
}

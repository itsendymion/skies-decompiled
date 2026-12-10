#include "channel_apply_inline.h"

void fn_80275B84(ChannelApplyState *state, ChannelApplyCommand *command) {
    apply_channel(state, command, 0x00800000ULL, (char *)state + 0x35C, 0x200);
}

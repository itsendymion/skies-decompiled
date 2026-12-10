typedef signed char ChannelApplyS8;
typedef unsigned char ChannelApplyU8;
typedef signed int ChannelApplyS32;
typedef unsigned int ChannelApplyU32;
typedef unsigned long long ChannelApplyU64;

typedef struct ChannelApplyCommand {
    ChannelApplyU32 word_00;
    ChannelApplyU32 word_04;
} ChannelApplyCommand;

typedef struct ChannelApplyState {
    char pad_000[0x214];
    ChannelApplyU32 dirty_214;
    char channel_218[0x24];
} ChannelApplyState;

extern void fn_8028216C(void *channel, ChannelApplyU8 input_kind,
                        ChannelApplyS32 position, ChannelApplyU32 selector,
                        ChannelApplyU8 enabled);

static inline void apply_channel(ChannelApplyState *state,
                                 ChannelApplyCommand *command,
                                 ChannelApplyU64 channel_mask, void *channel,
                                 ChannelApplyU32 dirty)
{
    ChannelApplyU64 active = *(ChannelApplyU64 *)((char *)state + 0x114);
    ChannelApplyU32 selector;
    ChannelApplyU32 word;
    ChannelApplyS32 position;
    ChannelApplyU32 enabled;

    if ((active & channel_mask) == 0) {
        selector = 0;
        active |= channel_mask;
        *(ChannelApplyU64 *)((char *)state + 0x114) = active;
    } else {
        selector = command->word_04 & 0xffU;
    }

    word = command->word_00;
    position = (ChannelApplyS32)(word & 0xFFFF0000U) / 100;
    if (position < 0) {
        position -= ((ChannelApplyS8)(command->word_04 >> 16) << 8) / 100;
    } else {
        position += ((ChannelApplyS8)(command->word_04 >> 16) << 8) / 100;
    }

    enabled = ((ChannelApplyU8)(command->word_04 >> 8) != 0);
    fn_8028216C(channel, (ChannelApplyU8)(word >> 8), position, selector,
                enabled);
    state->dirty_214 |= dirty;
}

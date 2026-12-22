typedef unsigned char u8;
typedef unsigned short u16;
typedef signed int s32;
typedef unsigned int u32;

typedef struct ScriptCmdInstallTextureSlotContext {
    u8 pad_000[0x08];
    void *inner_008;
    u8 pad_00C[0x88];
    s32 active_094;
    u8 pad_098[0x40];
    void *resource_0D8;
    void *request_0DC;
    s32 active_0E0;
    u8 pad_0E4[0x40];
    void *resource_124;
    void *request_128;
    s32 active_12C;
    u8 pad_130[0x40];
    void *resource_170;
    void *request_174;
} ScriptCmdInstallTextureSlotContext;

typedef struct ScriptCmdInstallTextureSlotSelf {
    u8 pad_000[0x17A];
    u16 id_17A;
    u8 pad_17C[0x5C];
    ScriptCmdInstallTextureSlotContext *context_1D8;
} ScriptCmdInstallTextureSlotSelf;

typedef struct ScriptCmdInstallTextureSlotArgs {
    u8 pad_000[0x1C];
    s32 state_01C;
    u32 index_020;
} ScriptCmdInstallTextureSlotArgs;

extern void *actor_chain_chunk_first_word(ScriptCmdInstallTextureSlotSelf *self, s32 index);
extern void *actor_chain_chunk_payload(void *inner, s32 index);
extern void texture_cache_register_list(void *resource);
extern void debug_print_compiled_out(const char *format, ...);
extern const char script_cmd_install_texture_slot_message[];

s32 script_cmd_install_texture_slot(ScriptCmdInstallTextureSlotSelf *self, ScriptCmdInstallTextureSlotArgs *args)
{
    ScriptCmdInstallTextureSlotContext *context = self->context_1D8;
    void *inner = context->inner_008;
    void *request = actor_chain_chunk_first_word(self, args->index_020);

    if (request == 0) {
        debug_print_compiled_out(script_cmd_install_texture_slot_message, self->id_17A);
        return 0;
    }

    switch (args->state_01C) {
    case 0:
        if (args->index_020 == 0) {
            context->active_0E0 = 0;
            break;
        }
        context->resource_124 = actor_chain_chunk_payload(inner, args->index_020);
        texture_cache_register_list(context->resource_124);
        context->request_128 = request;
        context->active_0E0 = 1;
        break;
    case 1:
        if (args->index_020 == 0) {
            context->active_12C = 0;
            break;
        }
        context->resource_170 = actor_chain_chunk_payload(inner, args->index_020);
        texture_cache_register_list(context->resource_170);
        context->request_174 = request;
        context->active_12C = 1;
        break;
    case 2:
        if (args->index_020 == 0) {
            context->active_094 = 0;
            break;
        }
        context->resource_0D8 = actor_chain_chunk_payload(inner, args->index_020);
        texture_cache_register_list(context->resource_0D8);
        context->request_0DC = request;
        context->active_094 = 1;
        break;
    }

    return 0;
}

typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long long s64;

typedef void (*DSPCallback)(void *task);

typedef struct DSPTaskInfo {
    volatile u32 state;
    volatile u32 priority;
    volatile u32 flags;
    u16 *iram_mmem_addr;
    u32 iram_length;
    u32 iram_addr;
    u16 *dram_mmem_addr;
    u32 dram_length;
    u32 dram_addr;
    u16 dsp_init_vector;
    u16 dsp_resume_vector;
    DSPCallback init_cb;
    DSPCallback res_cb;
    DSPCallback done_cb;
    DSPCallback req_cb;
    struct DSPTaskInfo *next;
    struct DSPTaskInfo *prev;
    s64 t_context;
    s64 t_task;
} DSPTaskInfo;

void fn_80243E30(u32 mail);
u32 fn_80243DF8(void);

void fn_80244484(DSPTaskInfo *current, DSPTaskInfo *next)
{
    if (current) {
        fn_80243E30((u32)current->dram_mmem_addr);
        while (fn_80243DF8()) {
        }
        fn_80243E30(current->dram_length);
        while (fn_80243DF8()) {
        }
        fn_80243E30(current->dram_addr);
        while (fn_80243DF8()) {
        }
    } else {
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
    }

    fn_80243E30((u32)next->iram_mmem_addr);
    while (fn_80243DF8()) {
    }
    fn_80243E30(next->iram_length);
    while (fn_80243DF8()) {
    }
    fn_80243E30(next->iram_addr);
    while (fn_80243DF8()) {
    }

    if (next->state == 0) {
        fn_80243E30(next->dsp_init_vector);
        while (fn_80243DF8()) {
        }
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
        fn_80243E30(0);
        while (fn_80243DF8()) {
        }
    } else {
        fn_80243E30(next->dsp_resume_vector);
        while (fn_80243DF8()) {
        }
        fn_80243E30((u32)next->dram_mmem_addr);
        while (fn_80243DF8()) {
        }
        fn_80243E30(next->dram_length);
        while (fn_80243DF8()) {
        }
        fn_80243E30(next->dram_addr);
        while (fn_80243DF8()) {
        }
    }
}

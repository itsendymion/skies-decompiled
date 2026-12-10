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

typedef struct DSPBootMessages {
    char booting[0x20];
    char iram_mmem[0x30];
    char iram_dsp[0x30];
    char iram_length[0x30];
    char dram_mmem[0x30];
    char start_vector[0x30];
    char added_task[0x30];
} DSPBootMessages;

DSPBootMessages lbl_802FB260 = {
    "DSP is booting task: 0x%08X\n",
    "__DSP_boot_task()  : IRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : IRAM DSP ADDR : 0x%08X\n",
    "__DSP_boot_task()  : IRAM LENGTH   : 0x%08X\n",
    "__DSP_boot_task()  : DRAM MMEM ADDR: 0x%08X\n",
    "__DSP_boot_task()  : Start Vector  : 0x%08X\n",
    "__DSP_add_task() : Added task    : 0x%08X\n"
};

u32 fn_80243E08(void);
u32 fn_80243E18(void);
void fn_80243E30(u32 mail);
u32 fn_80243DF8(void);
void fn_80244010(const char *format, ...);

void fn_80244624(DSPTaskInfo *task)
{
    volatile u32 mail;

    while (!fn_80243E08()) {
    }
    mail = fn_80243E18();

    fn_80243E30(0x80F3A001);
    while (fn_80243DF8()) {
    }
    fn_80243E30((u32)task->iram_mmem_addr);
    while (fn_80243DF8()) {
    }
    fn_80243E30(0x80F3C002);
    while (fn_80243DF8()) {
    }
    fn_80243E30(task->iram_addr & 0xFFFF);
    while (fn_80243DF8()) {
    }
    fn_80243E30(0x80F3A002);
    while (fn_80243DF8()) {
    }
    fn_80243E30(task->iram_length);
    while (fn_80243DF8()) {
    }
    fn_80243E30(0x80F3B002);
    while (fn_80243DF8()) {
    }
    fn_80243E30(0);
    while (fn_80243DF8()) {
    }
    fn_80243E30(0x80F3D001);
    while (fn_80243DF8()) {
    }
    fn_80243E30(task->dsp_init_vector);
    while (fn_80243DF8()) {
    }

    fn_80244010(lbl_802FB260.booting, task);
    fn_80244010(lbl_802FB260.iram_mmem, task->iram_mmem_addr);
    fn_80244010(lbl_802FB260.iram_dsp, task->iram_addr);
    fn_80244010(lbl_802FB260.iram_length, task->iram_length);
    fn_80244010(lbl_802FB260.dram_mmem, task->dram_length);
    fn_80244010(lbl_802FB260.start_vector, task->dsp_init_vector);
}

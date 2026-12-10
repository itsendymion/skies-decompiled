typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed long long s64;

typedef struct OSContext {
    u8 data[0x2C8];
} OSContext;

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

extern volatile u16 __DSPRegs[] : 0xCC005000;

extern DSPTaskInfo *lbl_80347B74;
extern DSPTaskInfo *lbl_80347B7C;
extern DSPTaskInfo *lbl_80347B80;
extern DSPTaskInfo *lbl_80347B84;
extern int lbl_80347B70;

u32 fn_80243DF8(void);
u32 fn_80243E08(void);
u32 fn_80243E18(void);
void fn_80243E30(u32 mail);
void fn_80244484(DSPTaskInfo *current, DSPTaskInfo *next);
void fn_80244850(DSPTaskInfo *task);
void OSClearContext(OSContext *context);
void OSSetCurrentContext(OSContext *context);

void fn_80244060(int interrupt, OSContext *context)
{
    u8 unused[4];
    OSContext exceptionContext;
    unsigned short tmp;
    unsigned long mail;

    tmp = __DSPRegs[5];
    tmp = (tmp & ~0x28) | 0x80;
    __DSPRegs[5] = tmp;
    OSClearContext(&exceptionContext);
    OSSetCurrentContext(&exceptionContext);

    while (fn_80243E08() == 0) {
    }
    mail = fn_80243E18();

    if ((lbl_80347B84->flags & (1 << (31 - 0x1E)))
        && (mail + 0x232F0000) == 2) {
        mail = 0xDCD10003;
    }

    switch (mail) {
    case 0xDCD10000:
        lbl_80347B84->state = 1;
        if (lbl_80347B84->init_cb != 0) {
            lbl_80347B84->init_cb(lbl_80347B84);
        }
        break;

    case 0xDCD10001:
        lbl_80347B84->state = 1;
        if (lbl_80347B84->res_cb != 0) {
            lbl_80347B84->res_cb(lbl_80347B84);
        }
        break;

    case 0xDCD10002:
        if (lbl_80347B70 != 0) {
            if (lbl_80347B84 == lbl_80347B74) {
                fn_80243E30(0xCDD10003);
                while (fn_80243DF8() != 0) {
                }
                lbl_80347B74 = 0;
                lbl_80347B70 = 0;
                if (lbl_80347B84->res_cb != 0) {
                    lbl_80347B84->res_cb(lbl_80347B84);
                }
            } else {
                fn_80243E30(0xCDD10001);
                while (fn_80243DF8() != 0) {
                }
                fn_80244484(lbl_80347B84, lbl_80347B74);
                lbl_80347B84->state = 2;
                lbl_80347B84 = lbl_80347B74;
                lbl_80347B74 = 0;
                lbl_80347B70 = 0;
            }
        } else if (lbl_80347B84->next == 0) {
            if (lbl_80347B84 == lbl_80347B80) {
                fn_80243E30(0xCDD10003);
                while (fn_80243DF8() != 0) {
                }
                if (lbl_80347B84->res_cb != 0) {
                    lbl_80347B84->res_cb(lbl_80347B84);
                }
            } else {
                fn_80243E30(0xCDD10001);
                while (fn_80243DF8() != 0) {
                }
                fn_80244484(lbl_80347B84, lbl_80347B80);
                lbl_80347B84->state = 2;
                lbl_80347B84 = lbl_80347B80;
            }
        } else {
            fn_80243E30(0xCDD10001);
            while (fn_80243DF8() != 0) {
            }
            fn_80244484(lbl_80347B84, lbl_80347B84->next);
            lbl_80347B84->state = 2;
            lbl_80347B84 = lbl_80347B84->next;
        }
        break;

    case 0xDCD10003:
        if (lbl_80347B70 != 0) {
            if (lbl_80347B84->done_cb != 0) {
                lbl_80347B84->done_cb(lbl_80347B84);
            }
            fn_80243E30(0xCDD10001);
            while (fn_80243DF8() != 0) {
            }
            fn_80244484(0, lbl_80347B74);
            fn_80244850(lbl_80347B84);
            lbl_80347B84 = lbl_80347B74;
            lbl_80347B74 = 0;
            lbl_80347B70 = 0;
        } else if (lbl_80347B84->next == 0) {
            if (lbl_80347B84 == lbl_80347B80) {
                if (lbl_80347B84->done_cb != 0) {
                    lbl_80347B84->done_cb(lbl_80347B84);
                }
                fn_80243E30(0xCDD10002);
                while (fn_80243DF8() != 0) {
                }
                lbl_80347B84->state = 3;
                fn_80244850(lbl_80347B84);
            } else {
                if (lbl_80347B84->done_cb != 0) {
                    lbl_80347B84->done_cb(lbl_80347B84);
                }
                fn_80243E30(0xCDD10001);
                while (fn_80243DF8() != 0) {
                }
                lbl_80347B84->state = 3;
                fn_80244484(0, lbl_80347B80);
                lbl_80347B84 = lbl_80347B80;
                fn_80244850(lbl_80347B7C);
            }
        } else {
            if (lbl_80347B84->done_cb != 0) {
                lbl_80347B84->done_cb(lbl_80347B84);
            }
            fn_80243E30(0xCDD10001);
            while (fn_80243DF8() != 0) {
            }
            lbl_80347B84->state = 3;
            fn_80244484(0, lbl_80347B84->next);
            lbl_80347B84 = lbl_80347B84->next;
            fn_80244850(lbl_80347B84->prev);
        }
        break;

    case 0xDCD10004:
        if (lbl_80347B84->req_cb != 0) {
            lbl_80347B84->req_cb(lbl_80347B84);
        }
        break;
    }

    OSClearContext(&exceptionContext);
    OSSetCurrentContext(context);
}

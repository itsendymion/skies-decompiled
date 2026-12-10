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

extern DSPTaskInfo *lbl_80347B7C;
extern DSPTaskInfo *lbl_80347B80;
extern DSPTaskInfo *lbl_80347B84;

void fn_802447B0(DSPTaskInfo *task)
{
    DSPTaskInfo *current;

    if (lbl_80347B80 == 0) {
        lbl_80347B80 = lbl_80347B7C = lbl_80347B84 = task;
        task->next = task->prev = 0;
    } else {
        current = lbl_80347B80;

        while (current) {
            if (task->priority < current->priority) {
                task->prev = current->prev;
                current->prev = task;
                task->next = current;
                if (task->prev == 0) {
                    lbl_80347B80 = task;
                } else {
                    task->prev->next = task;
                }
                break;
            }
            current = current->next;
        }

        if (current == 0) {
            lbl_80347B7C->next = task;
            task->next = 0;
            task->prev = lbl_80347B7C;
            lbl_80347B7C = task;
        }
    }
}

void fn_80244850(DSPTaskInfo *task)
{
    task->flags = 0;
    task->state = 3;

    if (lbl_80347B80 == task) {
        if (task->next) {
            lbl_80347B80 = task->next;
            task->next->prev = 0;
        } else {
            lbl_80347B80 = lbl_80347B7C = lbl_80347B84 = 0;
        }
    } else if (lbl_80347B7C == task) {
        lbl_80347B7C = task->prev;
        task->prev->next = 0;
        lbl_80347B84 = lbl_80347B80;
    } else {
        lbl_80347B84 = task->next;
        task->prev->next = task->next;
        task->next->prev = task->prev;
    }
}

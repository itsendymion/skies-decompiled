typedef signed int s32;
typedef unsigned int u32;

typedef struct CallbackNode {
    struct CallbackNode* next;
    u32 field_04;
    u32 field_08;
    u32 pad_0c;
    u32 field_10;
    u32 field_14;
    u32 field_18;
    void (*callback)(void);
} CallbackNode;

extern CallbackNode* lbl_80347B40;
extern CallbackNode* lbl_80347B44;
extern CallbackNode* lbl_80347B48;
extern CallbackNode* lbl_80347B4C;
extern CallbackNode* lbl_80347B50;
extern CallbackNode* lbl_80347B54;
extern void (*lbl_80347B58)(void);

extern u32 OSDisableInterrupts(void);
extern void OSRestoreInterrupts(u32);
extern void fn_80243B34(void);
extern void fn_80242004(u32, u32, u32, u32);
extern void fn_80243A34(void);

void fn_80243C74(CallbackNode* node, u32 arg1, u32 arg2, s32 queue, u32 arg4, u32 arg5, u32 arg6, void (*callback)(void)) {
    u32 interrupts;

    node->next = 0;
    node->field_04 = arg1;
    node->field_08 = arg2;
    node->field_10 = arg4;
    node->field_14 = arg5;
    node->field_18 = arg6;
    if (callback != 0) {
        node->callback = callback;
    } else {
        node->callback = fn_80243B34;
    }

    interrupts = OSDisableInterrupts();
    switch (queue) {
    case 0:
        if (lbl_80347B48 != 0) {
            lbl_80347B4C->next = node;
        } else {
            lbl_80347B48 = node;
        }
        lbl_80347B4C = node;
        break;
    case 1:
        if (lbl_80347B40 != 0) {
            lbl_80347B44->next = node;
        } else {
            lbl_80347B40 = node;
        }
        lbl_80347B44 = node;
        break;
    }

    if (lbl_80347B50 == 0 && lbl_80347B54 == 0) {
        CallbackNode* head = lbl_80347B40;

        if (head != 0) {
            if (head->field_08 == 0) {
                fn_80242004(head->field_08, head->field_10, head->field_14, head->field_18);
            } else {
                fn_80242004(head->field_08, head->field_14, head->field_10, head->field_18);
            }
            head = lbl_80347B40;
            lbl_80347B58 = head->callback;
            lbl_80347B50 = head;
            lbl_80347B40 = head->next;
        }
        if (lbl_80347B50 == 0) {
            fn_80243A34();
        }
    }

    OSRestoreInterrupts(interrupts);
}

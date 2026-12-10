typedef unsigned int u32;
typedef void (*ARQCallback)(u32 request);

typedef struct ARQRequest {
    struct ARQRequest *next;
    u32 owner;
    u32 type;
    u32 priority;
    u32 source;
    u32 destination;
    u32 length;
    ARQCallback callback;
} ARQRequest;

__declspec(section ".sdata") extern ARQRequest *lbl_80347B48;
__declspec(section ".sdata") extern ARQRequest *lbl_80347B54;
__declspec(section ".sdata") extern ARQCallback lbl_80347B5C;
__declspec(section ".sdata") extern u32 lbl_80347B60;

void fn_80242004(u32 type, u32 main_memory_address, u32 aram_address,
                 u32 length);

void fn_80243A34(void)
{
    if (lbl_80347B54 == 0 && lbl_80347B48) {
        lbl_80347B54 = lbl_80347B48;
        lbl_80347B48 = lbl_80347B48->next;
    }

    if (lbl_80347B54) {
        if (lbl_80347B54->length <= lbl_80347B60) {
            if (lbl_80347B54->type == 0) {
                fn_80242004(lbl_80347B54->type, lbl_80347B54->source,
                            lbl_80347B54->destination,
                            lbl_80347B54->length);
            } else {
                fn_80242004(lbl_80347B54->type,
                            lbl_80347B54->destination,
                            lbl_80347B54->source,
                            lbl_80347B54->length);
            }
            lbl_80347B5C = lbl_80347B54->callback;
        } else {
            if (lbl_80347B54->type == 0) {
                fn_80242004(lbl_80347B54->type, lbl_80347B54->source,
                            lbl_80347B54->destination, lbl_80347B60);
            } else {
                fn_80242004(lbl_80347B54->type,
                            lbl_80347B54->destination,
                            lbl_80347B54->source, lbl_80347B60);
            }
        }

        lbl_80347B54->length -= lbl_80347B60;
        lbl_80347B54->source += lbl_80347B60;
        lbl_80347B54->destination += lbl_80347B60;
    }
}

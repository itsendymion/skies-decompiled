typedef unsigned int u32;
typedef void (*MakeStatusFunction)(int channel, unsigned int data,
                                  void *status);

__declspec(section ".sdata") extern u32 __PADSpec;
__declspec(section ".sdata") extern u32 lbl_803468F8;
__declspec(section ".sdata") extern MakeStatusFunction lbl_803468FC;

void fn_80240CFC(int channel, unsigned int data, void *status);
void fn_80240E70(int channel, unsigned int data, void *status);
void fn_80240FE4(int channel, unsigned int data, void *status);

void fn_80240C9C(u32 spec)
{
    __PADSpec = 0;
    switch (spec) {
    case 0:
        lbl_803468FC = fn_80240CFC;
        break;
    case 1:
        lbl_803468FC = fn_80240E70;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        lbl_803468FC = fn_80240FE4;
        break;
    }
    lbl_803468F8 = spec;
}

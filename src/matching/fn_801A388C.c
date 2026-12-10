typedef signed int s32;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct {
  char pad_00[0x28];
  u32 magic;
  u16 product;
  char pad_2E[2];
  u32 field_30;
  char pad_34[4];
  u32 field_38;
} FileHeader;

extern FileHeader lbl_803080F8;

extern void reset_button_track(void);
extern s32 fn_8024AB94(s32 arg0, s32 arg1, FileHeader *arg2);
extern void *fn_8025ED74(FileHeader *arg0, char *arg1);

s32 memory_card_find_skies_save(s32 arg0, char *arg1, s32 *arg2) {
  s32 index = 0;
  s32 result;
  s32 keepGoing = 1;

  result = -4;

  while (index < 0x7f && keepGoing != 0) {
    s32 status;

    do {
      reset_button_track();
      status = fn_8024AB94(arg0, index, &lbl_803080F8);
    } while (status == -1);

    switch (status) {
    case -4:
    case -10:
      break;
    case 0:
      if (lbl_803080F8.magic == 0x47454145 && lbl_803080F8.product == 0x3850) {
        if (fn_8025ED74(&lbl_803080F8, arg1) != 0) {
          if (arg2 != 0) {
            s32 invalid = 0;

            if (lbl_803080F8.field_30 == -1 || lbl_803080F8.field_38 == -1) {
              invalid = 1;
            }
            *arg2 = invalid != 0;
          }
          result = 0;
          keepGoing = 0;
        }
      }
      break;
    default:
      result = status;
      keepGoing = 0;
      break;
    }
    index++;
  }
  return result;
}

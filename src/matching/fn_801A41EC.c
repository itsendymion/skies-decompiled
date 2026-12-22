typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

typedef struct SaveBufferPrepareWriteState {
  void *allocation;
  char name[0x10];
  u32 mode;
  int channel;
  u32 reserved;
  u16 header_halfword;
  u8 header_bytes[6];
} SaveBufferPrepareWriteState;

typedef struct SavedSelection {
  u16 first;
  u8 values[6];
  u8 trailing[4];
} SavedSelection;
extern SavedSelection save_header_selection;
extern SaveBufferPrepareWriteState card_transfer_descriptor;

extern void fn_8025F120(void *destination, const void *source);
extern void *arena_allocate_tracked(u32 size);
extern void *memcpy(void *destination, const void *source, u32 size);
extern void *memset(void *destination, int value, u32 size);

static inline u32 checksum_words(const void *buffer, u32 bytes) {
  const u32 *data;
  u32 sum, i;
  if (!buffer)
    return 0;
  data = buffer;
  bytes >>= 2;
  sum = 0;
  for (i = 0; i < bytes; i++)
    sum ^= *data++;
  return sum;
}
void *save_buffer_prepare_write(void *data, int channel, const char *path) {
  SaveBufferPrepareWriteState *state;
  u32 checksum;

  state = &card_transfer_descriptor;

  state->header_halfword = save_header_selection.first;
  state->header_bytes[0] = save_header_selection.values[0];
  state->header_bytes[1] = save_header_selection.values[1];
  state->header_bytes[2] = save_header_selection.values[2];
  state->header_bytes[3] = save_header_selection.values[3];
  state->header_bytes[4] = save_header_selection.values[4];
  state->header_bytes[5] = save_header_selection.values[5];
  fn_8025F120(state->name, path);

  state->channel = channel;
  state->reserved = 0;
  memcpy((u8 *)data + 0x31F2, &save_header_selection, 10);

  checksum = checksum_words(data, 0x31FC);
  *(u32 *)((u8 *)data + 0x31FC) = checksum;

  state->mode = 3;
  state->allocation = arena_allocate_tracked(0x6000);
  if (state->allocation == 0) {
    return 0;
  }
  memset(state->allocation, 0, 0x6000);
  memcpy((u8 *)state->allocation + 0x1440, data, 0x3200);
  return state;
}

typedef unsigned char u8;
typedef unsigned long u32;

typedef struct SelectionPayload {
    void* resource;
    void* owner;
} SelectionPayload;

typedef struct SelectionEntry {
    void* resource;
    u32 flags;
    SelectionPayload payload;
} SelectionEntry;

typedef struct SelectionTable {
    int count;
    SelectionEntry* entries[1];
} SelectionTable;

typedef struct SelectionArchive SelectionArchive;
typedef struct SelectionState SelectionState;

static inline SelectionTable* GetSelectionTable(SelectionArchive* archive)
{
    return *(SelectionTable**)((unsigned char*)archive + 0x14);
}

static inline void* GetSelection(
    SelectionState* state,
    SelectionArchive* archive,
    int index)
{
    void* result = 0;
    SelectionPayload* payload = 0;

    if (index >= 0) {
        SelectionTable* table = GetSelectionTable(archive);

        if (index <= table->count - 1) {
            SelectionEntry* entry = table->entries[index];

            if (entry != 0) {
                result = entry->resource;
                if ((payload =
                         (SelectionPayload*)((unsigned char*)entry + 0x8)) !=
                    0) {
                    if (payload->owner == 0) {
                        payload = 0;
                    }
                }
            }
        }
    }

    if ((u32)state + 0x100 != 0) {
        *(SelectionPayload**)((u8*)state + 0x100) = payload;
    }
    return result;
}

void field_object_select_model(SelectionState* state, int index)
{
    SelectionArchive* archive =
        *(SelectionArchive**)((u8*)state + 0x1C8);

    if (archive != 0) {
        *(void**)((u8*)state + 0xE4) = GetSelection(state, archive, index);
    } else {
        *(SelectionPayload**)((u8*)state + 0x100) = 0;
        *(void**)((u8*)state + 0xE4) = 0;
    }
}

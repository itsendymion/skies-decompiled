typedef unsigned int u32;

typedef struct Fn801E32C4Record {
    u32 words[10];
} Fn801E32C4Record;

extern Fn801E32C4Record text_style;

void text_style_copy(Fn801E32C4Record* destination) {
    *destination = text_style;
}

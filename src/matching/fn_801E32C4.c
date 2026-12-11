typedef unsigned int u32;

typedef struct TextStyleCopyRecord {
    u32 words[10];
} TextStyleCopyRecord;

extern TextStyleCopyRecord text_style;

void text_style_copy(TextStyleCopyRecord* destination) {
    *destination = text_style;
}

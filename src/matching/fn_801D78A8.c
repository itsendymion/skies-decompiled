typedef struct SpriteFillBoxRecord {
    int kind;
    float first;
    int enabled;
    int value;
    float x0;
    float x1;
    float x2;
    float x3;
    float y0;
    float y1;
    float y2;
    float y3;
} SpriteFillBoxRecord;

void sprite_fill_box(SpriteFillBoxRecord *record, int value, float first,
                 float x, float y, float width, float height) {
    float right = x + width;
    float bottom = y + height;

    record->kind = 4;
    record->first = first;
    record->enabled = 1;
    record->value = value;
    record->x0 = x;
    record->y0 = y;
    record->x1 = right;
    record->y1 = y;
    record->x2 = right;
    record->y2 = bottom;
    record->x3 = x;
    record->y3 = bottom;
}

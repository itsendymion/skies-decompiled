typedef unsigned int u32;
typedef struct Record { u32 field_0; u32 field_4; u32 field_8; } Record;

int gate_records_same_group_other_id(const Record *first, const Record *second)
{
    int result = 0;
    if (first != 0 && second != 0 &&
        first->field_0 == second->field_0 &&
        first->field_4 != second->field_4 &&
        (first->field_8 >> 16) == (second->field_8 >> 16)) {
        result = 1;
    }
    return result;
}

typedef unsigned int u32;
typedef float f32;

typedef struct {
    unsigned char pad00[0x1C];
    f32 ratio;
} SaveObjectSetProgressPayload;

typedef struct {
    unsigned char pad00[0x24];
    SaveObjectSetProgressPayload* payload;
} SaveObjectSetProgressObject;

/* Stores numerator / denominator (the card transfer progress fraction) in
 * the save object's payload at +0x1C.
 */
void save_object_set_progress(SaveObjectSetProgressObject* object, u32 numerator, u32 denominator) {
    object->payload->ratio = (f32)numerator / (f32)denominator;
}

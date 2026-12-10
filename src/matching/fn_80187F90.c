typedef signed char s8;

extern int moon_stones_owned_mask(void* object);

int moon_stones_owned_mask_byte(void* object) {
    return (s8)moon_stones_owned_mask(object);
}

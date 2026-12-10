int ninja_chunk_length_words(int code) {
    switch (code) {
    case 0x40:
    case 0x49:
        return 1;
    case 0x41:
    case 0x42:
        return 3;
    case 0x43:
        return 4;
    case 0x44:
    case 0x45:
        return 6;
    case 0x46:
        return 3;
    case 0x47:
    case 0x48:
    case 0x4A:
    case 0x4B:
        return 5;
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 0xFF:
        return 0x80000000;
    case 8:
        return 0x80000001;
    default:
        return 0;
    }
}

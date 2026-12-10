// Borrowing some useful Arduino macros, but updating from 1UL to 1ULL for 64-bit compatibility
#define bitRead(value, bit) (((value) >> (bit)) & 0x01)
#define bitReadArray(array, bitIndex) bitRead(array[(bitIndex) / 8], (bitIndex) % 8)
#define bitSet(value, bit) ((value) |= (1ULL << (bit)))
#define bitClear(value, bit) ((value) &= ~(1ULL << (bit)))
#define bitWrite(value, bit, bitvalue) (bitvalue ? bitSet(value, bit) : bitClear(value, bit))
#define bitWriteArray(array, bitIndex, bitValue) (bitValue ? bitSet(array[(bitIndex) / 8], (bitIndex) % 8) : bitClear(array[(bitIndex) / 8], (bitIndex) % 8))
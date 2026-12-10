/* Decodes the 7-character code stored at +0xD of the record into its 64-bit key and returns
 * it wrapped in the small by-value key struct (the by-value struct return is what gives the
 * original its non-tail-call frame). */
typedef unsigned long long Key;
extern "C" Key func_001CBDC8(const signed char *text, int count);
struct Record { char pad[0xD]; signed char code[8]; };
struct KeyValue { Key value; };
extern "C" KeyValue func_001CBEB0(Record *self) {
    KeyValue key;
    key.value = func_001CBDC8(self->code, 7);
    return key;
}

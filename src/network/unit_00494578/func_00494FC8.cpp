/* compiler: ee-gcc2.96-no-strict-aliasing */
/* VIF packet walker: writes back the previous UNPACK element, then fetches the next one. */
typedef unsigned char u8;
typedef signed char s8;
typedef unsigned short u16;
typedef short s16;
typedef unsigned int u32;

struct Chunk { u8 *data; u16 qwc; u16 pad; };
struct Header { char pad0[0xA]; u16 count; char padC[4]; Chunk chunks[1]; };

struct Reader {
    int want;
    Header *header;
    int index;
    u8 *end;
    u8 *ptr;
    int count;
    int kind;
    int format;
    int comps;
    int isSigned;
    int value[4];
    int mask;
    int dirty;
    int done;
};

extern int D_006AE770[];

extern "C" int func_00494FC8(Reader *s)
{
    int i; /* one counter shared by the fetch loops; the write-back loops own theirs (register order) */
    int imm, num, cmd, addr, masked;

    if (s->count > 0) {
        if (s->dirty) {
            switch (s->format) {
            case 0: {
                u32 *d = (u32 *)s->ptr;
                for (int i = 0; i < s->comps; i++)
                    *d++ = s->value[i];
                break;
            }
            case 1: {
                u16 *d = (u16 *)s->ptr;
                for (int i = 0; i < s->comps; i++)
                    *d++ = s->value[i];
                break;
            }
            case 2: {
                u8 *d = (u8 *)s->ptr;
                for (int i = 0; i < s->comps; i++)
                    *d++ = s->value[i];
                break;
            }
            case 3:
                /* logical OR as in the original, not a bit pack */
                *(u16 *)s->ptr = ((u32)s->value[3] >> 7) << 15 || ((u32)s->value[2] >> 3) << 10
                    || ((u32)s->value[1] >> 3) << 5 || (u32)s->value[0] >> 3;
                break;
            }
        }
        s->ptr += D_006AE770[s->format] * s->comps;
        s->count--;
        s->dirty = 0;
    }

    for (;;) {
        if (s->ptr >= s->end) {
            if (++s->index < s->header->count) {
                Chunk *c = &s->header->chunks[s->index];
                s->ptr = c->data;
                s->end = s->ptr + c->qwc * 16;
                s->count = 0;
            } else {
                goto done;
            }
        }
        if (s->count > 0)
            goto fetch;

        s->ptr = (u8 *)(((u32)s->ptr + 3) & ~3);
        imm = *(u16 *)s->ptr;
        s->ptr += 2;
        num = *s->ptr++;
        cmd = *s->ptr++;
        cmd &= 0x7F;
        if ((cmd & 0x60) != 0x60) {
            s->count = 0;
            switch (cmd) {
            case 0x00:
            case 0x01:
            case 0x02:
            case 0x03:
            case 0x04:
            case 0x05:
            case 0x06:
            case 0x07:
            case 0x10:
            case 0x11:
            case 0x13:
            case 0x14:
            case 0x15:
                continue;
            case 0x20:
                s->ptr += 4;
                continue;
            case 0x30:
            case 0x31:
                s->ptr += 16;
                continue;
            default:
            done:
                s->done = 1;
                return 0;
            }
        }

        addr = imm & 0x1FF;
        masked = (cmd >> 4) & 1;
        s->isSigned = ((imm >> 14) ^ 1) & 1;
        s->format = cmd & 3;
        s->comps = ((cmd >> 2) & 3) + 1;
        s->count = num;
        switch (addr) {
        case 0x40:
            if (masked)
                s->kind = 4;
            else
                s->kind = 5;
            break;
        case 0x80:
            if (s->mask)
                s->kind = 2;
            else
                s->kind = 3;
            break;
        case 0:
            s->kind = 1;
            break;
        default:
            s->kind = 5;
            break;
        }
        if (s->kind == 5 || (s->kind != s->want && s->want != 0)) {
            s->ptr += D_006AE770[s->format] * num * s->comps;
            s->count = 0;
            continue;
        }

    fetch:
        switch (s->format) {
        case 0: {
            u32 *p = (u32 *)s->ptr;
            for (i = 0; i < s->comps; i++)
                s->value[i] = *p++;
            break;
        }
        case 1:
            if (s->isSigned) {
                s16 *p = (s16 *)s->ptr;
                for (i = 0; i < s->comps; i++)
                    s->value[i] = *p++;
            } else {
                u16 *p = (u16 *)s->ptr;
                for (i = 0; i < s->comps; i++)
                    s->value[i] = *p++;
            }
            break;
        case 2:
            if (s->isSigned) {
                s8 *p = (s8 *)s->ptr;
                for (i = 0; i < s->comps; i++)
                    s->value[i] = *p++;
            } else {
                u8 *p = (u8 *)s->ptr;
                for (i = 0; i < s->comps; i++)
                    s->value[i] = *p++;
            }
            break;
        case 3: {
            u32 v = *(u16 *)s->ptr;
            s->value[0] = v & 0x1F;
            s->value[1] = (v >> 5) & 0x1F;
            s->value[2] = (v >> 10) & 0x1F;
            s->value[3] = v >> 15;
            break;
        }
        }
        return 1;
    }
}

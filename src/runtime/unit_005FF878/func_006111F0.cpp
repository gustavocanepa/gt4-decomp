struct Ring { unsigned size; unsigned wrap; int total; int space; int limit; int pending; int base; int pad1C; unsigned pos; };
extern "C" void func_006112C0(Ring *r, unsigned pos, const void *src, int n);
#define maxi(a,b) ((a)<(b)?(b):(a))
#define mini(a,b) ((b)<(a)?(b):(a))
extern "C" int func_006111F0(Ring *r, const void *src, int n)
{
    if (maxi(r->space, 0) < n) { n = 0; if (r->space >= 0) n = r->space; }
    func_006112C0(r, r->pos, src, n);
    r->pos += n;
    if (r->pos - r->wrap >= r->size) r->pos -= r->wrap;
    r->space -= n;
    r->total += n;
    int level = maxi(r->space, 0) + r->base;
    if (level < r->limit) r->limit = level;
    r->pending -= n;
    return n;
}

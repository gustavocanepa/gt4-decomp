/* The two do { } while (0) wrappers are a sched1 barrier device (LOOP_BEG/LOOP_END notes keep the
   following field load behind the store); not known original source. */
extern "C" void func_00454410(int);
extern "C" void func_00458008(int);
extern "C" void func_00397A40(int);
struct RelocAssetContainer;
struct RelocAsset;
struct RelocAssetTable;
extern "C" void func_00450310(RelocAssetContainer *);
extern "C" void func_00397C30(int);
extern "C" void func_003BEB58(int);
extern "C" void func_00457E78(int);
extern "C" void func_003BAD50(int);
extern "C" RelocAsset *func_00498B28(RelocAsset *);
extern "C" RelocAssetTable *func_00498AE0(RelocAssetTable *);
extern "C" void func_003DDD70(int);
extern "C" void func_003C65E8(int);
extern "C" void func_00427698(int);
extern "C" void func_003E5818(int);
extern "C" int D_006214DC;
#define F(s, o) (*(int *)((char *)(s) + (o)))
#define R(o, fn) if (F(self, o)) { int *p = &F(self, o); *p += delta; fn(*p); }
static inline void rebase(int *p, int delta) { int v = *p; if (v) *p = v + delta; }
extern "C" void func_00396298(char *self) {
 int old = F(self, 0);
 do { F(self, 0) = (int)self; } while (0);
 int delta = (int)self - old;
 R(0x4, func_00454410)
 R(0x8, func_00458008)
 R(0xC, func_00458008)
 R(0x10, func_00458008)
 R(0x1C, func_00458008)
 R(0x14, func_00454410)
 R(0x18, func_00458008)
 R(0x20, func_00458008)
 R(0x24, func_00454410)
 R(0x28, func_00458008)
 R(0x34, func_00454410)
 R(0x38, func_00458008)
 R(0x44, func_00454410)
 R(0x48, func_00458008)
 R(0x4C, func_00458008)
 R(0x50, func_00458008)
 R(0x54, func_00454410)
 R(0x58, func_00454410)
 R(0x5C, func_00454410)
 R(0x60, func_00454410)
 R(0xC8, func_00454410)
 do { F(self, 0x70) = 0; } while (0);
 R(0x74, func_00397A40)
 if (F(self, 0x78)) { int *p = &F(self, 0x78); *p += delta; func_00450310((RelocAssetContainer *)*p); }
 { int *p = &F(self, 0x7C); int v = *p; v += delta; *p = v; }
 R(0x80, func_00397C30)
 R(0x84, func_003BEB58)
 R(0x8C, func_00457E78)
 R(0xBC, func_003BAD50)
 if (F(self, 0x68)) { int *p = &F(self, 0x68); *p += delta; func_00498B28((RelocAsset *)*p); }
 { int *p = &F(self, 0x64); if (*p) *p += delta; }
 if (F(self, 0x94)) { int *p = &F(self, 0x94); *p += delta; func_00498AE0((RelocAssetTable *)*p); }
 if (F(self, 0x98)) { int *p = &F(self, 0x98); *p += delta; func_00498B28((RelocAsset *)*p); }
 if (F(self, 0x9C)) { int *p = &F(self, 0x9C); *p += delta; func_00498B28((RelocAsset *)*p); }
 if (F(self, 0xA0)) { int *p = &F(self, 0xA0); *p += delta; func_00498B28((RelocAsset *)*p); }
 R(0xA4, func_003DDD70)
 if (F(self, 0xA8)) { rebase(&F(self, 0xA8), delta); func_00498B28((RelocAsset *)F(self, 0xA8)); }
 R(0xAC, func_00454410)
 R(0xB0, func_003DDD70)
 R(0xB4, func_003DDD70)
 R(0xB8, func_003DDD70)
 R(0xC0, func_003DDD70)
 if (F(self, 0xC4)) { rebase(&F(self, 0xC4), delta); func_00498B28((RelocAsset *)F(self, 0xC4)); }
 R(0xCC, func_003C65E8)
 R(0xD0, func_00427698)
 R(0xD4, func_00427698)
 R(0xD8, func_00454410)
 R(0xDC, func_003E5818)
 D_006214DC = 0;
}

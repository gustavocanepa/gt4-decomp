/* compiler: ee-gcc2.96-no-strict-aliasing */
extern "C" {

typedef float f32;
struct Obj
{
  char pad[0x2D4];
  f32 left;
  f32 unused;
  f32 right;
  char pad2[0x2F4 - 0x2E0];
  f32 bottom;
};
struct Font
{
  char pad[0x24];
  f32 sx;
  f32 sy;
  char pad2[0x74 - 0x2C];
  int flags;
};
extern Font *PDISTD__global_font_manager;
extern const char D_0068DD58[];
extern const char D_0068DD70[];
extern const char D_0068DD78[];
extern void func_004AB2E8(f32, f32, f32);
extern void func_004A7288(f32, f32, f32, f32, f32, f32);
extern void func_00490290(Font *, const char *);
extern void func_00490518(Font *, f32, f32, f32, f32);
extern void func_00490890(Font *, f32, f32);
extern void func_00490950(Font *, const char *, ...);
/* Draw the graph's horizontal reference line and conditional labels, restoring the font flags. */
extern void func_00121688(Obj *self, int upper, int lower, f32 y)
{
  f32 left = self->left;
  const f32 zero = 0.0f;
  f32 right = self->right;
  f32 one = 1.0f;
  float labelX;
  func_004AB2E8(one, one, one);
  func_004A7288(left, y, zero, right, y, zero);
  int flags = PDISTD__global_font_manager->flags;
  func_00490290(PDISTD__global_font_manager, D_0068DD58);
  Font *f = PDISTD__global_font_manager;
  labelX = 16.0f;
  f->sy = 0x1.999998p-2f;
  f->sx = 0x1.999998p-2f;
  func_00490518(PDISTD__global_font_manager, one, one, one, one);
  PDISTD__global_font_manager->flags = 0;
  f32 pos = zero;
  if (upper)
  {
    pos = ((lower) ? (y - 4.0f) : (y + 4.0f)) + one;
  }
  else if (lower)
  {
    pos = (y - 8.0f) + one;
  }
  func_00490890(PDISTD__global_font_manager, labelX, self->bottom - pos);
  func_00490950(PDISTD__global_font_manager, D_0068DD70);
  if (upper)
  {
    pos = ((y + 50.0f) - 8.0f) - 1.0f;
    func_00490890(PDISTD__global_font_manager, labelX, self->bottom - pos);
    func_00490950(PDISTD__global_font_manager, D_0068DD78);
  }
  if (lower)
  {
    pos = ((y - 50.0f) + 4.0f) + 1.0f;
    func_00490890(PDISTD__global_font_manager, 16.0f, self->bottom - pos);
    func_00490950(PDISTD__global_font_manager, D_0068DD78);
  }
  PDISTD__global_font_manager->flags = flags;
}

}

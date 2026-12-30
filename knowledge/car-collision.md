# Car collision layout for SCUS-97328 v1.01

[car_collision.h](../include/car_collision.h) models the complete 0x4F0-byte stride used by the planar car collision solver. Each body has eight corners and eight edges. The enclosing group has space for six cars. A body borrows its group's body array. The car, course and runway pointers refer to external state. All type names here are descriptive. This is a shared header for the 32-bit EE ABI, separate from the generated RTTI headers.

## Why the tables have six entries

- DynamicsConductor__processCollision_Race calls 003F4B20, then 0045BB60 at conductor + 0xDA6C, then 003F4C18. 0045B8C0 initializes this group. 0045B978 puts body i at group + 0xC + i * 0x4F0. The next conductor block starts at 0xF818 (DynamicsConductor__structor_0). The gap from 0xDA78 to 0xF818 is exactly six strides.
- 0045BAE0 passes the car count to 0045C438. For each car, it sums both radii from +0x388, writes the sum at +0x4AC and its square at +0x4C4. Both tables have 0x18 bytes. 0045C488 writes the step duration at +0x4DC. 0045CC60 uses +0x4E0 through +0x4EC for two impact timers and their values.
- The former eight-element radius views in 0045FAD0 and 0045ECB0 would overlap the duration and first timer at indices 6 and 7. Those functions use squared distances and index the table by car. Their loops over eight refer to polygon vertices. The observed count is passed through without a local bounds check.

## Field evidence

| Body offsets | Evidence and interpretation |
| --- | --- |
| 000–007, 48C–4A7 | 0045C170 constructs the chamfered footprint from front and rear extents, half-width and two corner cuts. It scales inertia and stores both reciprocals. 0045F340 multiplies impulse and torque by these values. |
| 008–227 | Eight 0x44-byte vertices. 0045C170 sets local coordinates and radial unit vectors. 0045C750 and 0045C7E8 transform current and predicted positions. 0045C718 carries the predicted vertices into the next step. |
| 228–387 | Eight 0x2C-byte edges. 0045C170 copies consecutive endpoints, computes the outward unit normal and plane offset. 0045D550 records course hits for moving vertices and moving edges. |
| 388–3EB | 0045C170 takes the square root of the largest squared vertex distance. 0045C898 expands the swept bounds by that radius. 0045C5A8 predicts motion over (endTime - startTime) * stepDuration. 0045C668 advances to a selected time. |
| 3EC–407 | 0045C488 chooses between initializing and carrying vertex positions. 0045C648 resets candidates. 0045D8E0 selects the first course collision. 0045ECB0 compares car contact times. 0045D550 treats runway flag 0x2 separately, and 0045DB78 tests its fraction against the selected time. |
| 408–41B | 0045ECB0 stores the selected edge, partner, partner vertex and local hit position. 0045F340 uses that position as a lever arm. 0045F928 uses the partner edge's first endpoint, which equals that vertex by construction. |
| 41C–42F | 0045D8E0 distinguishes our vertex against a course segment from our edge against a course point. 0045E288 rotates the segment tangent to obtain a normal. 0045E450 projects onto the segment. 0045E570 handles the other case. |
| 430–453 | 0045C530 controls participation in car tests. 0045D8E0 and 0045ECB0 accumulate front, rear, course and car contact flags. 0045CC08 combines the course and car flags. 0045E288, 0045E768 and 0045F340 accumulate scaled absolute impulse. 0045B978 supplies the car index and pointer. |
| 454–48B | 003F4B20 writes at conductor + 0xDECC, exactly body + 0x454. The four triples come from car + 0x104, 0x648, 0x66C and 0x684 (last triple in order 0x684, 0x688, 0x680). 0045C488 loads the planar state. 0045C9F8 and 003F4C18 write it back. RigidBodyManager__computeCarCollisionPlane uses (x, height, -y). 0045D8E0 passes area and course to 00395A38. |
| 4A8–4EF | See the capacity proof above. 0045CC60 holds an impact peak for 23 ticks and uses a separate 60-tick decaying threshold. |

## Uncertainty

- Vertex +0x38 remains four unknown bytes repeated eight times. Body +0x38 for the first vertex is **vertex +0x30**, the tangent. 0045CDC8 and 0045CF18 serialize whole vertex records and convert the segment pointer at vertex +0x2C to and from a runway index with stride 16. Whole-record copying alone gives no type for +0x38.
- Vertex flags bit 0 is set by 0045E028 and bit 1 by 0045F340. 0045E9D8 consumes the persistent partner indices. Edge +0x1C is cleared in 0045C170 and tested by 0045CA60. Its precise meaning is open.
- The angular triples are inferred from the copy pattern. Only the final component of each has a demonstrated planar role. The meaning of runway flag 0x2 beyond the crossing test is open. Pointer pointee types are intentionally opaque except the runway vertex record, whose 16-byte stride, XYZ coordinates, signed connection offset at +0xC and flags at +0xE are confirmed by 0045D550 and 0045D0E0.

### What the watchpoint caught

For vertex i the unknown word starts at body offset `0x40 + 0x44*i`. A PCSX2 watchpoint on vertex 3 during wall contact at Tsukuba stopped at 0045DAB4. The paired LDL/LDR at 0045DAB4 and 0045DAB8 selects only vertex bytes 0x30–0x37 and copies the unit tangent to body +0x420. The aligned memory access can touch the adjacent word without using any of its bits.

The save and restore paths do include those bytes. 0045D0D8 reports 0x228 bytes for an eight-byte header and eight vertices. 0045CDC8 copies the unknown word together with the partner index at +0x3C. 0045CF18 restores both. The word lands at record offset `0x1134 + 0x44*i` and participates in the whole-buffer presence test in 0035ABA8.

For edge i the provisional state word is at body offset `0x244 + 0x2C*i`. 0045C340 clears it and 0045CAF0 tests it for nonzero. The adjacent course hit has its own test at 0045CAFC. No nonzero writer for the state word was identified in the reviewed references or observed in the driving session.

### Cross-check against Tourist Trophy

The public Tourist Trophy reconstructions of [00426748](https://github.com/gustavocanepa/tt-decomp/blob/e4947f848402619985f5d4e285b54c4dd862d992/src/engine/unit_00457510_00425300/func_00426748.c) and [00426F08](https://github.com/gustavocanepa/tt-decomp/blob/e4947f848402619985f5d4e285b54c4dd862d992/src/engine/unit_00457510_00426C38/func_00426F08.c) show similar radius tables and eight vertex translations. That game's body stride is 0x4F4. Its vertex array starts at +0xC and the two tables start at +0x4B0 and +0x4C8. All three offsets are four bytes higher than in GT4. The comparison leaves the two open questions above unresolved.

0045D0E0 walks each active vertex contact along its runway polyline and clears bit 0 when the velocity or position fails the cross-product contact test. The backwards wrap computes the final EE address before conversion to a pointer (no transient before-array pointer). 0045C578 forwards the same Body pointer to both the car-contact and runway-contact update passes.

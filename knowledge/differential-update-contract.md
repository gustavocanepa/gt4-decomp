# Per-axle differential update (0036E4B8)

The 294-instruction function is the per-axle wheel torque/slip update called
by 003535B0 immediately after the drivetrain update 0036D818. Alain Lacroix's
near miss was three floating register choices short of a match. Reusing the
now-dead axle-torque local to read and apply the preload is an ordinary
equivalent source form; it matches without inline assembly, volatile,
extra reads or manufactured effects. The register-reuse suggestion was
independently surfaced by a free OpenCode review of the public near miss.

The original 00359510 reads the layout index at engine-info +0x30 and
returns a record from D_00620478 with stride 0x54. Its opaque pointer
contract is used here: the per-function record views are kept local, not
claimed to be recovered original type definitions.

The four 0x54-byte original records were compared with the source data
D_00620474 (table starts at +4). They each have two axle entries; their
active wheel counts are [2,2], [1,1], [1,2], [2,1]. Active indices are
within four wheels, pair indices are either within four wheels or 0x7F
(use the same wheel), and axle-kind indices are 0 or 1. This establishes
the wheel-pair array and per-axle indexing bounds for the actual layouts.
The wheel stride 0xEC, engine pointer +0x10, gear +0x234 and dynamics
+0x104 agree with the original instructions and sibling 0036D818.
The direct caller 003535B0 already passes the same car pointer.

The update and selection getter independently match. The local switch
table still requires the full build's original-data verification before
this function can count as source-linked progress.

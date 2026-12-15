# Renderer scratchpad and packet chains

The [reconstruction of the GS readback builder 004A5178](https://github.com/gustavocanepa/gt4-decomp/pull/126) uses `RenderContext` as a descriptive name for part of the renderer scratchpad. There is no evidence that this memory is an instance of the UI class `mRenderContextPS2`.

Use [spr_base()](../include/spr.h) as the origin for the offsets below. On SCUS-97328 v1.01 it returns `0x70002000`. All offsets and sizes are in bytes. The view ends at `+0x1034`, although the initializer at `004A03C0` clears a much larger region. The prefix also contains live state. The gaps represent existing scratchpad memory whose layout is omitted here.
Use [spr_base()](../include/spr.h) as the origin for the offsets below. On SCUS-97328 v1.01 it returns `0x70002000`. All offsets and sizes are in bytes. The last identified word ends just before `+0x1034`. The EE compiler rounds the partial structure to `0x1038` bytes for alignment. The initializer at `004A03C0` clears `0x1840` bytes at `004A041C`. Neither size establishes the full extent of an original class. Unmodeled ranges and compiler padding may contain live state.

## Recording and submitting a list

Recording and submission are separate operations. [001077F8](../src/startup/unit_00101400/func_001077F8.cpp) alternates between two buffers and opens a main list. [00107878](../src/startup/unit_00101400/func_00107878.cpp) closes that list and submits it only when its argument is zero.

```mermaid
flowchart TD
    Init["004A03C0 clears state and calls 004A02A0 for defaults"] --> Buffer
    Buffer["004A1A00 maps both ends of the buffer"] --> Main
    Main["004A1BB0 opens main list and resets five totals"] --> Record
    Record["Record VIF1 and GIF chains"] -->|optional| Sub["004A1D28 opens a sublist"]
    Sub --> Save["004A1E08 saves emitted mask and restores links"]
    Save --> Replay["004A1EB8 can call the saved chains"]
    Replay --> Record
    Record --> Close["004A1C98 flushes and terminates both chains"]
    Close -->|submit| Start["004A11F8 starts nonzero channel addresses"]
    Close -->|next recording| Buffer
```

The main list and sublist can both be open. Opening another sublist closes the previous one first. `004A1D28` saves the new patch location and the old link in the main header at +8 and +12 when the main list is open. `004A1E08` restores the link and patches the resume address. The sublist header uses its own last eight bytes for the emitted mask. [001226C8](../src/startup/unit_00101400/func_001226C8.cpp) records once and calls the saved pair repeatedly.

## Field map

Names describe observed behavior. The last column identifies code that establishes the behavior. Most matched functions are in [unit_00494578](../src/network/unit_00494578/).

| Offset | Bytes | Member | Evidence |
| --- | ---: | --- | --- |
| `0x000` | 101 | `prefix` | Includes the start of the interrupt block at `+0x50`. |
| `0x065` | 1 | `readbackReadyCount` | `004A11F8` clears it. `004AB668` and the VIF1 handler increment it. `004AB930` clears it for a final descriptor. |
| `0x066` | 46 | `interruptState` | Includes other channel state cleared by `004A11F8`. |
| `0x094` | 4 | `currentReadback` | `004AB98C` stores the mapped descriptor pointer. `004AB8A8` checks it and `004AB9C0` reads its callback data. |
| `0x098` | 136 | `beforeRegisters` | Layout omitted. |
| `0x120` | 80 | `commonRegisters` | Ten 64-bit values. `004A3F98` updates bytes of the fourth value and sets bit 35. |
| `0x170` | 104 | `contextRegisters` | Thirteen 64-bit values shared by two GS tag tables. `004A2558` changes the first value and marks bits 0 and 16. |
| `0x1D8` | 8 | `dirtyRegisters` | `004AB350` clears the selected dirty bits. |
| `0x1E0` | 8 | `emittedRegisters` | `004A1D28` clears it when opening a sublist. `004AB350` accumulates selected bits here. |
| `0x1E8` | 8 | `enabledRegisters` | `004A1BB0` enables the three register groups. |
| `0x1F0` | 4 | `bufferStart` | `004A1A00` saves the supplied address before mapping it. |
| `0x1F4` | 4 | `bufferSizeBytes` | `004A1A00` adds the length directly to the start address. |
| `0x1F8` | 4 | `cursor` | `004A1F60` advances the lower cursor by one quadword. |
| `0x1FC` | 4 | `bufferTop` | [pglAllocatePacket](../src/network/unit_00494578/pglAllocatePacket.cpp) subtracts the requested quadwords times 16. |
| `0x200` | 4 | `addressMode` | `004A1AB0` selects mode 0, 1 or 2. |
| `0x204` | 4 | `addressMask` | The corresponding CPU address prefixes are 0, `0x20000000` and `0x30000000`. |
| `0x208` | 4 | `chainLink` | `004A1FA8` patches the address word it points to, then remembers the next patch site. |
| `0x20C` | 4 | `mainList` | `004A1BB0` records the header. `004A11F8` uses its VIF1 and GIF addresses if no explicit pair is supplied. |
| `0x210` | 4 | `subList` | `004A1D28` records the sublist header. `004A1E08` saves the emitted mask at header offset 8. |
| `0x214` | 8 | `gap` | Covered by the initial clear. No field-specific use confirmed. |
| `0x21C` | 4 | `itemCallback` | `0049CC38` installs the hook. `0049D328` passes a nonzero 16-bit item event. |
| `0x220` | 4 | `readbackCallback` | `004A5178` copies this word into the last descriptor. The original callback prototype is unresolved. |
| `0x224` | 4 | `readbackArgument` | `004AB9C0` passes this word as the second callback argument. |
| `0x228` | 3588 | `unmodeledState` | Intervening scratchpad state. |
| `0x102C` | 4 | `uploadQuadwords` | `004A4DE0` adds the payload size returned by `004A4CF0`. `00499C38` adds the count from its payload REF tag. |
| `0x1030` | 4 | `gifUploadQuadwords` | `004A4F48` adds the payload size returned by `004A4CF0`. [00499508](../src/network/unit_00494578/func_00499508.cpp) accumulates nonzero transfer sizes for a batch on the same GIF chain. |
| `0x228` | 154 | `beforeListFlags` | Includes display state read by `004A2558`. |
| `0x2C2` | 1 | `mainListOpen` | Set by `004A1BB0`, cleared by `004A1C98`. Read by `004A07F8`, `004A1AB0`, `004A1D28`, `004A1E08` and `004AAD78`. |
| `0x2C3` | 1 | `subListOpen` | `004A1D28` checks and sets it. `004A1E08` clears it. |
| `0x2C4` | 3420 | `beforeCounters` | Includes independently indexed channel and cache state. |
| `0x1020` | 4 | `submittedVertices` | `0049FAC8` adds the vertex count. `0049D328` adds the command halfword at +12. |
| `0x1024` | 4 | `submittedTriangles` | `0049FAC8` adds the strip length minus two. `0049D328` uses the halfword at +14. |
| `0x1028` | 4 | `submittedBatches` | `0049FAC8`, `0049BBF0`, `0049C2A8` and `0049C788` increment it. `0049D328` adds the item count at +10. |
| `0x102C` | 4 | `uploadQuadwords` | `004A4DE0` adds the payload size returned by `004A4CF0`. `00499C38` adds the count from its payload REF tag. |
| `0x1030` | 4 | `gifUploadQuadwords` | `00499508` accumulates nonzero transfer sizes. `004A4F48` adds the same helper result while reserving space from `bufferTop`. |

## What the five totals measure

`004A1BB0` zeroes all five words when opening a main list. Their other confirmed reads are read-modify-write updates. No independent display or reporting consumer was established. The counters describe recorded work. They cannot establish how much geometry was visible, how often a saved sublist ran or how many transfers finished.

| Evidence | Interpretation | Confidence |
| --- | --- | --- |
| [pgluTriangleStrip3fv](../src/network/unit_00494578/pgluTriangleStrip3fv.cpp) passes the scratchpad base, a length of at least three and mode zero to [0049FAC8](../src/network/unit_00494578/func_0049FAC8.cpp). `0049FDA0` passes mode one. | With a nonzero word at +0x14 and length at most 64, both paths add `n`, `n - 2` and `1`. A six-vertex strip adds six vertices, four triangles and one batch. | High for strip arithmetic. |
| `0049BE10` updates the triangle total by summing each strip length minus two at `0049C050`, or by subtracting two once at `0049C078`. `0049C6C8` sends up to 20 items per call to `0049C2A8`. | A batch can aggregate several strips. The name `frame` in some local layouts is misleading. | High for the updates. The batch unit varies by producer. |
| `00497838` and `0049D328` both add the unsigned halfwords at command offsets +12, +14 and +10, in that order. | These are precomputed totals. The third is also a loop count. | High for the field correspondence. Counting degenerate or clipped triangles is unresolved. |
| Both upload paths use `004A4CF0` directly or via `004A4CA8`. | The two payload totals count 16-byte units on different chains. | High for observed packet builders. |

The list flags also explain two wide reads. `0049FE28` and `004A1638` test bits 16 through 31 of the little-endian doubleword at +0x2C0. These are exactly the two flag bytes. With neither list open, `0049FE28` clears dirty state without appending packets. `004A1AB0` tests the main flag alone before rebasing the cursors and link.

## Register emission and sublists

[004AB350](../src/network/unit_00494578/func_004AB350.cpp) selects `dirtyRegisters & enabledRegisters`. It removes those bits from the dirty mask and adds them to the emitted mask. [004AB318](../src/network/unit_00494578/func_004AB318.cpp) walks one cached 64-bit word per bit and emits one quadword per set bit. The register groups are visited in this order.

| Mask bits | First cached word | GS tag table |
| --- | --- | --- |
| 32 through 41 | `+0x120` | `D_0062A040` |
| 0 through 12 | `+0x170` | `D_0062A050` |
| 16 through 28 | `+0x170` | `D_0062A060` |

The two context groups reuse the same values with different tags. For example, when bits 0 and 16 are both dirty and enabled, the first word at `+0x170` supplies two payload quadwords. The arrays describe how the writer reads cached state. Individual setters also access packed fields and bytes.

The table below pairs the index used by `004AB318` with the tag bytes at the three addresses above. Register names follow [PS2SDK gs_gp.h](https://github.com/ps2dev/ps2sdk/blob/master/common/include/gs_gp.h). Several destinations also appear in [004A9ED8](../src/network/unit_00494578/func_004A9ED8.cpp). Paired bits and tags follow GS context order. A tag identifies the destination even where the purpose of the cached value is still unclear.

| Word offset | Mask bits | GS tags (hex) | Destination | Cross-check |
| --- | --- | --- | --- | --- |
| +0x120 | 32 | `46` | COLCLAMP | — |
| +0x128 | 33 | `44` | DIMX | — |
| +0x130 | 34 | `45` | DTHE | — |
| +0x138 | 35 | `3D` | FOGCOL | `004A3F98` converts clamped floats and `004A4050` extracts three packed bytes. Both dirty bit 35. |
| +0x140 | 36 | `49` | PABE | Common word 4. |
| +0x148 | 37 | `1A` | PRMODECONT | `004A02A0` sets its low bit. |
| +0x150 | 38 | `22` | SCANMSK | — |
| +0x158 | 39 | `3B` | TEXA | — |
| +0x160 | 40 | `1C` | TEXCLUT | — |
| +0x168 | 41 | `3F` | TEXFLUSH | — |
| +0x170 | 0, 16 | `4C/4D` | FRAME | `004A2558` updates the low four bytes and dirties both contexts. |
| +0x178 | 1, 17 | `18/19` | XYOFFSET | Context word 1. |
| +0x180 | 2, 18 | `4A/4B` | FBA | Context word 2. |
| +0x188 | 3, 19 | `4E/4F` | ZBUF | `004A02A0` clears bit 32 of the cached value. |
| +0x190 | 4, 20 | `40/41` | SCISSOR | Context word 4. |
| +0x198 | 5, 21 | `42/43` | ALPHA | `004A2908` writes two bytes and sets mask `0x200020`. |
| +0x1A0 | 6, 22 | `47/48` | TEST | `004A1638` sets mask `0x400040`. |
| +0x1A8 | 7, 23 | `08/09` | CLAMP | Context word 7. |
| +0x1B0 | 8, 24 | `16/17` | TEX2 | — |
| +0x1B8 | 9, 25 | `14/15` | TEX1 | Context word 9. |
| +0x1C0 | 10, 26 | `06/07` | TEX0 | — |
| +0x1C8 | 11, 27 | `34/35` | MIPTBP1 | — |
| +0x1D0 | 12, 28 | `36/37` | MIPTBP2 | — |

When a sublist closes, `004A1E08` copies the emitted mask into the sublist header and the dirty mask. When another list calls it, `004A1EB8` loads the saved mask. This explains why the renderer tracks emitted and dirty registers separately.

## Image uploads

Both drafts call [004A4CF0](../src/network/unit_00494578/func_004A4CF0.cpp) to set up a host-to-local transfer. A zero result leaves the chain and counters unchanged. Otherwise the first CNT covers five setup entries and one IMAGE tag. Each REF points directly into the caller's pixel buffer for up to `0x7FF8` quadwords. The caller must keep those pixels available until DMA finishes. Only the final IMAGE sets EOP. The counters exclude command packets.

- [004A4DE0](../near_misses/func_004A4DE0.cpp) advances `cursor` through the VIF1 DIRECTHL stream. The first chunk takes eight command quadwords. Each continuation takes three for CNT, IMAGE and REF.
- [004A4F48](../near_misses/func_004A4F48.cpp) allocates downwards from `bufferTop`. The first GIF block takes nine command quadwords and each continuation takes four. Each block includes a NEXT tag. The writer patches the previous link with the low 28 bits of the block address and leaves `chainLink` pointing at the new NEXT address word for the next writer.

The original loops have the same eleven instructions, allowing for register names, from the chunk comparison through the advance past IMAGE at `004A4EB8` and `004A5018`. With direct stores or the inline IMAGE method, the compiler clears the register list early on the VIF1 path. On the GIF path it starts the address mask early instead. The original GIF code loads the mask after both IMAGE stores and the advance. Its mask uses `a2` and the remaining count uses `a3`. The draft reverses those assignments. A shorter mask lifetime could explain the allocation difference.
The matched batch writers distinguish the two payload counters. [00499C38](../src/network/unit_00494578/func_00499C38.cpp) advances the VIF1 cursor and adds payload quadwords at `+0x102C`. [00499508](../src/network/unit_00494578/func_00499508.cpp) reserves GIF space from `bufferTop`, patches `chainLink` and accumulates payload at `+0x1030`.

The unmatched builders `004A4DE0` and `004A4F48` use the same pair of counters. Both add the result of [004A4CF0](../src/network/unit_00494578/func_004A4CF0.cpp) before splitting the payload into chunks. For example, the GIF path reserves 144 bytes initially and 64 bytes per continuation. Those bytes hold commands and do not contribute to the payload count.

## Command space and readback

The two cursors move toward each other. [004A1A98](../src/network/unit_00494578/func_004A1A98.cpp) computes the free space as the byte difference between them. Subtracting two `u32 *` values directly in C++ would count words. [004A1AB0](../src/network/unit_00494578/func_004A1AB0.cpp) can remap both cursors and the link pointer while preserving null pointers. DMA destinations use a different encoding, with bit 31 selecting scratchpad.

`004A5178` appends a tag, the six quadwords written by `004ABB88`, and 16-byte readback descriptors. Each descriptor holds the quadword count, DMA destination, callback or continuation marker, and callback argument. A transfer of exactly `0xFFF8` quadwords uses one final descriptor. A transfer of `0xFFF9` uses a full descriptor marked 1 and a final one-quadword descriptor carrying the callback words.

The GS and VIF1 DMA handlers count readiness at `+0x65`. They pass a pointer to `+0x50` into `004AB930`, so that function's offsets `+0x15` and `+0x44` refer to scratchpad offsets `+0x65` and `+0x94`. The latter holds the current descriptor. Marker 1 keeps the transfer ready for the next chunk. A final descriptor clears readiness so the completion path can invoke a nonzero callback with the encoded DMA destination and argument. The call ignores the return value. The original return type and argument types cannot be inferred from that alone.

## Limits of the reconstruction

The counter evidence comes from following scratchpad pointers through calls and checking the bounds of indexed accesses. In particular, `004A1BB0` clears an array of five words. Searching only for the last field offset misses this reset. Indirect calls and computed indices may hide other uses.

Mixed-width accesses still need care. `004A1BB0` also touches bytes outside the named fields. In `004AB930`, distinguish the current descriptor from the incremented DMA channel address. Preserve the volatile access in `004A1A88` and check whether the caller supplies the full scratchpad base or the interrupt block at `+0x50`.

## Using the shared header

The [shared RenderContext](../include/render_context.h) covers the register writer, packet header allocator, readback builder and both image upload drafts. Check the base address before adopting it in other functions. Compare offsets on the EE compiler, where pointers are four bytes and `unsigned long` is eight. Preserve each function's byte or quadword units, pointer base, volatile accesses and compiler profile. Rejudge every changed function and verify the linked image. The separate item hook and readback callback should remain distinct.

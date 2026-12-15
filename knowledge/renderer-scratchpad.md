# Renderer scratchpad and packet chains

The [reconstruction of the GS readback builder 004A5178](https://github.com/gustavocanepa/gt4-decomp/pull/126) uses `RenderContext` as a descriptive name for part of the renderer scratchpad. There is no evidence that this memory is an instance of the UI class `mRenderContextPS2`.

Use [spr_base()](../include/spr.h) as the origin for the offsets below. On SCUS-97328 v1.01 it returns `0x70002000`. All offsets and sizes are in bytes. The view ends at `+0x1034`, although the initializer at `004A03C0` clears a much larger region. The prefix also contains live state. The gaps represent existing scratchpad memory whose layout is omitted here.

## Field map

The names below follow the readback builder. The last column identifies code that establishes the behavior. Most matched functions are in [unit_00494578](../src/network/unit_00494578/).

| Offset | Bytes | Member | Evidence |
| --- | ---: | --- | --- |
| `0x000` | 288 | `prefix` | Mostly unmodeled. The interrupt state at `+0x50` is described below. |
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

## Register emission and sublists

[004AB350](../src/network/unit_00494578/func_004AB350.cpp) selects `dirtyRegisters & enabledRegisters`. It removes those bits from the dirty mask and adds them to the emitted mask. [004AB318](../src/network/unit_00494578/func_004AB318.cpp) walks one cached 64-bit word per bit and emits one quadword per set bit. The register groups are visited in this order.

| Mask bits | First cached word | GS tag table |
| --- | --- | --- |
| 32 through 41 | `+0x120` | `D_0062A040` |
| 0 through 12 | `+0x170` | `D_0062A050` |
| 16 through 28 | `+0x170` | `D_0062A060` |

The two context groups reuse the same values with different tags. For example, when bits 0 and 16 are both dirty and enabled, the first word at `+0x170` supplies two payload quadwords. The arrays describe how the writer reads cached state. Individual setters also access packed fields and bytes.

When a sublist closes, `004A1E08` copies the emitted mask into the sublist header and the dirty mask. When another list calls it, `004A1EB8` loads the saved mask. This explains why the renderer tracks emitted and dirty registers separately.

## Image uploads

Both drafts call [004A4CF0](../src/network/unit_00494578/func_004A4CF0.cpp) to set up a host-to-local transfer. A zero result leaves the chain and counters unchanged. Otherwise the first CNT covers five setup entries and one IMAGE tag. Each REF points directly into the caller's pixel buffer for up to `0x7FF8` quadwords. The caller must keep those pixels available until DMA finishes. Only the final IMAGE sets EOP. The counters exclude command packets.

- [004A4DE0](../near_misses/func_004A4DE0.cpp) advances `cursor` through the VIF1 DIRECTHL stream. The first chunk takes eight command quadwords. Each continuation takes three for CNT, IMAGE and REF.
- [004A4F48](../near_misses/func_004A4F48.cpp) allocates downwards from `bufferTop`. The first GIF block takes nine command quadwords and each continuation takes four. Each block includes a NEXT tag. The writer patches the previous link with the low 28 bits of the block address and leaves `chainLink` pointing at the new NEXT address word for the next writer.

The original loops have the same eleven instructions, allowing for register names, from the chunk comparison through the advance past IMAGE at `004A4EB8` and `004A5018`. With direct stores or the inline IMAGE method, the compiler clears the register list early on the VIF1 path. On the GIF path it starts the address mask early instead. The original GIF code loads the mask after both IMAGE stores and the advance. Its mask uses `a2` and the remaining count uses `a3`. The draft reverses those assignments. A shorter mask lifetime could explain the allocation difference.

## Command space and readback

The two cursors move toward each other. [004A1A98](../src/network/unit_00494578/func_004A1A98.cpp) computes the free space as the byte difference between them. Subtracting two `u32 *` values directly in C++ would count words. [004A1AB0](../src/network/unit_00494578/func_004A1AB0.cpp) can remap both cursors and the link pointer while preserving null pointers. DMA destinations use a different encoding, with bit 31 selecting scratchpad.

`004A5178` appends a tag, the six quadwords written by `004ABB88`, and 16-byte readback descriptors. Each descriptor holds the quadword count, DMA destination, callback or continuation marker, and callback argument. A transfer of exactly `0xFFF8` quadwords uses one final descriptor. A transfer of `0xFFF9` uses a full descriptor marked 1 and a final one-quadword descriptor carrying the callback words.

The GS and VIF1 DMA handlers count readiness at `+0x65`. They pass a pointer to `+0x50` into `004AB930`, so that function's offsets `+0x15` and `+0x44` refer to scratchpad offsets `+0x65` and `+0x94`. The latter holds the current descriptor. Marker 1 keeps the transfer ready for the next chunk. A final descriptor clears readiness so the completion path can invoke a nonzero callback with the encoded DMA destination and argument. The call ignores the return value. The original return type and argument types cannot be inferred from that alone.

## Using the shared header

The [shared RenderContext](../include/render_context.h) covers the register writer, packet header allocator, readback builder and both image upload drafts. Check the base address before adopting it in other functions. Compare offsets on the EE compiler, where pointers are four bytes and `unsigned long` is eight. Preserve each function's byte or quadword units, pointer base, volatile accesses and compiler profile. Rejudge every changed function and verify the linked image. The separate item hook and readback callback should remain distinct.

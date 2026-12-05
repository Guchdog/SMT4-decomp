# Static loader audit: executable padding at `0x003fe640`

## Conclusion

For the pinned private Azahar loader source and configured SMT IV layout, `0x003fe640` is part of the original image’s page-aligned text and is statically loadable/mapped as guest executable memory when a matching IPS is found. This proves loader viability on the original base image only; it does not prove that the range remains available in the current cumulative H2 image. This is a static code-path conclusion, not an emulator observation or native-console proof.

The metadata sets text VMA `0x00100000`, exact size `0x002fe624`, and page-aligned size `0x002ff000`. The candidate file offset is `0x003fe640 - 0x00100000 = 0x002fe640`; its 80 bytes end at file offset `0x002fe690`. Both are within the aligned text interval `[0,0x002ff000)`, leaving `0x970` bytes before the next segment. The pinned `code.bin` is `0x377000` bytes; bytes `[0x2fe624,0x2ff000)` are 2,524 zeros, including the full 80-byte candidate range `[0x2fe640,0x2fe690)` (range SHA-256 `5b6fb58e61fa475939767d68a446f97f1bff02c0e5935a3ea8bb51e6515783d8`).

## Loader chain and exact evidence

The inspected private Azahar source is checkout `219d743a1e698101fe1ab8bef43e6563126c3c27`; `ncch.cpp` matches the packet hash. File paths below are relative to `build/agent-work/H2-semantic/h2-private-azahar-source/azahar/`.

1. `src/core/loader/ncch.cpp:343-345`: `AppLoader_NCCH::ReadCode` asks `LoadSectionExeFS(".code", buffer)`. `LoadExec` obtains this vector at lines 129-131.
2. `src/core/file_sys/ncch_container.cpp:409-438,480-501`: `.code` is loaded from the ExeFS section (or a drop-in `code.bin` override). Compressed `.code` is decompressed into `buffer`; uncompressed `.code` is read into it. `config/game_info.json:9-25` records the concatenated text/rodata/data file layout; the aligned lengths sum to `0x377000`, exactly the pinned `code.bin` length.
3. `src/core/loader/ncch.cpp:142-164`: code offset is 0; guest text address comes from ExHeader; code segment size is `text.num_max_pages * CITRA_PAGE_SIZE`; rodata starts at the code segment's file offset plus its allocated size. With the configured text `aligned_size=0x2ff000`, the padding through offset `0x2fefff` is in that segment.
4. IPS is applied before `codeset->memory` is set and before process creation (`ncch.cpp:166-174`). `src/core/file_sys/ncch_container.cpp:507-555` selects the first existing patch from its ordered path list. For this title, the Luma path is `luma/titles/00040000000E5C00/code.ips`; other Azahar mod and `.exefsdir` code.ips paths are listed there too. Only the first found patch is applied.
5. `src/core/file_sys/patch.cpp:17-55`: IPS records use their 24-bit file offset directly into the existing `code` vector. Normal and RLE records fail if `offset+length > buffer.size()`; the patcher does not extend the vector. `0x2fe640+80` is within the existing `0x377000` image, so no section-size change is needed for this cave.
6. `src/core/hle/kernel/process.cpp:234-245`: `Process::Run` allocates each segment at its CodeSet address/size, copies `segment.size` bytes from `codeset->memory + segment.offset`, and maps `CodeSegment()` with `VMAPermission::ReadExecute`. `src/core/memory.h:30-36` defines the emulated ARM page size as `0x1000`. The cave is in the last allocated text page `[0x3fe000,0x3ff000)`.

Therefore, assuming the launched NCCH's decompressed `.code` matches the configured pinned code image and its ExHeader page count matches the configuration, a valid IPS record can change bytes at `0x2fe640`, Azahar carries those patched bytes into the text segment, and the guest mapping includes that page with execute permission. The patch itself must be installed at one of the loader's recognized paths and must fit the preexisting code vector.

## Identity and limits

Packet-frozen inputs all still match. Additional source identities inspected:

- `ncch.cpp`: SHA-256 `53035e71bc7433b5c36f0bd3d7ec02bfb888629e476141e62df259fea0d0887d` (packet input).
- `src/core/file_sys/ncch_container.cpp`: `7f805e07b91679cdae052f56e3fcf1d621f82cbe9b4ea0e895645b385c044632`.
- `src/core/file_sys/patch.cpp`: `e0e55798be2e4e6798c2093bf9412a80fac12eb33bdac40a218e196177c48888`.
- `src/core/hle/kernel/process.cpp`: `9f89b6deeb32292b7c5761d13f5186d2f33063a5828eaa5060a3cf175a29f259`.
- `src/core/hle/kernel/process.h`: `942397b1c18f6ac23f1c4f437ebf7b01183b798ee3fab24e5606aab2a7ea1344`.
- `src/core/memory.h`: `98e8f12fdce6f60f0c747a763bf3f34d9730cc1429c8a3f5bf1ef422dccd6c31`.
- `src/core/file_sys/ncch_container.h`: `782ae7370ab340d316f36e2118a7695487b44e512725f87a4ec5d372f3ec166e`.
- `config/game_info.json`: `5b9f1fa5114e9a460c9e2d7ca045d882c17ff8f93d70e358b1834141a0d4dbdd`.
- `extracted/exefs/code.bin`: `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`.

The 4 KiB page size and RX mapping describe Azahar's emulated guest memory. This static audit did not inspect a physical 3DS loader, install an IPS on hardware, or establish native-console behavior for bytes beyond ExHeader `text.code_size`. It also did not launch Azahar, inspect a real NCCH's decompressed `.code` during load, verify which patch file wins in the user's configured profile, or execute a branch from the cave. Those are runtime/package/hardware checks beyond this assigned static-only audit.


## Cumulative H2 image conflict (follow-up)

A follow-up checked the accepted cumulative H2 image referenced by `config/agent-workflows/h2.json`, task `h2-thumb-reintegrated-image-review`, at `build/agent-work/H2-semantic/h2-thumb-reintegrate-final-image/run-004/combined-build-final/`. Its manifest assigns the shared cave `[0x003fe624,0x003ff000)` (capacity 2,524 bytes) to the combined patch; `calc_body` occupies `[0x003fe624,0x003fee54)` (2,096 bytes), followed by the Draw helper/string and Secondary body. The manifest's IPS record at file offset `0x2fe624` has length 2,524 bytes. Only 8 cave bytes remain after the complete H2 placement.

I independently verified that this manifest's `patched_sha256` matches `code.combined.bin`, its `ips_sha256` matches `code.combined.ips`, and applying that IPS to the pinned original reproduces the exact image. In the cumulative image, guest interval `[0x003fe640,0x003fe690)` (file offset `[0x2fe640,0x2fe690)`) is 28 bytes into the Calc body. Of those 80 bytes, 63 differ from the original and are nonzero; the original interval was all zero. The staged range SHA-256 is `6e60746e12e32d2851c61b341b4e5d7e9dbde88c6e6abfa5f456668ef8cbc541`. The Calc manifest also has a local reference targeting `0x003fe670`, inside this interval. Therefore the proposed 80-byte `0x003f3454` candidate at `0x003fe640` would overwrite live Calc code/reference material in the cumulative image. **Do not use this placement in the accumulated H2 patch.**

Identity of the cumulative artifacts checked:

- `config/agent-workflows/h2.json`: SHA-256 `904561c29d003030aa143d46dfb74381a737326437059fdca38d0dec47ae00ad`.
- `build/agent-work/H2-semantic/h2-thumb-reintegrate-final-image/run-004/combined-build-final/manifest.json`: `4002ab29da801d36eafd17fd728d0473f50d7d10ec6c786ba3135b6b431140cf`.
- `.../code.combined.bin`: `cd095feb4c8034874a2ef4661356cb131e0e240cfc907f454f12b83d05c13bf4`.
- `.../code.combined.ips`: `08dc412ae2045858cc5e087ca97527edd32622311c2bd0b9a219276fec7ba758`.

Conservative next step: leave `0x003f3454` original in the current H2 image. Either obtain a semantic candidate that fits its 76-byte original interval and revalidate its caller/helper contract, or commission a separate full-manifest executable-placement and reference audit before proposing any other location. Do not infer another free cave from zero-filled bytes in the base image; cumulative H2 owns nearly all of this aligned text tail.

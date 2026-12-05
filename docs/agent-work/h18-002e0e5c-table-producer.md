# H18 table producer audit: `0x004e31a0`

## Result

No producer or initialization routine for the 256-word conversion table was established. Static evidence supports that it is a shared BSS dependency, but not its contents, writer, or initialization order. `0x002e0e5c`'s consumer contract and caller analysis are in [boundary contract](h18-002e0e5c-boundary-contract.md); this audit does not add dynamic evidence.

## Image bounds and bytes

Pinned `extracted/exefs/code.bin` SHA-256 is `1f98884fe997af22e032a14c51a46c872b05b0e079a0f29e307b0e059cfaa558`, size `0x377000`, mapped at `0x00100000`. `config/game_info.json` places initialized data through aligned end `0x00477000`; BSS is `[0x00477000,0x004ee7f0)`. The table's required extent is `[0x004e31a0,0x004e35a0)`, within BSS. The file ends at `0x00477000`, so it contains no bytes from the table range (nor any BSS writer's result). A comment in `tools/batch32_c_part18_experiment.py` says the table is “already populated from code.bin”; that is false for this pinned image/address mapping and must not be used as evidence. Its synthetic Unicorn setup instead supplies an explicit deterministic table.

## Static reference scan

A reproducible exact little-endian word scan of the pinned image found `0x004e31a0` at virtual addresses `0x0010a57c`, `0x002b03a8`, `0x002b1c88`, `0x002b851c`, and `0x002e10a0`. The `0x002e10a0` literal is the consumer identified in the boundary contract. The `0x002b03a8` and `0x002b851c` surrounding literal pools also contain `0x004e35a0`; `0x0010a57c` is followed by the same adjacent pair. These are exact pointer-valued words at candidate literal/data locations; without reliable disassembly/xref reconstruction for all mixed code/data regions, each occurrence is not individually proven to be an executed load. They indicate shared pointer material in the image, not a producer or evidence of writes. No additional exact absolute-address word appears elsewhere in the image, and no table bytes are initialized in the image.

The scan only finds exact pointer literals. It does not prove that all code paths are accounted for: computed addresses, aliases, relocation/setup code, indirect callees, or data-driven writes can evade an exact-constant scan. The BSS may be populated by startup/runtime code outside this image or via a computed/indirect writer. I therefore cannot claim there is no producer.

## Safe next evidence

Do not treat the synthetic table in `tools/h18_002e0e5c_experiment.py` as recovered production state. It validates conversion indexing against a fixture only. Before promotion, obtain a paired offline capture from the pinned original runtime at a controlled first call to `0x002e0e5c` (or its real caller): capture all `0x400` bytes `[0x004e31a0,0x004e35a0)`, caller/input words, `s0..s4`, entry PC/call stack, and initialization phase. Repeat from a fresh process and compare captures to establish determinism. To identify a producer, trace writes to that exact range from process startup through the consumer and retain writer PCs/call stacks; capture at the consumer alone establishes contents, not provenance. Then feed the same captured table fixture into original and candidate offline differentials, with table-index boundaries and negative controls. Keep the runtime capture as private evidence; do not alter production inputs.

No emulator or runtime was used for this task. Static table-content and producer questions remain blocked on runtime capture or an independently recovered initialization routine.


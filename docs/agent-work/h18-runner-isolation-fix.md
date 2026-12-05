# H18 runner isolation fix

The nullable getter runner temporarily retargets `h18_signed_byte_production` by changing its `FUNC` and `validate_leaf` globals. Its public `run` now snapshots and restores both in a `finally` block, including when a check raises; no production function or differential comparison was changed.

The new exception-path regression failed before the fix (`FUNC` remained `0x0014ec5c`) and passed after it. Both focused modules passed together in each order (5 tests each): `python -m unittest tests.test_h18_nullable_getter_production tests.test_h18_signed_byte_production -v` and `python -m unittest tests.test_h18_signed_byte_production tests.test_h18_nullable_getter_production -v`. Existing seeded/direct/caller/negative-control assertions remain in place.

The temporary retargeting still uses shared mutable module state while a run is in progress; overlapping concurrent calls in one Python process are not supported. No emulator or game runtime was run.

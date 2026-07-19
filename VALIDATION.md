# Validation Notes

Short record of what the test suite (`tests/test_validator.cpp`) covers
and why, in the spirit of the test-case documentation a diagnostics
company would expect alongside validation logic.

| # | Case | Expected behavior | Why it matters |
|---|------|--------------------|-----------------|
| 1 | All readings within assay range | Sample marked `Complete`, no faults | Baseline happy path |
| 2 | One reading outside its sensor's range | Sample marked `Flagged`, one fault recorded with the reason | Core safety behavior -- a single bad reading must not be silently accepted |
| 3 | Reading for a sensor type not defined in the assay | Sample marked `Flagged` | Guards against instrument misconfiguration or data corruption introducing readings the protocol never asked for |
| 4 | Sample with zero readings | Sample marked `Flagged`, not `Complete` | Prevents an empty/failed read from being reported as a clean pass |
| 5 | Reading exactly at the min/max boundary | Treated as in-range (`Complete`) | Confirms boundary values are inclusive, not silently rejected off-by-one |

## Known limitations (not yet handled)

- Duplicate readings for the same sensor on one sample are all
  validated independently; there's no "most recent reading wins"
  logic yet.
- No timestamp-based staleness check (a reading from an hour ago is
  currently treated the same as one from a second ago).
- Assay definitions are hardcoded in `main.cpp` rather than loaded
  from a config file, so adding a new assay currently requires a
  recompile.

## Malformed input handling

`Reader::readCsv` skips rows that don't have exactly 4 fields, and
rows where the value/timestamp fields aren't parseable numbers,
rather than throwing and aborting the whole run. This means a single
corrupted line in a large instrument data file doesn't take down
processing for every other sample -- at the cost of that row's data
being silently dropped rather than surfaced as its own fault. A
future iteration should route malformed rows into a
`faults.csv`-style record too, instead of dropping them.

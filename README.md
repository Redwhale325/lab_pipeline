# Lab Instrument Data Pipeline

A C++ engine that simulates part of a diagnostic instrument's data
path: it ingests raw sensor readings for lab samples, validates them
against a named test protocol (an "assay"), and reports which
samples passed and which were flagged for review. A small Python
layer consumes the engine's output for reporting.

The goal of this project is to practice the kind of code a
diagnostics/medical-device company writes: typed domain objects,
OOP abstractions that isolate change (new sensor types, new assays),
explicit state tracking per sample, and a fault/audit trail instead
of silent failure.

## Architecture

```
CSV of raw readings
        |
        v
     Reader            parses rows into Sample objects
        |
        v
     Sample             id, list of Readings, lifecycle status
        |
        v
  ResultValidator        checks each Reading against the Assay
        |         \
        v          v
   results.csv   faults.csv
        |
        v
  python/analyze.py      summarizes results for a human
```

**Core classes**
- `Sensor` (abstract) / `TemperatureSensor` / `AbsorbanceSensor` --
  each sensor type knows its own valid range. Adding a new sensor
  type means adding a new subclass, not editing the validator.
- `Assay` -- a named test protocol; owns the set of sensors (and
  ranges) a sample must satisfy.
- `Sample` -- a sample's id, its readings, and its lifecycle status
  (`Queued -> Running -> Complete` or `Flagged`).
- `ResultValidator` -- drives a `Sample` through validation against
  an `Assay` and records `ValidationFault`s for anything that failed,
  the way a real instrument would need an auditable fault record.
- `Reader` -- parses the CSV input into `Sample` objects.

## Building

Requires CMake 3.10+ and a C++17 compiler.

```bash
mkdir build && cd build
cmake ..
make
```

This produces two executables in `build/`:
- `lab_pipeline` -- the main console runner
- `run_tests` -- the test suite

## Running

```bash
./build/lab_pipeline data/sample_readings.csv
```

This writes `results.csv` (one row per sample: id, status, reading
count) and `faults.csv` (one row per validation failure, with the
reason) into the working directory.

Then, optionally, summarize with the Python layer:

```bash
python3 python/analyze.py build/results.csv build/faults.csv
```

## Testing

```bash
cd build && ./run_tests
# or: ctest
```

Tests are self-contained (no external framework dependency) so the
project builds with nothing beyond CMake + g++. See `VALIDATION.md`
for what's covered and why.

## Possible next steps

- Load assay definitions from a config file (JSON/YAML) instead of
  hardcoding them in `main.cpp`.
- Swap the test runner for Catch2 or GoogleTest for richer assertion
  macros and test discovery.
- Expose the C++ engine to Python directly via `pybind11` instead of
  going through CSV files, so Python can drive validation
  interactively (e.g. from a notebook).
- Add a `Sample` history log (timestamped status transitions) for a
  fuller audit trail.

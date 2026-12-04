# shipcalc: Parasoft C/C++test application coverage demo (Linux CLI + CMake)

A small, self-contained C project that demonstrates the complete Parasoft
C/C++test application-coverage workflow from the command line on Linux:

1. **Instrument** the project for line coverage during the CMake build
   (`cpptestcc` is wrapped around every compile command).
2. **Run** the instrumented program with a variety of inputs so different
   code paths execute (valid commands, boundary values, error paths, and a
   batch file with valid, boundary and malformed rows).
3. **Report**: generate the Parasoft HTML coverage report from the
   coverage log (`.clog`) with `cpptestcli -config "builtin://Coverage"`.

Everything ships with the project: the sample application, the CMake
coverage integration file, and scripts that run each step.

**Narrated demo (2:15)**: [watch on YouTube](https://www.youtube.com/watch?v=LAkwX7W4yjM)
or open `docs/video/parasoft-coverage-linux-demo.mp4` in this repository.

```
                       instrumented build                run with inputs
  C sources ──> cmake ──────────────> shipcalc ──> ./shipcalc calc 2.5 240
                 (cpptestcc wraps            ./shipcalc batch data/shipments.csv
                  every compile)                    │
                                                    │ coverage written at exit
                                                    v
                                       build/cpptest-coverage/shipcalc/shipcalc.clog
                                                    │
                                                    v
                     cpptestcli -config "builtin://Coverage" -input shipcalc.clog
                                                    │
                                                    v
                                       reports/coverage/report.html
```

## Prerequisites

- Linux (tested on Ubuntu 24.04 in WSL2; any glibc Linux works)
- Parasoft C/C++test Professional, standalone CLI distribution
  (`cpptestcli` and `bin/cpptestcc` executables). The scripts expect its
  installation directory in the `CPPTEST_HOME` environment variable, or
  you can pass it as the first argument to the scripts.
- CMake 3.16 or newer, GNU GCC (any version from 7 to 15; the scripts
  detect the right C/C++test compiler configuration automatically)
- A valid Parasoft license reachable from the machine (DTP network
  license or local license). The license is only needed for **step 3**
  (report generation); instrumenting and running needs no license.

## Quick start

```bash
export CPPTEST_HOME=/opt/parasoft/cpptest     # your C/C++test install dir
cd cpptest-coverage-demo

# one-time: configure your license for report generation
cp license.properties.example license.properties
vi license.properties

# full pipeline: instrument, exercise, report
./scripts/run_all.sh
```

Open the result: `reports/coverage/report.html` in a browser.

Or run the steps individually:

```bash
./scripts/01_build_instrumented.sh      # cmake + cpptestcc instrumented build
./scripts/02_run_coverage_scenarios.sh  # run app with 33 input scenarios
./scripts/03_generate_report.sh         # cpptestcli -> HTML coverage report
```

## What the sample application is

`shipcalc` is a shipping cost calculator with deliberately branch-rich
business logic so the coverage report has many paths to show:

| command | purpose |
|---|---|
| `calc <weight_kg> <distance_km> [options]` | price one shipment; options: `--express`, `--fragile`, `--insurance=<value>`, `--dims=LxWxH` (volumetric weight) |
| `batch <file.csv>` | price a CSV of shipments; rows include boundary values, business-limit rejections and malformed data |
| `rates` | print the rate card |
| `help`, `version` | usage and version |

Business rules (all in `src/pricing.c`): four weight tiers, four distance
zones (A to D), express multiplier, fragile fee, two insurance rates
(boundary at 1000.00), a bulk pallet fee at 25 kg and up, and a two-step
volume discount. `src/parser.c` does strict numeric parsing with overflow
checks, and `src/batch.c` processes CSV rows with per-row error reporting.

## What each script does

| script | what it does |
|---|---|
| `scripts/common.sh` | shared helpers: locate `CPPTEST_HOME`, map the installed gcc to a C++test compiler id (`gcc_13-64` etc.) |
| `scripts/01_build_instrumented.sh` | clean CMake configure with `-DCPPTEST_COVERAGE=ON`, builds the coverage runtime plus the instrumented `shipcalc`, verifies sources were actually instrumented |
| `scripts/02_run_coverage_scenarios.sh` | runs 33 scenarios (happy paths, every error branch, overflow values, batch mode) into `coverage_runs.log`; appends everything to one coverage session; fails if a scenario exits with the wrong status |
| `scripts/03_generate_report.sh` | runs `cpptestcli -config "builtin://Coverage"` on the `.clog` and writes `reports/coverage/report.html` |
| `scripts/run_all.sh` | runs 1, 2, 3 in order |
| `scripts/clean.sh` | removes `build/`, `reports/`, `coverage_runs.log` |

## How the instrumentation works

The project carries a copy of Parasoft's CMake extension
(`cmake/cpptest-coverage.cmake`). When you configure CMake with
`-DCPPTEST_COVERAGE=ON`:

- every compile command is prefixed with
  `cpptestcc -line-coverage -compiler <id> ...` (line coverage by default;
  see "Other coverage metrics" below);
- the extension builds the C/C++test coverage runtime from
  `$CPPTEST_HOME/runtime` and links it into `shipcalc` (statically);
- the runtime writes the coverage log to
  `build/cpptest-coverage/shipcalc/shipcalc.clog` when the application
  exits (auto-finalization).

Coverage accumulates across **all runs** of the instrumented binary until
the `.clog` file is consumed by `cpptestcli`, so running 33 scenarios
produces one merged coverage picture. To start a fresh session, delete
`build/cpptest-coverage/shipcalc/shipcalc.clog` (script 2 does this
automatically).

## License setup (license.properties)

`scripts/03_generate_report.sh` passes `license.properties` to cpptestcli
via `-localsettings`. Two options:

**A. DTP network license** (recommended; fill in your server and user):

```
parasoft.eula.accepted=true
cpptest.license.use_network=true
cpptest.license.network.edition=server_compliance_edition
dtp.url=https://dtp.mycompany.com:8443
dtp.user=admin
dtp.password=<encoded password>
```

**B. Local license:**

```
parasoft.eula.accepted=true
cpptest.license.use_network=false
cpptest.license.local.password=<license password>
```

Get your machine id with `"$CPPTEST_HOME/cpptestcli" -machineId`.
The `dtp.password` value must be the Parasoft-encoded form; the easiest
way to obtain it is to copy the license lines from a working
`cpptestcli.properties` or Eclipse C/C++test installation.

## Reading the report

`reports/coverage/report.html` shows:

- **Summary - Test Execution** with the overall line coverage percentage
  and a coverage chart;
- **Coverage** tree: expand `Total` to browse per-directory, per-file and
  per-function line coverage (covered/total executable lines);
- the coverage data XML (`coverage.xml`) next to it, suitable for
  downstream tooling and DTP upload.

Note: the CLI HTML report gives percentages per file/function. The
line-by-line annotated source view (green/red per line) comes from the
Parasoft IDE integration: import `coverage.xml` into the Parasoft Coverage
view in Eclipse. The next section shows the verified steps and screenshots.

With the shipped scenario set you should see roughly **96%** line
coverage. The remaining lines are defensive error handling that no CLI
input in the set reaches (for example the `default` case of
`quote_status_text`), which makes a good exercise: add scenarios to
`scripts/02_run_coverage_scenarios.sh` or rows to
`data/shipments.csv` and watch the number move.

## See the coverage highlighted in the source (Eclipse IDE)

The CLI report gives you percentages. To see exactly which lines ran
(green) and which did not (red) inside the source editor, open the same
`coverage.xml` in the Parasoft Coverage view of the C/C++test Eclipse
plugin. This was verified with Eclipse IDE for C/C++ 2024-12 and the
C/C++test 2026.1.3 Eclipse plugin on Ubuntu 24.04 in WSL2:

![Eclipse: pricing.c with green and red coverage markers and the Coverage view](docs/images/eclipse-coverage-pricing.png)

Step by step:

1. **Run the CLI pipeline first.** The IDE step consumes the same
   `reports/coverage/coverage.xml` that script 3 produces; it does not
   replace the scripts.
2. **Install the Eclipse plugin.** The standalone C/C++test installation
   ships it as a zip: `<CPPTEST_HOME>/integration/eclipse/cpptest_plugin_<version>_eclipse.zip`.
   Unzip it (its `features/` and `plugins/` folders) into your Eclipse
   installation's `dropins/` folder and restart Eclipse.
3. **Point the plugin at the engine.** `Window > Preferences > Parasoft >
   Engines`: set the path to your C/C++test installation (the directory
   that contains `cpptestcli`).
4. **Configure the license.** `Window > Preferences > Parasoft > License`:
   select Network, click `Configure...` and enter your DTP URL, user and
   password, then pick the Edition that matches your license pool (for a
   DTP server compliance license: `Server Compliance Edition`). Apply.
5. **Import the project.** `File > Import > C/C++ > Existing Code as
   Makefile Project`, point it at the demo root (`cpptest-coverage-demo`)
   so the sources live at the same absolute paths recorded in
   `coverage.xml`.
6. **Open the Coverage view and import the results.** `Window > Show View
   > Other > Parasoft > Coverage`. In the view, import from file and pick
   `reports/coverage/coverage.xml` from the demo root.

You should see:

- the header `Line Coverage: 96% [310/322 executable lines]`;
- the same per-file and per-function numbers as the HTML report
  (main.c 100%, batch.c 100%, pricing.c 98% [97/99], parser.c 92% [114/124]);
- green markers in the editor margin on lines that executed, red markers
  on lines that did not (for example the two uncovered lines of
  `quote_status_text` in `pricing.c`, 17 and 22).

Tip: if the Coverage view shows "License is not active", click the
"Click here to activate license" link in the view itself; with a valid
DTP license configured it activates and the view fills in.

![Eclipse: parser.c coverage markers with the Coverage view tree](docs/images/eclipse-coverage-parser.png)

## Other coverage metrics

The default instruments **line coverage**. To add more metrics, reconfigure
CMake with extra flags, for example:

```bash
cmake -S . -B build -DCPPTEST_COVERAGE=ON -DCPPTEST_HOME="$CPPTEST_HOME" \
      -DCPPTEST_COVERAGE_TYPE_FLAGS="-line-coverage;-function-coverage"
```

See `cpptestcc -help` for all supported metrics (statement, block,
decision, simple condition, MC/DC, path, call).

## Building without coverage

The plain project builds with no Parasoft involvement:

```bash
cmake -S . -B build && cmake --build build
```

## Troubleshooting

| symptom | cause and fix |
|---|---|
| `CPPTEST_HOME not set` / installation not found | set `CPPTEST_HOME` to the directory that contains `cpptestcli` and `bin/cpptestcc` |
| `License not set - aborting` at report generation | create `license.properties` from `license.properties.example` and fill it in; check DTP reachability (`curl -k https://your-dtp:8443/`) |
| `Activation failed: There is no license for this product` | the license server has no seat for this machine/edition; check your DTP license pool covers the machine id printed by `cpptestcli -machineId` |
| `no instrumented sources found` | the build ran without `-DCPPTEST_COVERAGE=ON`; reconfigure from a clean build dir |
| `undefined reference to cpptestCoverageStmt` | you built only part of the project, or linked without the coverage runtime; use the scripts (the extension adds the runtime automatically) |
| incremental builds | not supported for coverage: script 1 always configures a fresh `build/` directory |
| weird paths in report | run the scripts from the project root (they `cd` themselves into the project root) |

## Layout

```
cpptest-coverage-demo/
├── CMakeLists.txt                 # includes the coverage extension before targets
├── cmake/cpptest-coverage.cmake   # Parasoft CMake coverage extension (copied + parameterized)
├── include/shipcalc/              # pricing.h, parser.h, batch.h
├── src/                           # main.c, pricing.c, parser.c, batch.c
├── data/shipments.csv             # batch input: valid, boundary, malformed rows
├── scripts/                       # 01/02/03 + run_all + clean + common.sh
├── license.properties.example     # license template (copy to license.properties)
├── external reviews/              # reviewer feedback trail
└── docs/                          # PDF guide + video transcript
```

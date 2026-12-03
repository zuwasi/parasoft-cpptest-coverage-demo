# Demo transcript

## Scene 1

Parasoft application coverage. In about two minutes, we take a small C project from a plain CMake build to a full line coverage report, entirely from the Linux command line.

## Scene 2

You need three things. A Linux PC with Parasoft C/C++test Professional, CMake with GCC, and a Parasoft license for the report step. The package ships three scripts that do the whole job.

## Scene 3

Here is the demo project: shipcalc, a small shipping cost calculator with deliberately branchy pricing rules. One environment variable points the scripts at the C/C++test installation.

## Scene 4

Script one instruments the build. Every compiler call is wrapped by C++test's coverage tool, the coverage runtime is linked in, and four source files are instrumented. No source code is modified.

## Scene 5

First, two quick runs by hand. Then script two runs the instrumented app with thirty three scenarios: happy paths, boundary values, input errors, and a batch file with malformed rows. Every run adds to the same coverage session.

## Scene 6

Script three sends the coverage log to C/C++test, which generates the HTML report: 96% line coverage, three hundred ten of three hundred twenty two lines.

## Scene 7

The report opens in any browser. The summary shows overall line coverage with a chart.

## Scene 8

The coverage tree breaks coverage down per file and per function. The uncovered lines are defensive paths that no input in the set reaches. A good exercise for your own scenarios.

## Scene 9

To run it on your machine, copy the package. Set CPPTEST_HOME. Fill in license.properties. Then run scripts/run_all.sh. The README and the PDF guide cover every step.

## Scene 10

And you do not have to stop at percentages. Import the same coverage file into the C++test Eclipse plugin, and the editor marks every line: green where your inputs ran, red where they did not.

## Scene 11

Parasoft application coverage on Linux, by Engineering Software Lab. Thank you for watching.

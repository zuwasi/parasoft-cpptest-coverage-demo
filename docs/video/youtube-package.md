# YouTube upload package

Everything below is ready to paste into YouTube Studio at https://www.youtube.com/upload.
Upload `parasoft-coverage-linux-demo.mp4` (2:15, 1920x1080) and set the thumbnail to
`youtube-thumbnail.jpg` (same folder). Nothing here is auto-posted; you upload and publish.

## Title (pick one)

1. Parasoft C/C++test on Linux: CMake build to line coverage report in 3 commands
2. C/C++test application coverage on Linux: instrument, run, report, and see it line by line
3. Parasoft line coverage on a plain C CMake project (CLI + Eclipse highlighting)

## Description

Parasoft C/C++test Professional application coverage, entirely from the Linux command line.
In this 2-minute demo we take a small C CMake project (shipcalc, a shipping cost calculator
with branch-rich pricing rules), instrument it for line coverage with cpptestcc during the
CMake build, run it with 33 different input scenarios (happy paths, boundary values, input
errors, and a batch file with malformed rows), and generate the Parasoft HTML coverage
report with cpptestcli. Result of the recorded run: 96% line coverage, 310 of 322
executable lines.

Then we go one step further: the same coverage file is imported into the C/C++test Eclipse
plugin's Coverage view, where the editor marks every line green (executed) or red (not
executed), with per-file and per-function numbers matching the report.

Everything is reproducible on your own Linux PC with Parasoft C/C++test Professional:
the GitHub repository below contains the sample project, the CMake coverage integration,
the three scripts, a ready-made reference report, an 11-page PDF guide, and the demo video.

Chapters:
0:00 Parasoft application coverage on Linux
0:12 What you need
0:26 The demo project: shipcalc
0:40 Instrumented build (cpptestcc wraps every compile)
0:54 Exercising the paths: 33 scenarios
1:10 Generating the coverage report
1:22 The HTML report
1:29 Per-file and per-function drilldown
1:41 Run it on your machine
1:55 See it in the IDE: green/red lines in Eclipse
2:07 Closing

Repository (MIT license): https://github.com/zuwasi/parasoft-cpptest-coverage-demo
PDF guide: https://github.com/zuwasi/parasoft-cpptest-coverage-demo/blob/main/docs/Parasoft-CCtest-Application-Coverage-Guide.pdf
Slide deck: https://zuwasi.github.io/Public-html-pages/parasoft-coverage-demo/
Learn more: https://www.eswlab.com
Contact: sales@eswlab.com

## Tags

parasoft, c++test, cpptest, code coverage, line coverage, application coverage, cmake,
c programming, linux, wsl, unit testing tools, static analysis, test coverage, cpptestcc,
cpptestcli, eclipse, embedded software, software testing, devtools, ESL

## Thumbnail

`youtube-thumbnail.jpg` (1280x720): ESL-branded card, headline "Line coverage from the
CLI", with the coverage donut and the green/red editor margin as visual anchors.

## Category

Science and Technology.

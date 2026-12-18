CIS 277 Assignment 6 - public checks
Extract into the repository root, preserving tests/ and .github/.
The ZIP contains a declaration-only RoomDictionary.h and public tests.
Implement RoomDictionary.cpp and your own main.cpp and tests/student_tests.cpp.
If you have edited your header, compare declarations before replacing it.
No completed implementation or written-analysis solution is included.

Run python validate.py with Python 3 and a C++23-capable g++ on PATH.
For Visual Studio, use a Developer PowerShell and set $env:CXX = 'cl'.
Then run python validate.py. The compiler must support std::optional and C++23 mode.
The GitHub Actions workflow runs the same checks on pushes.
Do not modify the supplied checks. Add your own executable tests separately.
Record expected/actual results and the validator result in README.md.
The public checks cover selected behavior and do not replace the assignment rubric.

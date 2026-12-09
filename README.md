# Workshop Scheduling & Forecasting System
CS 360 individual project. Local C++17 console application with SQLite. No accounts, server or hosting.

## Windows setup (Visual Studio 2022)
Install Desktop development with C++, CMake and vcpkg. In a Developer PowerShell, install SQLite with `vcpkg install sqlite3:x64-windows` (vcpkg must be on PATH). From this folder run:

```powershell
cmake -S . -B build -A x64 -DCMAKE_TOOLCHAIN_FILE=C:/vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
.\build\Debug\workshop.exe
```
Replace C:/vcpkg with your actual vcpkg installation path. Run from the project folder so the database and CSV appear there.

Linux: install g++, CMake and libsqlite3-dev; run `cmake -S . -B build && cmake --build build && ctest --test-dir build && ./build/workshop`.

## Demo
Choose 11 to load 10 fictional employees and 20 jobs. Choose 5 and assign employee 1 to job 1 on 2026-12-01 from 8 to 10. Try employee 1, job 3, same day from 9 to 11: it should be rejected. Choose 6 for a date range, 7 for daily workload, 8 for forecast, 10 for CSV. Restart to see saved records. Priority 1 is highest. Hours use whole-hour 24-hour clock. Forecast columns: job ID, title, unassigned hours, total matching daily capacity, idealized days. This is not a calendar-aware completion prediction and ignores competing jobs. Workload columns: employee ID, name, capacity, assigned hours, remaining hours, status.

## Architecture
Console menu -> validation/scheduling functions -> SQLite prepared statements -> local workshop.db. CSV is written locally. The source is split into main, Database, Scheduler, Menu, Reports and Tests modules. Employee updates currently cover name only; job updates cover status only. No authentication or multi-user access. Tests cover dates, overlap, conflict rejection and workload; persistence and other cases still need additional testing. Windows build has not been verified here.


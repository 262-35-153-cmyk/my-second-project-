[README.md](https://github.com/user-attachments/files/35882556/README.md)
# Multi-Semester GPA & CGPA Calculator (C)

A structured C command-line utility that converts standard letter grades (`A+` through `F`) into grade points, computes per-semester SGPA and cumulative CGPA, and exports a formatted transcript summary.

## Features
- Automatic letter-grade to 4.00-scale point conversion
- Multi-semester SGPA and cumulative CGPA calculation
- Input validation and buffer handling
- Automatic report export to `transcript_report.txt`

## Build & Run
```bash
gcc -Wall -Wextra -std=c11 main.c -o cgpa
./cgpa
```

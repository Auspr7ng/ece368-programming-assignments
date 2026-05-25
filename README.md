# ECE 36800 Programming Assignments

This repository contains my programming assignments for Purdue ECE 36800: Data Structures.  The work is organized by assignment, with the original assignment PDFs kept in each folder for context.

## Repository Structure

| Folder | Topic | Main Files |
| --- | --- | --- |
| `PA1/` | Shell sort with array-based and linked-list implementations | `pa1.c`, `shell_array.c`, `shell_list.c`, `sequence.c` |
| `PA2/` | Binary tree construction and output generation from preorder input | `pa2.c`, `tree.c`, `output1.c`, `output2.c`, `output3.c` |
| `PA3/` | Binary tree reconstruction and layout optimization from postorder input | `pa3.c`, `tree.c`, `output1.c`, `output2.c`, `output3.c`, `output4.c` |
| `PA4/` | Height-balanced tree checking and construction modes | `main.c`, `task1.c`, `task2.c`, `hbt.h` |
| `PA5/` | River path planning with shortest-path computation | `pa5.c`, `river.c`, `dijkstra.c`, `output.c`, `validate_path.py` |

Each assignment directory includes:

- `Makefile` for building and testing the assignment.
- `PA*.pdf` containing the original assignment specification.
- `examples/` with sample inputs and expected outputs where provided.
- C source and header files for the implementation.

## Build and Test

Each assignment can be built independently:

```sh
cd PA1
make
make test
make clean
```

The available test target differs slightly by assignment:

- `PA1`: `make test`
- `PA2`: `make test`
- `PA3`: `make check`
- `PA4`: `make test`
- `PA5`: `make test`

## Notes

Generated binaries, object files, temporary test output, grading logs, macOS metadata files, and duplicate zip archives are intentionally excluded from the repository.  The checked-in files are the source code, assignment specifications, Makefiles, validation scripts, and examples needed to understand or rebuild each assignment.

This repository is for portfolio and archival purposes.  Please follow your course's academic integrity policy if you are currently taking ECE 36800 or a similar course.

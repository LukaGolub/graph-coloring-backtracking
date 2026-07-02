# Graph Coloring (m-Coloring Problem)

A C++ program that determines whether a graph (given as an adjacency matrix) can be properly colored using at most `m` colors, using backtracking — a classic solution to the **m-coloring decision problem**.

## Description

This program reads a graph's adjacency matrix from a file along with a number of available colors `m`, then uses backtracking to try to assign each vertex a color from `1` to `m` such that no two adjacent vertices share the same color. It processes vertices one at a time, trying each available color, checking it against all already-colored neighbors, and backtracking (trying the next color, or undoing the assignment) whenever a color choice leads to a dead end. It reports whether a valid `m`-coloring exists.

## How It Works

- The graph is stored as an `n x n` adjacency matrix (`graf[i][j] == 1` means vertices `i` and `j` are connected).
- `provjera` (the safety check) tests whether a candidate color `c` can be assigned to vertex `v` — it fails if any neighbor of `v` already has color `c`.
- `bojanje` (the coloring routine) recursively colors vertices in order `0, 1, 2, ...`:
  - **Base case**: once every vertex (`v == graf.size()`) has been reached, all vertices are successfully colored — success.
  - **Recursive case**: for the current vertex, try each color `1..m`; if it's safe, assign it and recurse to the next vertex; if that recursive call fails, undo the assignment (backtrack) and try the next color.
  - If no color works for a vertex, backtrack to the previous vertex.
- `bojanjeGrafa` is the entry point that initializes all vertices as uncolored (`0`) and kicks off the recursive search from vertex `0`.

## Requirements

- A C++ compiler (e.g. `g++`) supporting C++11 or later

## Build

```bash
g++ -O2 -o graph_coloring graph_coloring.cpp
```

## Usage

```bash
./graph_coloring
```

The program prompts for a filename:

```
Unesite ime datoteke:   # Enter the file name:
```

If the file can't be opened, it prints an error and exits:

```
Neispravna datoteka   # Invalid file
```

Otherwise, it prints whether a valid coloring was found:

```
Rjesenje: 1   # The graph can be colored with m colors
Rjesenje: 0   # The graph cannot be colored with m colors
```

## Input File Format

```
n k
<n x n adjacency matrix, one row per line, digits with no separators>
```

- **First line**: `n` (number of vertices) and `k` (the number of available colors, `m`), separated by whitespace
- **Following `n` lines**: the adjacency matrix, one row per line, as a string of `n` digits (`0` or `1`) — no spaces required between digits, since each row is read as a whole string and indexed character by character

### Example

For a 4-vertex graph, checking whether it can be colored with 3 colors:

```
4 3
0110
1010
1101
0010
```

This describes an undirected-style adjacency matrix on vertices `0..3` and asks whether a proper 3-coloring exists.

## Notes

- This is a classic backtracking (constraint satisfaction) solution — vertices are colored greedily in index order, with backtracking on failure; it doesn't use more advanced heuristics like degree-based vertex ordering or forward checking, so runtime can grow quickly on graphs that are hard to color or close to the chromatic threshold.
- The adjacency matrix is read assuming an undirected or at least symmetric relationship isn't strictly required by the code — `provjera` only checks outgoing entries `graf[v][i]`, so if your input matrix is asymmetric, only that direction will be enforced.
- The program only answers the yes/no decision question (does a valid coloring exist) — it doesn't print out the actual color assignment found.

## License

Feel free to use, modify, and distribute this project. Consider adding an explicit license file (e.g. MIT) if you plan to share it publicly.

# Graph ADT using Adjacency Matrix (C)

A complete **Graph Abstract Data Type** implemented in C using an **adjacency matrix**.
The program is menu-driven and lets the user choose the type of graph at the start.

## Features

- Adjacency matrix representation
- User selects the graph type:
  - **Directed** or **Undirected**
  - **Weighted** or **Unweighted**
- Interactive menu:
  1. Insert vertex
  2. Insert edge
  3. Remove edge
  4. Print adjacency matrix
  5. Print adjacency list
  6. Compute the degree of each vertex
     - **In-degree and Out-degree** for directed graphs
     - **Degree** for undirected graphs
- Clean, table-style output for every representation

## How It Works

The graph is stored in a 2D array `matrix[MAX][MAX]`:

| Graph type | Meaning of `matrix[i][j]` |
|------------|---------------------------|
| Unweighted | `1` if an edge exists from `i` to `j`, otherwise `0` |
| Weighted   | the weight of the edge from `i` to `j`, or `0` if there is no edge |

- In an **undirected** graph, inserting or removing an edge updates both `matrix[i][j]` and `matrix[j][i]`.
- In a **directed** graph, only `matrix[i][j]` is updated.

## Degree Computation

| Graph type | Output |
|------------|--------|
| Undirected | Degree = number of edges connected to the vertex |
| Directed   | Out-degree = edges leaving the vertex (row sum of edges), In-degree = edges entering the vertex (column sum of edges) |

## Sample Output

### Adjacency Matrix

```
Adjacency Matrix:
     0  1  2  3
   ---------------
 0 | 0  1  1  0
 1 | 1  0  0  1
 2 | 1  0  0  1
 3 | 0  1  1  0
```

### Adjacency List

```
Adjacency List:
  0 -> 1 -> 2
  1 -> 0 -> 3
  2 -> 0 -> 3
  3 -> 1 -> 2
```

### Degrees (Directed Graph)

```
Vertex | In-Degree | Out-Degree
-------+-----------+-----------
   0   |     1     |     2
   1   |     1     |     1
   2   |     2     |     1
   3   |     2     |     2
```

### Degrees (Undirected Graph)

```
Vertex | Degree
-------+-------
   0   |   2
   1   |   2
   2   |   2
   3   |   2
```

## Build and Run

```bash
gcc graph_matrix.c -o graph_matrix
./graph_matrix
```

On Windows (Code::Blocks or MinGW) you can build and run the project directly from the IDE.

## Usage Example

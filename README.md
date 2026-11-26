# Route Planning System

A graph-based route planning engine developed in C++20 for computing optimal single-modal and multi-modal travel routes across urban networks. The system supports shortest path calculations, alternative route discovery, dynamic topological constraints (node/segment exclusions and mandatory waypoints), and multi-modal eco-friendly routing (combining driving with pedestrian transit via parking facilities).

Developed as part of the Algorithm Design course (*Desenho de Algoritmos*) at the Faculty of Engineering of the University of Porto (FEUP).

## Features

- **Single-Mode Shortest Path**: Computes the optimal path between any two locations for driving or walking using an optimized Dijkstra's algorithm.
- **Alternative Route Finding**: Identifies the primary shortest path, penalizes its traversed edges by temporarily ignoring them, and recalculates a distinct secondary route.
- **Constrained Routing**:
  - **Avoid Nodes**: Excludes specific intersections or locations from the route.
  - **Avoid Segments**: Bypasses specific road segments (directed or undirected edges).
  - **Waypoint Inclusion**: Forces the route to visit an intermediate checkpoint, stitching together partial shortest paths.
- **Multi-Modal Eco-Friendly Routing**:
  - Plans hybrid journeys where the user drives to a designated parking facility and walks the remaining distance to the destination.
  - Enforces a configurable maximum walking time threshold.
  - Searches all available parking facilities in the network to minimize total travel time.
  - Proposes secondary multi-modal alternatives if the walking threshold cannot be strictly satisfied.
- **Dual Execution Modes**:
  - **Interactive CLI**: Command-line prompt flow for ad-hoc route queries and configuration.
  - **Batch File Mode**: Reads parameters from a structured key-value file (`docs/filesIO/input.txt`) and exports formatted results to `docs/filesIO/output.txt`.

## Technologies Used

- **C++20**: Core application language, utilizing standard templates, streams, and STL containers.
- **Graph Algorithms & Data Structures**:
  - Custom templated `Graph<T>`, `Vertex<T>`, and `Edge<T>` classes modeling bidirectional networks with dual weights (driving time and walking time in minutes).
  - Custom `MutablePriorityQueue<T>` (indexed binary min-heap) supporting `decreaseKey` in O(log V), avoiding the overhead of standard priority queue duplicate insertions.
- **CMake**: Cross-platform build automation and dependency configuration.
- **Doxygen**: Automated code documentation generation and class relationship documentation.
- **CSV Data Ingestion**: File-parsing engine that converts tabular location and distance records into graph topologies.

## Algorithmic Complexity

| Feature / Algorithm | Time Complexity | Notes |
|---|---|---|
| Dijkstra (Single-Source) | O((V + E) log V) | Min-heap with `decreaseKey` |
| Alternative Route | O((V + E) log V) | Two Dijkstra runs with edge disabling |
| Constrained Path with Waypoint | O((V + E) log V) | Two Dijkstra runs (Source -> Waypoint -> Dest) |
| Multi-Modal Eco-Friendly | O(P * (V + E) log V) | Evaluates driving and walking across P parking nodes |
| Path Reconstruction | O(V) | Predecessor pointer backtracking |

Where `V` is the number of vertices, `E` is the number of edges, and `P` is the total number of parking nodes in the network.

## Project Structure

```text
.
├── CMakeLists.txt           # Build configuration
├── README.md                # Project documentation
├── functions.h              # Routing algorithms and solver implementation
├── main.cpp                 # Main program entry point and execution loop
├── startup.h                # CSV loading logic (Locations.csv and Distances.csv)
├── Model/
│   ├── MutablePriorityQueue.h # Binary min-heap with decreaseKey support
│   ├── edge.h               # Edge representation with driving/walking weights
│   ├── graph.h / graph.cpp  # Graph data structure implementation
│   ├── structs.h            # Data transfer structs (gpsInfo, routeInfo, finaldata)
│   └── vertex.h             # Vertex representation with parking flags and paths
├── View/
│   ├── filesIO.h            # Batch file parser and output writer
│   └── interface.h          # Interactive terminal UI
└── docs/
    ├── Doxyfile             # Doxygen configuration
    ├── doxy/                # Generated HTML and LaTeX documentation
    ├── ex1/                 # Large-scale Porto network dataset (~1,200 nodes)
    ├── ex2/                 # Small urban network dataset (for testing)
    └── filesIO/             # Default input.txt and output.txt files
```

## Getting Started

### Prerequisites

- A C++ compiler supporting C++20 (GCC 10+, Clang 11+, or MSVC 2019+)
- CMake 3.20 or newer

### Building

Using CMake from the command line:

```bash
# Generate build files in a separate directory
cmake -B build -S .

# Compile the target executable
cmake --build build
```

Alternatively, open the project root in an IDE such as CLion or Visual Studio and build the `da_proj1` target directly.

### Running

The application uses relative paths (`../docs/...`) to locate datasets and I/O files. The executable must be executed from within the build directory:

```bash
# From the project root:
cd build
./da_proj1          # Linux / macOS
da_proj1.exe        # Windows
```

Upon launch, the program prompts for the desired input mode:
- Enter `m` for interactive console mode.
- Enter `f` to process batch settings via `docs/filesIO/input.txt`.

### Batch Mode Configuration

When using file mode (`f`), configure `docs/filesIO/input.txt` using key-value pairs:

```text
Mode:driving-walking
Source:8
Destination:5
MaxWalkTime:18
AvoidNodes:
AvoidSegments:
IncludeNode:
```

Supported keys:
- `Mode`: `driving` or `driving-walking`
- `Source`: Starting node ID (integer)
- `Destination`: Destination node ID (integer)
- `MaxWalkTime`: Maximum allowed walking duration in minutes (used in `driving-walking` mode)
- `AvoidNodes`: Comma-separated list of node IDs to avoid (e.g., `2,4`)
- `AvoidSegments`: Parenthesized node pairs to avoid (e.g., `(1,2),(3,4)`)
- `IncludeNode`: Mandatory intermediate waypoint node ID

Execution results are written to `docs/filesIO/output.txt`.

## Documentation

Source code documentation is generated using Doxygen. To view the HTML documentation:

Open `docs/doxy/html/index.html` in any web browser.

To regenerate documentation:

```bash
cd docs/doxy
doxygen Doxyfile
```

## Contributors

Developed by:
- Catarina Loureiro de Bastos (up202307631)
- Nuno Filipe Nunes Costa (up202305503)
- Vasco Miguel Fidalgo Martins Gonçalves (up202305513)

Faculty of Engineering of the University of Porto (FEUP)

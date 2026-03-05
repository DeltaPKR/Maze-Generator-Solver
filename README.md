\# Maze Project (Creator : Hayk Khachatryan)

- Maze Generation: DFS (iterative), Prim (randomized).

\- Solvers: A\* (BinaryHeap), Left-hand rule, Dead-end filling.

\- Self Implemented Data Structures: LinkedList, Stack, Queue, BinaryHeap.

## Manual

Launching examples:
./maze.exe dfs 40 20

./maze.exe prim 50 25 astar

./maze.exe dfs 40 20 deadend

### Data Structures

\- LinkedList<T> — (used in Prim, Dead-end filling).

\- Stack<T> — (used in DFS).

\- Queue<T> — (used in Dead-end filling).

\- BinaryHeap<T> —(min-heap, used in A\*).

#### Complexity 

\- DFS generation: Time O(N), Memory O(N), N = width \* height.

\- Prim: Worst Time O(N^2), Base Time O(N), Optimal Time O(N log N).

\- A\* solver: Time O(E log V) ~ O(N log N), Memory O(N).

\- Dead-end filling: O(N) Traversal + BFS O(N) → O(N) Combined, Memory O(N).


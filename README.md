cppbounded: buffer overflow analysis of CPP with LLVM
---

Method (high level)
===

### High level idea

For each function, we build a (precondition, postcondition) pair. Then, each tme a caller
calls that function, we can know, at that point, what must be true for the program to be
safe, and after that function, what also happens.

### How to iterate

Consider a graph `G = (V, E)` of function calls in program `P`, where 
- `V := {f | f is a function in program P}`, and
- `E := {(v1, v2) | v1 in V, v2 in V, v1 calls v2}`

Each recursion gives us a SCC, and thus we define a `G' = (V', E')` as
- `V' := {s | s is a maximal scc}`, and
- `E' := {(s1, s2) | s1 and s2 in V, there exists f1 in s1 and f2 in s2 s.t. (f1, f2) in E}`

Thus, the `G'` graph must be acyclic, and thus we can order it topologically and run
precondition and postcondition analysis on the scc's in such order.

As for the scc, we run a worklist algorithm until no pre/postcondition changes anymore.

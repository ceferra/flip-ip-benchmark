# FLIP v0.7 — IP Community Benchmark

Evaluation of the **FLIP** (Functional Logic Inductive Programming) system v0.7 against the standard benchmark problems from the [Inductive Programming Community Repository](https://inductive-programming.org).

**Main author:** [Cèsar Ferri](https://www.upv.es/ficha-personal/cferri) — Universitat Politècnica de València (UPV), DSIC

This repository includes:
- The original FLIP v0.7.1 source code with a **stack-overflow bug fix**
- A complete set of benchmark examples (`.pex`, `.nex`, `.ple`) encoding the IP repository problems in FLIP's format
- Benchmark results

---

## The FLIP System

FLIP is an inductive functional logic programming system that synthesizes functional logic programs from positive and negative examples using *inverse narrowing*. It was developed at the Universidad de Castilla-La Mancha (UCLM) by Ginés Moreno Valverde and Pascual Julian Iranzo.

- **Home page:** https://dmip.webs.upv.es/flip/index.html  
- **Paradigm:** Inductive Functional Logic Programming (IFLP)  
- **Core mechanism:** Candidate Rule Generation (CRG) + Inverse Narrowing  
- **Language:** C (ANSI)

### Running FLIP

```bash
# Compile
cd source && make

# Basic usage
./flip [options] <positives.pex> [negatives.nex]

# With background knowledge
./flip -f -b background.ple positives.pex negatives.nex
```

**Key options:**

| Flag | Description |
|------|-------------|
| `-f` | Stop at first complete solution |
| `-s N` | Maximum induction steps (default: 10) |
| `-p N` | Narrowing depth (default: 19) |
| `-b file` | Background knowledge file |
| `-e` | Introduce BK equations in example expansion |
| `-u` | Union operator in first induction step |
| `-n` | Multiple inverse narrowing between rules |

---

## Encoding

FLIP uses a term-based encoding. Lists and numbers are represented as constructor terms:

| Concept | FLIP encoding | Example |
|---------|---------------|---------|
| Empty list | `v` | `[]` |
| Non-empty list | `p(Tail, Head)` | `p(p(v,b),a)` = `[a,b]` |
| Zero | `0` | |
| Successor | `s(T)` | `s(s(0))` = 2 |

Note that `p(T, H)` stores the **head as the second argument** and the tail as the first, reflecting FLIP's internal term structure.

---

## Bug Fix: Stack Overflow in `borrastat` / `borrasub`

The original FLIP v0.7 source contains several recursive functions in `source/proaux.c` that traverse linked lists using C stack recursion:

```c
/* ORIGINAL — crashes on large search spaces */
PUBLIC void borrastat(struct stat *est) {
    if (est) {
        borrastat(est->sig);   // recursive on potentially thousands of elements
        ...
    }
}
```

When FLIP explores complex problems (e.g., `hanoi`, `fib`, `shiftr`) it accumulates thousands of narrowing states in a linked list. Freeing this list causes a **C stack overflow** (signal SIGSTKFLT, exit code 144).

**Fix:** All six affected functions were converted to iterative loops:

```c
/* FIXED — iterative, no stack overflow */
PUBLIC void borrastat(struct stat *est) {
    struct stat *sig;
    while (est) {
        sig = est->sig; est->sig = NULL;
        if (est->ecus != est->raiz) { borralis(est->raiz); est->raiz = NULL; }
        borralis(est->ecus); est->ecus = NULL;
        borrasub(est->alfa);  est->alfa = NULL;
        free(est); est = sig;
    }
}
```

Functions fixed: `borrastat`, `borraTinter`, `borrasub`, `borrafun`, `borraocu`, `borraocus`, `borraocus_rep`.

---

## Benchmark Problems

Problems taken from the [IP Community Repository](https://inductive-programming.org/repository.html):

### Simple (no background knowledge)

| Problem | Description | Examples (.pex) |
|---------|-------------|-----------------|
| `car` | Head of a list | 8 |
| `cdr` | Tail of a list | 6 |
| `eq` | Peano equality | 6 |
| `taken` | Take first N elements | 7 |
| `switch` | Swap adjacent pairs | 7 |
| `oddpos` | Filter elements at odd positions | 6 |
| `evenpos` | Filter elements at even positions | 6 |
| `weave` | Interleave two lists | 5 |

### With Background Knowledge

| Problem | Description | BK functions |
|---------|-------------|--------------|
| `shiftl` | Shift list left (first → last) | `app` |
| `shiftr` | Shift list right (last → first) | `app`, `last`, `init` |
| `swap` | Swap first and last elements | `app`, `last`, `init` |
| `lasts` | Last element of each sublist | `last` |
| `insert` | Insert into sorted list | `leq`, `if` |
| `hanoi` | Towers of Hanoi move sequence | `app` |
| `fib` | Fibonacci numbers | `sum` |

---

## Results

Tested on **falco.dsic.upv.es** (Intel Xeon, 125 GB RAM) with FLIP compiled from patched source. Timeout: 300 seconds per problem.

| Problem | Status | Time | Solution found |
|---------|--------|------|----------------|
| `car` | ✅ Solved | 0.02s | `car(p(X0,X1)) = X1` |
| `cdr` | ✅ Solved | 0.05s | `cdr(p(X0,X1)) = X0` |
| `eq` | ✅ Solved | 0.01s | `eq(X0,X0) = true` |
| `taken` | ✅ Solved | 0.10s | `taken(0,X0)=v` · `taken(s(X0),p(X1,X2))=p(taken(X0,X1),X2)` |
| `switch` | ✅ Solved | 0.22s | swap adjacent pairs |
| `oddpos` | ✅ Solved | 0.07s | filter odd-indexed elements |
| `evenpos` | ✅ Solved | 7.15s | filter even-indexed elements |
| `shiftl` | ✅ Solved | 0.54s | `shiftl(p(X0,X1)) = app(X0,p(v,X1))` |
| `weave` | ⚠️ Partial | 0.28s | Passes examples, one rule overfits |
| `shiftr` | ❌ Timeout | >300s | Expected: `shiftr(p(X0,X1))=p(p(init(X0),X1),last(X0))` |
| `swap` | ❌ Timeout | >300s | Expected: `swap(p(T,H))=p(app(init(T),p(v,H)),last(p(T,H)))` |
| `lasts` | ❌ Timeout | >300s | Expected: `lasts(p(T,X))=p(lasts(T),last(X))` |
| `insert` | ❌ Timeout | >300s | Requires `if(leq(...),...)` in RHS |
| `hanoi` | ❌ Timeout | >300s | Double recursion with 4-argument function |
| `fib` | ❌ Timeout | >300s | Double recursion over Peano numbers |

**Summary: 8 solved cleanly, 1 partial, 6 timeout.**

---

## Repository Structure

```
flip-0.7/
├── flip                    # compiled binary (Linux x86-64)
├── source/
│   ├── proaux.c            # ← patched (stack overflow fix)
│   ├── main.c
│   ├── narrow.c / narrinv.c
│   ├── crg.c / unific.c
│   └── makefile
└── examples/
    ├── simple/             # original FLIP examples
    ├── with_bkg/           # original FLIP examples with BK
    └── ip_repository/
        ├── simple/         # IP benchmark — no BK
        │   ├── car.pex / car.nex
        │   ├── cdr.pex / cdr.nex
        │   ├── eq.pex / eq.nex
        │   ├── taken.pex / taken.nex
        │   ├── switch.pex / switch.nex
        │   ├── oddpos.pex / oddpos.nex
        │   ├── evenpos.pex / evenpos.nex
        │   └── weave.pex / weave.nex
        └── with_bkg/       # IP benchmark — with background knowledge
            ├── shiftl.{pex,nex,ple}
            ├── shiftr.{pex,nex,ple}
            ├── swap.{pex,nex,ple}
            ├── lasts.{pex,nex,ple}
            ├── insert.{pex,nex,ple}
            ├── hanoi.{pex,nex,ple}
            └── fib.{pex,nex,ple}
```

## Reproducing the Benchmark

```bash
git clone <this-repo>
cd flip-0.7/source && make && cp flip ../ && cd ..

FLIP=./flip
S=examples/ip_repository/simple
B=examples/ip_repository/with_bkg

# Simple problems
timeout 300 $FLIP -f $S/car.pex $S/car.nex
timeout 300 $FLIP -f $S/weave.pex $S/weave.nex -u

# With background knowledge
timeout 300 $FLIP -f -b $B/shiftl.ple $B/shiftl.pex $B/shiftl.nex
timeout 300 $FLIP -f -b $B/hanoi.ple  $B/hanoi.pex  $B/hanoi.nex
```

## Notes on FLIP Encodings

Several design decisions were necessary to encode IP benchmark problems for FLIP:

1. **v-coincidence:** When `v` (nil) appears in multiple argument positions of the same example, FLIP's CRG generates spurious patterns with shared variables. This was avoided by using lists of length ≥ 2 for inner sublists wherever possible.

2. **Example count:** FLIP works best with 5–8 targeted examples. More examples cause exponential growth in CRG candidates.

3. **Background knowledge scope:** FLIP can use BK functions in synthesized rule RHS but requires BK to be non-recursive or to use `-e` flag for BK expansion within examples.

## Citation

If you use this benchmark or the patched FLIP system, please cite the original FLIP paper:

```bibtex
@inproceedings{ferri2001incremental,
  author    = {Ferri-Ram{\'i}rez, C. and Hern{\'a}ndez-Orallo, J. and Ram{\'i}rez-Quintana, M.J.},
  title     = {Incremental Learning of Functional Logic Programs},
  booktitle = {Functional and Logic Programming (FLOPS 2001)},
  series    = {Lecture Notes in Computer Science},
  publisher = {Springer Berlin Heidelberg},
  year      = {2001},
  pages     = {233--247},
  doi       = {10.1007/3-540-44716-4_15},
  url       = {https://link.springer.com/chapter/10.1007/3-540-44716-4_15}
}
```

## References

- Ferri-Ramírez, C., Hernández-Orallo, J., Ramírez-Quintana, M.J. (2001). *Incremental Learning of Functional Logic Programs*. FLOPS 2001, LNCS, pp. 233–247. Springer. DOI: [10.1007/3-540-44716-4_15](https://link.springer.com/chapter/10.1007/3-540-44716-4_15)
- Moreno, G., Julian, P. (2004). *FLIP: A Functional Logic Inductive Programming system*. Technical Report, UCLM.
- Kitzelmann, E. (2010). *Inductive Programming: A Survey of Program Synthesis Techniques*. AAIP 2009, LNAI 5765.
- [Inductive Programming Community Repository](https://inductive-programming.org/repository.html)

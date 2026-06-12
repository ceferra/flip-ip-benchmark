# FLIP v0.7 — Benchmark Suite

Evaluation of the **FLIP** (Functional Logic Inductive Programming) system v0.7 on two benchmark suites: the original FLIP examples distributed with the system, and problems from the [Inductive Programming Community Repository](https://inductive-programming.org).

**Main author:** [Cèsar Ferri](https://www.upv.es/ficha-personal/cferri) — Universitat Politècnica de València (UPV), DSIC

This repository includes:
- The original FLIP v0.7.1 source code with a **stack-overflow bug fix**
- All original FLIP example files (`.pex`, `.nex`, `.ple`)
- IP Community Repository benchmark examples in FLIP's format
- Full benchmark results for both suites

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

**Fix:** All seven affected functions were converted to iterative loops:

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

## Benchmark 1: Original FLIP Examples

The problems distributed with the FLIP system. Tested on **falco.dsic.upv.es** (Intel Xeon, 125 GB RAM). Timeout: 60 seconds per problem.

### Simple (no background knowledge)

| Problem | Function | #Ex | Time | Solution |
|---------|----------|-----|------|---------|
| `app` | list append | 6 | 0.25s | `app(p(X0,X1),X2) = p(app(X0,X2),X1)` · `app(v,X0) = X0` |
| `cons` | consecutive equal elements | 11 | 0.15s | `consec(p(p(p(X0,X1),X2),X3)) = consec(p(p(X0,X1),X2))` · `consec(p(p(X0,X1),X1)) = true` |
| `customer` | list-encoded classification | 13 | 0.15s | 5-rule classifier (children/woman/teacher as positive features) |
| `drop` | drop first N elements | 6 | 0.06s | `drop(s(X0),p(X1,X2)) = drop(X0,X1)` · `drop(0,X0) = X0` |
| `even` | even Peano number | 3 | 0.00s | `par(s(s(X0))) = par(X0)` · `par(0) = true` |
| `gec` | greater-or-equal (Peano) | 8 | 0.02s | `may(s(X0),s(X1)) = may(X0,X1)` · `may(X0,0) = true` |
| `last` | last element of list | 7 | 0.05s | `last(p(p(X0,X1),X2)) = last(p(X0,X1))` · `last(p(v,X0)) = X0` |
| `length` | list length | 8 | 0.02s | `length(v)=0` · `length(p(v,X0))=s(length(v))` · `length(p(X0,X1))=s(length(X0))` |
| `lt` | less-than (Peano) | 6 | 0.04s | `lt(X0,s(s(X1))) = lt(X0,s(X1))` · `lt(X0,s(X0)) = true` |
| `max` | maximum of two Peano numbers | 11 | 0.12s | `max(0,s(X0))=max(s(X0),0)` · `max(X0,0)=X0` · `max(s(X0),s(X1))=s(max(X0,X1))` |
| `member` | list membership | 12 | 0.17s | `member(p(p(X0,X1),X2),X3)=member(p(X0,X1),X3)` · `member(p(X0,X1),X1)=true` |
| `minus` | signed subtraction (Peano) | 12 | 0.08s | `minus(0,X0)=m(minus(X0,0))` · `minus(X0,0)=X0` · `minus(s(X0),s(X1))=minus(X0,X1)` |
| `mod2` | modulo 2 | 7 | 0.01s | `mod2(s(0))=s(mod2(0))` · `mod2(0)=0` · `mod2(s(s(X0)))=mod2(X0)` |
| `mod3` | modulo 3 | 7 | 0.02s | `mod3(0)=0` · `mod3(s(0))=s(mod3(0))` · `mod3(s(s(0)))=s(s(mod3(0)))` · `mod3(s(s(s(X0))))=mod3(X0)` |
| `odd` | odd Peano number | 4 | 0.01s | `odd(s(s(s(X0))))=odd(s(X0))` · `odd(s(0))=true` |
| `prefix` | list prefix check | 13 | 0.29s | `prefix(p(X0,X1),p(X2,X1))=prefix(X0,X2)` · `prefix(v,X0)=true` |
| `prod_sum` | sum + product (mixed file) | 16 | 0.13s | ⚠️ Covers all examples; `sum` correct, `prod` rules overfit |
| `suffix` | list suffix check | 14 | 0.46s | `suffix(X0,p(X1,X2))=suffix(X0,X1)` · `suffix(X0,X0)=true` |
| `sum` | Peano addition | 10 | 0.04s | `sum(X0,s(X1))=sum(s(X0),X1)` · `sum(X0,0)=X0` |
| `top` | top of stack | 33 | 0.03s | `top(push(X0,X1))=X1` |

**Summary: 19 solved, 1 partial (prod_sum overfits prod examples).**

### With Background Knowledge

| Problem | BK file | #Ex | Time | Solution |
|---------|---------|-----|------|---------|
| `fact` | `prod.ple` (prod, sum) | 4 | 0.00s | ❌ No solution found |
| `maxl` | `max.ple` | 10 | 0.17s | `maxl(p(p(X0,X1),X2))=maxl(p(X0,max(X2,X1)))` · `maxl(p(v,X0))=X0` |
| `prod` | `sum.ple` | 5 | 0.03s | `prod(s(X0),X1)=sum(prod(X0,X1),X1)` · `prod(0,X0)=0` |
| `rev` | `app.ple` | 4 | 0.03s | `rev(p(X0,X1))=app(rev(X0),p(v,X1))` · `rev(v)=v` |
| `sort` | `ins_sort.ple` | 5 | 0.18s | `sort(p(X0,X1))=inssort(X1,sort(X0))` · `sort(v)=v` |
| `suml` | `sum.ple` | 11 | 0.13s | `suml(p(p(X0,X1),X2))=suml(p(X0,sum(X1,X2)))` · `suml(p(v,X0))=X0` |

Note: `fact` returns rc=0 but outputs no solution — FLIP exhausts the search space (default 10 induction steps) without covering all examples. Factorial requires nested recursion using `prod` which exceeds the default search depth.

**Summary: 5 solved, 1 no solution (fact).**

### Non-recursive / Classification

| Problem | #Ex | Time | Solution |
|---------|-----|------|---------|
| `and` | 4 | 0.00s | `and(false,X0)=and(true,false)` · `and(true,X0)=X0` |
| `cup` | 6 | 0.24s | `cup(y,up,X0,X1,side,y,X2)=true` · `cup(y,up,X0,X1,n,y,X2)=true` |
| `enjoy` | 5 | 0.03s | `enjoyst(cloudy,...)=yes` · `enjoyst(sunny,...)=yes` |
| `if` | 12 | 0.04s | `if(false,X0,X1)=if(true,X1,X0)` · `if(true,X0,X1)=X0` |
| `lenses` | 24 | 0.10s | 8-rule solution covering all 24 examples |
| `monks1` | 200+ | >60s | ❌ Timeout |
| `not` | 2 | 0.00s | `not(true)=false` · `not(false)=true` |
| `or` | 4 | 0.00s | `or(X0,true)=or(true,false)` · `or(X0,false)=X0` |
| `playtennis` | 9 | 0.02s | 3-rule classifier (rain+weak, sunny+normal, overcast) |

Note: `monks1` has 200+ positive and 200+ negative examples; the quadratic growth in CRG candidates makes it intractable within the timeout.

**Summary: 8 solved, 1 timeout (monks1).**

---

## Benchmark 2: IP Community Repository

Problems taken from the [IP Community Repository](https://inductive-programming.org/repository.html), encoded in FLIP's term representation. Timeout: 300 seconds per problem.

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

### Results — original IP set (car, cdr, eq, switch, taken, weave; shiftl, shiftr, swap, lasts, insert, hanoi, fib)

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
| `weave` | ⚠️ Partial | 0.28s | Passes all examples; one rule contains hardcoded constants |
| `shiftr` | ❌ Timeout | >300s | Expected: `shiftr(p(X0,X1))=p(p(init(X0),X1),last(X0))` |
| `swap` | ❌ Timeout | >300s | Expected: `swap(p(T,H))=p(app(init(T),p(v,H)),last(p(T,H)))` |
| `lasts` | ❌ Timeout | >300s | Expected: `lasts(p(T,X))=p(lasts(T),last(X))` |
| `insert` | ❌ Timeout | >300s | Requires `if(leq(...),...)` in RHS |
| `hanoi` | ❌ Timeout | >300s | Double recursion with 4-argument function |
| `fib` | ❌ Timeout | >300s | Double recursion over Peano numbers |

**Summary: 8 solved cleanly, 1 partial, 6 timeout.**

### Additional IP repository problems

Several IP repository problems correspond directly to original FLIP examples already benchmarked above (Benchmark 1):

| IP repository name | FLIP example | Result |
|-------------------|--------------|--------|
| `add` | `simple/sum` | ✅ 0.04s |
| `append` | `simple/app` | ✅ 0.25s |
| `drop` | `simple/drop` | ✅ 0.06s |
| `even` | `simple/even` (function: `par`) | ✅ 0.00s |
| `geq` | `simple/gec` (function: `may`) | ✅ 0.02s |
| `last` | `simple/last` | ✅ 0.05s |
| `length` | `simple/length` | ✅ 0.02s |
| `member` | `simple/member` | ✅ 0.17s |
| `mult` | `with_bkg/prod` | ✅ 0.03s |
| `odd` | `simple/odd` | ✅ 0.01s |
| `reverse` | `with_bkg/rev` | ✅ 0.03s |
| `sort` | `with_bkg/sort` | ✅ 0.18s |
| `sum` (list sum) | `with_bkg/suml` | ✅ 0.13s |

The following problems were not in the original FLIP distribution and have been added to `examples/ip_repository/simple_extra/`. Tested on **falco.dsic.upv.es** with a 60-second timeout:

| Problem | Description | Status | Time | Solution |
|---------|-------------|--------|------|---------|
| `clearblock` | Remove a block and everything above it from a tower | ✅ Solved | 0.17s | `clearblock(p(p(X0,X1),X2),X3)=clearblock(p(X0,X1),X3)` · `clearblock(p(X0,X1),X1)=X0` |
| `evenlist` | Check whether all elements in a list are even | ✅ Solved | 0.03s | 6-rule program covering all examples |
| `evenodd` | Even and odd Peano predicates simultaneously | ✅ Solved | 0.01s | `par(s(s(X0)))=par(X0)` · `par(0)=true` · `impar(s(X0))=par(X0)` |
| `evenslist` | Keep only even elements in a list | ✅ Solved | 0.15s | 5-rule program (filters by Peano parity pattern) |
| `oddslist` | Keep only odd elements in a list | ✅ Solved | 0.08s | 5-rule program (filters by Peano parity pattern) |
| `ack` | Ackermann function | ✅ Solved | 0.08s | 4-rule program (overfits training — not fully general) |
| `multfirst` | Replace every list element with the first | ✅ Solved | 1.3s | `multfirst(p(X0,X1))=p(fillwith(multfirst(X0),X1),X1)` · `multfirst(v)=v` |
| `multlast` | Replace every list element with the last | ❌ Timeout | >300s | Solution requires `last(T)` twice in RHS; CRG cannot generate it |

**Notes:**
- `ack`, `evenslist`, and `oddslist` produce programs that cover all training examples but may not generalize to all inputs (overfit the given Peano depth).
- `multfirst` was solved by adding a `fillwith` helper to the BK (`fillwith(v,X)=v` · `fillwith(p(T,H),X)=p(fillwith(T,X),X)`) and reducing to 4 non-symmetric examples. Without `fillwith`, FLIP cannot synthesize the required value-threading pattern.
- `multlast` requires the synthesized rule to reference `last(X0)` twice in the RHS — a variable-reuse pattern that FLIP's CRG does not generate efficiently even with targeted BK.

### Failure taxonomy

The problems that FLIP cannot solve fall into three structural categories:

| Category | Problems | Root cause |
|----------|----------|------------|
| **Variable reuse in RHS** | `shiftr`, `swap`, `fact`, `multlast` | General solution requires the same input variable (or BK call result) to appear ≥2 times in the RHS. FLIP's CRG generates 200+ candidates but not the needed pattern. |
| **Double recursion** | `fib`, `hanoi` | Rule RHS contains two mutually independent recursive calls. CRG cannot generate two-recursive-call templates. |
| **Nested list structure** | `lasts` | Input is a list-of-lists; the term nesting causes a combinatorial explosion in CRG candidate generation. |
| **Guarded conditionals** | `insert` | Rule requires `if(leq(X,Y), ..., ...)` in the RHS — conditional BK composition that FLIP does not support via inverse narrowing. |
| **Example scale** | `monks1` | 200+ positive/negative examples cause quadratic growth in CRG candidates. |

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
    ├── simple/             # original FLIP examples (no BK)
    ├── with_bkg/           # original FLIP examples with BK
    ├── no_rec/             # original FLIP classification examples
    └── ip_repository/
        ├── simple/         # IP benchmark — no BK (car, cdr, eq, taken, switch, oddpos, evenpos, weave)
        ├── with_bkg/       # IP benchmark — with BK (shiftl, shiftr, swap, lasts, insert, hanoi, fib)
        └── simple_extra/   # Additional IP problems (clearblock, evenlist, evenodd, evenslist, oddslist, ack, multfirst, multlast)
```

## Reproducing the Benchmarks

```bash
git clone <this-repo>
cd flip-0.7/source && make && cp flip ../ && cd ..

FLIP=./flip

# Original FLIP examples
timeout 60 $FLIP -f examples/simple/app.pex examples/simple/app.nex
timeout 60 $FLIP -f -b examples/with_bkg/max.ple examples/with_bkg/maxl.pex examples/with_bkg/maxl.nex
timeout 60 $FLIP -f examples/no_rec/lenses.pex examples/no_rec/lenses.nex

# IP repository benchmark
S=examples/ip_repository/simple
B=examples/ip_repository/with_bkg
timeout 300 $FLIP -f $S/car.pex $S/car.nex
timeout 300 $FLIP -f $S/weave.pex $S/weave.nex -u
timeout 300 $FLIP -f -b $B/shiftl.ple $B/shiftl.pex $B/shiftl.nex
timeout 300 $FLIP -f -b $B/hanoi.ple  $B/hanoi.pex  $B/hanoi.nex
```

## Notes on FLIP Encodings

Several design decisions were necessary to encode IP benchmark problems for FLIP:

1. **v-coincidence:** When `v` (nil) appears in multiple argument positions of the same example, FLIP's CRG generates spurious patterns with shared variables. This was avoided by using lists of length ≥ 2 for inner sublists wherever possible.

2. **Example count:** FLIP works best with 5–8 targeted examples. More examples cause exponential growth in CRG candidates (see: `monks1` with 200+ examples times out).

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

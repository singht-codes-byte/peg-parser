# peg-parser
The PEG parser is a classic implementation of a recursive‑descent Parsing Expression Grammars (PEG) engine, built with standard C++

# What is PEG
A Parsing Expression Grammar (PEG) is a type of formal grammar used to describe the syntax of a language.

https://en.wikipedia.org/wiki/Parsing_expression_grammar

## High‑level Architecture
The parser is built around a small hierarchy of C++ classes that model **Parsing Expression Grammars (PEG)**. The design follows the **Composite design pattern**:
- **Component** – `peg_base` (abstract) defines the common interface (`process`, `display_rule`).
- **Leaf** – `peg_terminal` implements a terminal symbol (literal, character class, any‑char, epsilon).
- **Composite** – `peg_composite_operator` (and its concrete subclasses `peg_sequence` and `peg_ordered_choice`) hold a collection of child PEGs.

Unary operators (`*`, `+`, `?`, `&`, `!`) are added without modifying the underlying component by wrapping it in a **Decorator** called `peg_unary_wrapper`. This wrapper delegates the call to the wrapped `peg_base` and then applies the appropriate repetition or predicate semantics.

The **Context** (`peg_context`) supplies the input string, tracks the current offset, and provides back‑tracking support. A small **Result‑handler** interface (`peg_res_handler`) exists for optional callbacks.

```
peg_base (Component)
├─ peg_terminal (Leaf)
└─ peg_composite_operator (Composite)
   ├─ peg_sequence          // "and" – all children must match in order
   └─ peg_ordered_choice    // "or"  – first successful child wins
```
## Build
Build using CMake
```
cmake -S . -B build ...
```

## Example Construction
```cpp
peg_context ctxt;
ctxt.set_input("bbbaaaa", strlen("bbbaaaa"));

peg_terminal t1("t1", "aa");   // matches "aa"
peg_terminal t2("t2", "b");    // matches "b"

peg_sequence seq1("seq1");
seq1.add_peg(&t2, '*');   // zero‑or‑more "b"
seq1.add_peg(&t1, '+');   // one‑or‑more "aa"

run_rule(&seq1, &ctxt);
```

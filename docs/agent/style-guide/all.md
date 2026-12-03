# Common Style Rules

This document contains coding style rules that apply to all languages in this project. Language-specific guides import this file and extend it with their own tooling and syntax conventions.

---

## Naming `[llm]`

Use `snake_case` for all identifiers: variables, functions, methods, classes, constants, and filenames. No PascalCase, no camelCase, no UPPER_CASE.
Exceptions:
- External libraries and APIs that require different conventions.
- Scenarios where the language or tooling requires a different case.

```text
#   correct
my_variable
user_manager
file_path( )

#   incorrect
myVariable
UserManager
getFilePath( )
```

- An abbreviation is improper when a reader who does not program does not know its meaning, so that a caption would be needed to understand it.

---

## Shared Prefix and Suffix `[llm]`

A term repeated as a prefix or suffix across identifiers names a concept. That concept owns the name: when the concept already has a type, the identifiers that carry the term live inside that type; when it does not, the term becomes the type. No identifier carries the term at a scope wider than the type that owns it.

The rule applies to every construct the language can nest.

---

## Comments `[llm]`

All comments follow the same visual pattern: lowercase, no trailing period, one idea per line.

```text
#   correct: lowercase, no period
#   another thought goes on its own line
```

---

## Comma Rule (Rule of 3) `[llm]`

The rule of three is a starting point for common sense, not a hard limit. The real goal is to avoid exceptionally long lines that could make editing a list in the code/text difficult.

### Inline

On the same line, the space comes after the comma. When a list, enum, argument list, or aggregate initializer has **3 or fewer** items, keep it on one line. **4 or more** items may also stay inline when the line remains short (under 100 characters) and readable.

### Multiline (leading commas)

Any list that is split across multiple lines must use the **leading comma** style — the comma starts the line.

Split across lines in two cases:
1. When there are **4 or more** items and inlining would exceed **100 characters** or hurt readability.
2. When there are **3 or fewer** items, but inlining would exceed **100 characters** or make it hard to read (e.g., nested structures).

```text
#   leading comma style
data = {
     "name": "john"
    ,"age": 31
    ,"flg_developer": true
}
```

## Single-use Variables `[llm]`

A single-use variable is justified when it **captures a value at a specific point in time** — preserving the semantic meaning of what passed through that line. It is **not** justified when it merely renames something at the call site. It is also justified when the **lifetime** of the object it holds is the effect the code depends on, meaning the variable's scope determines when that object is created or released. Inlining such a variable would change when that object is destroyed, so it is not merely a rename.

```text
#   justified: freezes the value at this moment in the pipeline
filtered = data | filter( is_valid ) | to_list( )
data.append( new_item )
clean = normalize( filtered )

#   unjustified: just a new name for the same thing, used once
serialized = to_json( data )
save( serialized )
#   better
save( to_json( data ) )
```

A single-use variable is also justified when the value is passed to a macro. A macro substitutes its argument textually at every occurrence, so an operation passed directly is evaluated once per occurrence. The operation is not inlined into the macro argument; it is captured in a variable and the variable is passed.

```text
#   unjustified: the operation runs once per occurrence of the argument
edges = edge_functions( normalize( direction ), normal )

#   justified: the value is captured before the macro repeats it
unit_direction = normalize( direction )
edges = edge_functions( unit_direction, normal )
```

## Language `[llm]`

All code, comments, and user-facing messages must be in English (US).


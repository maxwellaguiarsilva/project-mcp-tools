# Core Infrastructure

## `sak/using.hpp` — Variadic `using` Macro

Provides `__using( prefix, name1, name2, ... )` — a variadic macro that expands to a series of `using prefix::name;` declarations. Supports up to 64 names per invocation. Also provides `__use_macro( macro, ... )` for invoking a macro over multiple argument groups, and `__use_macro_list( args, ... )` for invoking multiple macros over the same argument list. Reduces visual noise when importing multiple symbols from the same namespace.

## `sak/macro/class_helpers.hpp` — Constructor/Destructor Macros

Standardized macros for common copy/move constructor/destructor patterns:
- `use_default_copy_ctc`, `use_default_move_ctc`, `use_default_copy_move_ctc`
- `use_non_default_copy_ctc`, `use_non_default_move_ctc`, `use_non_default_copy_move_ctc`
- `delete_copy_ctc`, `delete_move_ctc`, `delete_copy_move_ctc`
- `use_default_dtc`, `use_non_default_dtc`

## `sak/ensure.hpp` — Runtime Assertion

Niebloid `sak::ensure( expression, message )` that throws `std::runtime_error` with the given message when the expression is false. Also defines the global constants `exit_success` / `exit_failure`.

## `sak/concepts.hpp` — Core Concepts

- `is_callable< t_callable, t_args... >` — the compiler accepts calling the object via `operator( )`.
- `is_tuple< t_tuple >` — the type is tuple-like ( has `tuple_size` ).
- `is_class< t_type >` — the type is a class ( wraps `std::is_class_v` ).
- `is_union< t_type >` — the type is a union ( wraps `std::is_union_v` ).
- `is_enum< t_type >` — the type is an enum ( wraps `std::is_enum_v` ).
- `is_castable_enum< t_enum, t_target >` — the enum type has enumerators statically castable to `t_target`.
- `is_same_decayed< t_first, t_rest... >` — variadic identity; true when every type is the same as `t_first` after `remove_cvref_t` ( strips references and cv-qualifiers ). Built on `std::same_as`.

## `sak/sak.hpp` — Main Header

Aggregates `macro/class_helpers.hpp`, `ensure.hpp`, `concepts.hpp`. Defines `sak::byte` as `uint8_t`.

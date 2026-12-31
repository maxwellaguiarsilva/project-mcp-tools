# The `sak` Library

The core of this project is the `sak` library ( Swiss Army Knife ). It is designed as a collection of generic, domain-independent utilities covering mathematics, geometry, ranges, and design patterns.

- **Domain Agnostic:** It contains no business logic or hardware dependencies.
- **Modern Paradigms:** It leverages C++26 features such as `ranges`, `views`, concepts, and custom `Niebloids` to reduce visual noise and promote **functional composition**.
- **Native STL Integration:** All pipeable utilities are native `std::ranges::range_adaptor_closure` objects; the STL's own `operator|` routes every pipeline. There are no custom global `operator|` overloads.

---

## Directory Structure

- Root headers: `sak.hpp` (aggregator), `using.hpp` (the `__using` macro families), `ensure.hpp`, `concepts.hpp`, `format.hpp`, `string.hpp`, `enum.hpp`.
- `macro/` — `class_helpers.hpp` (constructor/destructor macros); `expand64/` — generated expansion families consumed by `using.hpp`.
- `meta/` — `meta.hpp`: compile-time virtual method, enumerator, and padding-free layout reflection.
- `fso/` — `file.hpp`, `text_file.hpp`.
- `math/` — `math.hpp`, `vector.hpp`, `concepts.hpp`, `error.hpp`, `range_operators.hpp`.
- `pattern/` — `dispatcher.hpp`, `tupled.hpp`, `value_or.hpp`, `parse.hpp`, `bitmask.hpp`, `cast.hpp`.
- `ranges/` — `to.hpp`, `concepts.hpp`, `contains.hpp`, `count_to.hpp`, `fold_left_first.hpp`, `index_of.hpp`, `transform.hpp`, `chunk.hpp`.
- `ranges/views/` — `enumerate.hpp`, `cartesian_product.hpp`, `reversed.hpp`, `rotated.hpp`, `regex_matches.hpp`.
- `geometry/` — `point.hpp`, `geometry.hpp`, `line_view.hpp`, `concepts.hpp`.
- `opengl/` — `opengl.hpp`, `buffer.hpp`, `shader.hpp`, `program.hpp`, `vertex_array.hpp`, `fetch_log.hpp`, `glad/`.
- `sdl3/` — `core.hpp`, `window.hpp`, `display.hpp`, `audio.hpp`, `opengl/`.

---

## Modules

- [Core Infrastructure](core.md) — `using`, `macro/class_helpers`, `ensure`, `concepts`, `sak.hpp`.
- [`sak/fso/`](fso.md) — file-system objects: `file` and `text_file`.
- [`sak/meta/`](meta.md) — compile-time reflection: virtual method override model, enum name/value reflection, and padding-free layout.
- [`sak/math/`](math.md) — arithmetic operations, math functions, math concepts, vector math.
- [`sak/pattern/`](pattern.md) — design patterns: dispatcher, tupled, value_or, parse, bitmask.
- [`sak/ranges/`](ranges.md) — range utilities and views.
- [`sak/geometry/`](geometry.md) — geometry primitives and the `point` core class.
- [`sak/opengl/`](opengl.md) — generic OpenGL object wrappers: buffer, shader, program, and vertex array.

- **Pending:** `format.hpp`, `string.hpp`, and `macro/expand64/` have no dedicated document. The SDL3 coverage lives in the analysis tree at `docs/agent/analyses/sdl3/`.

---

## Guides

- [Scope Operator Discipline](scope-operator.md): name resolution, object aliases, imports, and collision handling for scope operator use.

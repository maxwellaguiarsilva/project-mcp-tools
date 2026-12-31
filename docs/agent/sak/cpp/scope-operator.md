# Scope Operator Discipline

Rules for choosing names and scope operators in C++ headers and their consumers.

## Name Resolution

- Resolve names from the current namespace without qualification.
- Import symbols from another namespace with `__using`, `__using_alias`, `__using_static`, or `__using_inline` at the narrowest consuming scope.
- Import enumerators with `using enum` at the narrowest consuming scope.
- Keep `::std::move` and `::std::forward` qualified for ADL-sensitive forwarding.
- Keep static member calls and nested member access qualified when the type system requires a member path.

## Object-Local Aliases

- Select the geometry alias for each object according to the number of geometry types it consumes.
- An object with one geometry uses the local alias `geometry`, bound to `::sak::g2i` or `::sak::g2f`.
- An object with more than one geometry uses the three-character aliases `g2i` and `g2f`.
- Use the selected alias once per access with a single scope operator, as in `geometry::size`, `g2i::size`, or `g2f::position`.
- Keep the full `::sak::g2i` or `::sak::g2f` path inside the alias declaration only.
- Import repeated static axes with `__using_static` at the consuming class scope.

## Name Collisions

- Keep member names distinct from the type names used by the class.
- Bind a colliding type to one local alias with a distinct name at the narrowest scope.
- Repeat qualified names only where the language requires disambiguation.

## Review Checklist

- Every usage site resolves through the current namespace or one imported symbol.
- Same-namespace paths appear only inside import and alias declarations.
- Enum accesses use `using enum` at the consuming scope.
- Geometry accesses use one scope operator per occurrence through the object alias: `geometry` for one geometry type, and `g2i` and `g2f` for multiple geometry types.
- Repeated static axes use `__using_static`.

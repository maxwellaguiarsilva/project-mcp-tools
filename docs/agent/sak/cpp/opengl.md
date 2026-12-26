# `sak/opengl/` OpenGL Objects

Header-only OpenGL object wrappers and canonical Direct State Access operations. The module models OpenGL resources as generic objects with explicit context operations; it carries no consumer document format, payload layout or rendering pipeline.

`opengl.hpp` is the module aggregator. Every object header is consumed through it from outside the domain.

| Header | Subject |
|---|---|
| `buffer.hpp` | generic buffer object, immutable byte storage, ranged access and indexed binding |
| `shader.hpp` | shader stage enum and shader object compilation |
| `program.hpp` | linked program object and shader range concept |
| `vertex_array.hpp` | vertex array object ownership and activation |
| `fetch_log.hpp` | complete OpenGL info log retrieval |
| `raii_destructor.hpp` | reflected release state used by `raii_glunit` |
| `raii_glunit.hpp` | handle-body base owning one OpenGL identifier and releasing it through the reflected delete entry point |

---

## `buffer.hpp` Buffer

Declared in `include/sak/opengl/buffer.hpp`. `sak::opengl::buffer` owns one OpenGL buffer object and an immutable byte store created with `glNamedBufferStorage`.

- A buffer object is a generic resource. It carries no target, binding slot, payload type, shader or program identity.
- `buffer::flag` maps the storage flags (`dynamic_storage`, `map_read`, `map_write`, `map_persistent`, `map_coherent`, `client_storage`) and `buffer::storage_flags` composes them through `sak::pattern::bitmask`.
- The size constructor creates a store of the requested byte count. The `span<const byte>` constructor creates the store with initial content.
- `update( offset, span<const byte> )` performs a ranged `glNamedBufferSubData` write.
- `read( offset, span<byte> )` performs a ranged `glGetNamedBufferSubData` read.
- `size( )` returns the immutable byte size tracked by the wrapper.
- `buffer::target` maps the indexed buffer binding targets (`atomic_counter`, `shader_storage`, `transform_feedback`, `uniform`).
- `bind( target, index )` connects the buffer to an indexed binding point with `glBindBufferBase`. `bind_range( target, index, offset, size )` uses `glBindBufferRange`.
- Binding is a context state operation requested on demand; the buffer does not store the last target or index.
- The buffer object is owned through `raii_glunit< ^^gl_delete_buffers >`, exposed only through the wrapper operations.

---

## `shader.hpp` Shader

Declared in `include/sak/opengl/shader.hpp`. `sak::opengl::shader` owns one compiled shader stage.

### `shader::type`

`enum class type : GLenum` maps each stage name to its OpenGL enumerator:

| Enumerator | GL enumerator |
|---|---|
| `vertex` | `GL_VERTEX_SHADER` |
| `fragment` | `GL_FRAGMENT_SHADER` |
| `geometry` | `GL_GEOMETRY_SHADER` |
| `tess_control` | `GL_TESS_CONTROL_SHADER` |
| `tess_evaluation` | `GL_TESS_EVALUATION_SHADER` |
| `compute` | `GL_COMPUTE_SHADER` |

### `shader` construction

`shader( const string& source, const type shader_type )` creates a shader object, uploads the in-memory source, compiles it and reads `GL_COMPILE_STATUS`. On failure it throws `std::runtime_error` carrying the info log returned by `fetch_log( gl_get_shader_info_log, id( ) )`.

The shader object is owned through `raii_glunit< ^^gl_delete_shader >`. `program` is a friend so it can attach the shader without exposing the handle. Document section markers, stage-name dispatch and map compilation belong to the consumer; the shader object consumes one source and one stage.

---

## `program.hpp` Program

Declared in `include/sak/opengl/program.hpp`.

- `is_shader_range` accepts any `std::ranges::input_range` whose `range_reference_t` converts to `const shader&`.
- `program( const t_range& shaders )` creates a program object, attaches every shader in the range, links and reads `GL_LINK_STATUS`. On failure it throws `std::runtime_error` carrying the info log returned by `fetch_log( gl_get_program_info_log, id( ) )`.
- `use( )` activates the program with `glUseProgram`.
- The program object is owned through `raii_glunit< ^^gl_delete_program >`.
- Linking shaders does not own or bind buffers. Buffer bindings remain context state reached through `buffer::bind` or `buffer::bind_range`.

---

## `vertex_array.hpp` Vertex Array

Declared in `include/sak/opengl/vertex_array.hpp`. `sak::opengl::vertex_array` inherits `raii_glunit< ^^gl_delete_vertex_arrays >`, owns one vertex array object and exposes `bind( )`, which activates it with `glBindVertexArray`.

---

## Source Boundary

`sak/opengl` consumes GLSL text and byte spans, and produces owned OpenGL objects and context operations:

- `shader` takes source text and a stage.
- `program` takes a range of compiled shaders.
- `buffer` takes a byte size or byte span and storage flags.
- `buffer::update` and `buffer::read` take byte spans.

Any data source or document format produces those inputs. Consumer-specific layers such as `source/figures_demo.cpp` hold typed SSBO headers, payload growth, binding slot lists, section parsing and shader assembly above these primitives.

---

## Usage

```cpp
#include <span>
#include <sak/sak.hpp>
#include <sak/using.hpp>
#include <sak/opengl/opengl.hpp>

__using( ::std::, byte, span, vector )
__using( ::sak::opengl::, buffer, program, shader )

auto main( ) -> int
{
	vector< shader > shaders;
	shaders.emplace_back( vertex_source, shader::type::vertex );
	shaders.emplace_back( fragment_source, shader::type::fragment );
	program linked( shaders );
	linked.use( );

	const buffer storage( sizeof( float ) * 8, buffer::flag::dynamic_storage );
	storage.bind( buffer::target::uniform, 0 );

	return	exit_success;
}
```

---

## Tests

The module has no structured test. It is exercised by `source/figures_demo.cpp`, which builds generic `buffer` objects through its demo-side typed storage transport, compiles shader objects, links the program and binds the buffers to indexed shader storage slots.

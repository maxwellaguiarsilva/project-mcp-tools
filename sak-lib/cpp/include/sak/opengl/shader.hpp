//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_015356114
#define header_guard_015356114


#include <sak/meta/meta.hpp>
#include <sak/opengl/fetch_log.hpp>
#include <sak/ranges/contains.hpp>
#include <sak/ranges/views/regex_matches.hpp>


namespace sak {
namespace opengl {


__using( ::sak::meta::, is_flat, kind_of )
__using( ::sak::math::, max )
__using( ::sak::ranges::, contains )
__using( ::sak::ranges::views::, match_pair, regex_matches )
__using( ::std::
	,convertible_to
	,copy_n
	,make_unique
	,map
	,regex
	,size_t
	,string_view
	,swap
	,unique_ptr
)
__using( ::std::ranges::, input_range, range_reference_t )
__using( ::std::regex_constants::, ECMAScript, multiline )


//	sentinel of an indexed binding point with no buffer assigned
inline constexpr GLint unbound_index{ -1 };

//	an indexed binding point holding a buffer name
inline constexpr auto is_bound = [ ]( const GLint index ) noexcept { return index >= 0; };


//	the payload-independent interface of a buffer that can be bound to a storage slot
struct bindable
{
	virtual ~bindable( ) = default;
	virtual auto bind( const GLint index ) -> void = 0;
};


class shader;


template< typename t_range >
concept is_shader_range = input_range< t_range > and convertible_to<
	 range_reference_t< t_range >
	,const shader&
>;


class shader
{
public:
	enum class type : GLenum
	{
		 vertex				=	GL_VERTEX_SHADER
		,fragment			=	GL_FRAGMENT_SHADER
		,geometry			=	GL_GEOMETRY_SHADER
		,tess_control		=	GL_TESS_CONTROL_SHADER
		,tess_evaluation	=	GL_TESS_EVALUATION_SHADER
		,compute			=	GL_COMPUTE_SHADER
	};
	using	enum	type;
	using	table	=	map< type, shader >;
	using	sections	=	map< string, string >;

	//	compile every named section into a shader of the kind its name declares
	static auto compile( const sections& sections_by_name ) -> table
	{
		table shaders;
		for( const auto& [ name, body ] : sections_by_name )
		{
			const type kind = kind_of< type >( name );
			ensure( not contains( shaders, kind ), "duplicate shader section: " + name );
			shaders.try_emplace( kind, body, kind );
		}
		return	shaders;
	}

	//	split a combined glsl document into its named sections
	//	a section opens with a marker line naming it and closes with the matching marker
	//	the marker is a line comment prefix, a tab, the section name and the -shader suffix
	//	a repeated section is rejected
	//	a document with no section is rejected
	static auto split_sections( const string_view source ) -> sections
	{
		sections parsed_sections;
		for( const auto& [ name, body ] : source
			|	regex_matches( regex( "^//\\t(\\w+)-shader[\\r\\n]([\\s\\S]*?)^//\\t\\1-shader", ECMAScript | multiline ) )
			|	match_pair )
		{
			ensure( not contains( parsed_sections, name ), "duplicate shader section: " + name );
			parsed_sections.emplace( name, body );
		}
		ensure( not parsed_sections.empty( ), "no shader section found" );
		return	parsed_sections;
	}

	//	raii shader storage buffer owning a heap array of packed payloads and an immutable gpu buffer that grows by doubling capacity
	template< typename t_payload >
	class storage_buffer : public bindable
	{
	public:
		static_assert( is_flat< t_payload >, "the ssbo payload must be a tightly packed flat structure" );

		//	element count and float stride prefixed to every ssbo payload so the shader iterates generically
		struct ssbo_header { GLuint m_count; GLuint m_stride; };

		static constexpr size_t default_capacity = 16uz;

		explicit storage_buffer(
			 const size_t initial_count = 0uz
			,const size_t initial_capacity = default_capacity
		)
			:storage_buffer(
				 resolved_tag{ }
				,initial_count
				,max( initial_count, max( initial_capacity, 1uz ) )
			)
		{ }

		auto reserve( const size_t required_capacity ) -> void
		{
			if( required_capacity <= m_capacity )
				return;

			size_t new_capacity = m_capacity;
			while( new_capacity < required_capacity )
				new_capacity *= 2uz;

			auto next_data = make_unique< t_payload[ ] >( new_capacity );
			if( m_count > 0uz )
				copy_n( m_data.get( ), m_count, next_data.get( ) );

			allocate_gpu( new_capacity );
			m_data = ::std::move( next_data );
			m_capacity = new_capacity;
		}

		auto push_back( const t_payload& item ) -> void
		{
			reserve( m_count + 1uz );
			m_data[ m_count ] = item;
			++m_count;
		}

		auto clear( ) noexcept -> void { m_count = 0uz; }

		auto flush( ) const noexcept -> void
		{
			write_header( );
			if( m_count > 0uz )
				gl_named_buffer_sub_data(
					 id( )
					,sizeof( ssbo_header )
					,m_count * sizeof( t_payload )
					,m_data.get( )
				);
		}

		auto operator[ ]( const size_t index ) -> t_payload&
		{
			ensure( index < m_count, "storage buffer index out of range" );
			return	m_data[ index ];
		}

		auto data( ) const noexcept -> t_payload* { return m_data.get( ); }
		auto count( ) const noexcept -> size_t { return m_count; }
		auto capacity( ) const noexcept -> size_t { return m_capacity; }
		auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }

		//	the setter binds the current gpu name so the slot holds a buffer from this call on
		auto bind( const GLint index ) -> void override
		{
			ensure( is_bound( index ), "the storage slot must be a valid binding index" );
			m_slot = index;
			gl_bind_buffer_base( GL_SHADER_STORAGE_BUFFER, index, id( ) );
		}

	private:
		using	raii	=	raii_destructor< ^^gl_delete_buffers >;

		struct resolved_tag { };

		storage_buffer(
			 resolved_tag
			,const size_t initial_count
			,const size_t resolved_capacity
		)
			:m_raii( make_unique< raii >( ) )
			,m_data( make_unique< t_payload[ ] >( resolved_capacity ) )
			,m_capacity( resolved_capacity )
			,m_count( initial_count )
		{ allocate_gpu( m_capacity ); }

		auto id( const GLuint value ) noexcept -> void
		{
			m_raii->m_id[ 0 ] = value;
			if( is_bound( m_slot ) )
				bind( m_slot );
		}

		auto write_header( ) const noexcept -> void
		{
			const ssbo_header header{
				 static_cast< GLuint >( m_count )
				,sizeof( t_payload ) / sizeof( float )
			};
			gl_named_buffer_sub_data( id( ), 0, sizeof( header ), &header );
		}

		auto allocate_gpu( const size_t buffer_capacity ) -> void
		{
			auto next_raii = make_unique< raii >( );
			swap( m_raii, next_raii );

			GLuint buffer_id = 0;
			gl_create_buffers( 1, &buffer_id );
			id( buffer_id );
			gl_named_buffer_storage(
				 id( )
				,sizeof( ssbo_header ) + buffer_capacity * sizeof( t_payload )
				,nullptr
				,GL_DYNAMIC_STORAGE_BIT
			);
			write_header( );
		}

		unique_ptr< raii >	m_raii;
		unique_ptr< t_payload[ ] >	m_data;
		size_t	m_capacity;
		size_t	m_count;
		GLint	m_slot{ unbound_index };
	};


	shader( const string& source, const type shader_type = vertex )
		:m_raii( make_unique< raii >( ) )
	{
		id( gl_create_shader( static_cast< GLenum >( shader_type ) ) );

		const char* const source_cstr	=	source.c_str( );
		gl_shader_source( id( ), 1, &source_cstr, nullptr );
		gl_compile_shader( id( ) );

		int success = 0;
		gl_get_shader_iv( id( ), GL_COMPILE_STATUS, &success );
		if( not success )
			throw	runtime_error( fetch_log( gl_get_shader_info_log, id( ) ) );
	}

private:
	friend class program;

	using	raii	=	raii_destructor< ^^gl_delete_shader >;

	auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id[ 0 ] = value; }

	unique_ptr< raii > m_raii;
};


} } 


#endif



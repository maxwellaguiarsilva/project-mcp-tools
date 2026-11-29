//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_327579479
#define header_guard_327579479


#include <sak/opengl/shader.hpp>


namespace sak {
namespace opengl {


class program
{
public:
	template< is_shader_range t_range >
	explicit program( const t_range& shaders )
		:m_raii( make_unique< raii >( ) )
	{
		id( gl_create_program( ) );
		for( const shader& current_shader : shaders )
			gl_attach_shader( id( ), current_shader.id( ) );

		gl_link_program( id( ) );

		int success = 0;
		gl_get_program_iv( id( ), GL_LINK_STATUS, &success );
		if( not success )
			throw	runtime_error( fetch_log( gl_get_program_info_log, id( ) ) );
	}

	auto use( ) const noexcept -> void { gl_use_program( id( ) ); }

	auto storage_binding( const string& block_name ) const -> GLuint
	{
		const GLuint block_index = gl_get_program_resource_index(
			 id( )
			,GL_SHADER_STORAGE_BLOCK
			,block_name.c_str( )
		);
		ensure( block_index not_eq GL_INVALID_INDEX, "unknown shader storage block: " + block_name );

		const GLenum property = GL_BUFFER_BINDING;
		GLint binding = -1;
		gl_get_program_resource_iv(
			 id( )
			,GL_SHADER_STORAGE_BLOCK
			,block_index
			,1
			,&property
			,1
			,nullptr
			,&binding
		);
		ensure( binding >= 0, "invalid buffer binding for block: " + block_name );
		return	static_cast< GLuint >( binding );
	}

private:
	using	raii	=	raii_destructor< ^^gl_delete_program >;

	auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id[ 0 ] = value; }

	unique_ptr< raii > m_raii;
};


} } 


#endif



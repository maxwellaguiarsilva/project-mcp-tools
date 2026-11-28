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
		:m_raii( make_unique< raii_destructor >( ) )
	{
		id( gl_create_program( ) );
		for( const shader& current_shader : shaders )
			gl_attach_shader( id( ), current_shader.id( ) );

		gl_link_program( id( ) );

		int success = 0;
		gl_get_program_iv( id( ), GL_LINK_STATUS, &success );
		if( not success )
		{
			const string info_log = fetch_log( gl_get_program_info_log, id( ) );
			throw	runtime_error( info_log );
		}
	}

	auto use( ) const noexcept -> void { gl_use_program( id( ) ); }

private:
	auto id( ) const noexcept -> GLuint { return m_raii->m_id; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id = value; }

	struct raii_destructor
	{
		~raii_destructor( ) noexcept { gl_delete_program( m_id ); }

		GLuint	m_id{ 0 };
	};

	unique_ptr< raii_destructor > m_raii;
};


} } 


#endif



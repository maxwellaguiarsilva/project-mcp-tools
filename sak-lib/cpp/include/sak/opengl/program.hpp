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


__using( ::std::, convertible_to )
__using( ::std::ranges::, input_range, range_reference_t )


template< typename t_range >
concept is_shader_range = input_range< t_range > and convertible_to<
	 range_reference_t< t_range >
	,const shader&
>;


//	raii owner of one linked glsl program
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

private:
	using	raii	=	raii_destructor< ^^gl_delete_program >;

	auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id[ 0 ] = value; }

	unique_ptr< raii > m_raii;
};


} } 


#endif



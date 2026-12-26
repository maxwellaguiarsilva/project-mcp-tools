//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_117096077
#define header_guard_117096077


#include <sak/opengl/opengl.hpp>


namespace sak {
namespace opengl {


class vertex_array : public raii_glunit< ^^gl_delete_vertex_arrays >
{
public:
	vertex_array( )
	{
		GLuint vertex_array_id = 0;
		gl_create_vertex_arrays( 1, &vertex_array_id );
		id( vertex_array_id );
	}

	auto bind( ) const noexcept -> void { gl_bind_vertex_array( id( ) ); }
};


} } 


#endif



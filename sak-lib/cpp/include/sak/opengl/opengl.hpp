//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_149785803
#define header_guard_149785803


#include <meta>
#include <sak/sak.hpp>
#include <sak/opengl/glad/gl.h>
#include <sak/opengl/glad/snake_case.hpp>


namespace sak {
namespace opengl {


__using( ::std::meta::, info )


//	handle-body release state for one opengl resource: its identifier and the reflected function that deletes it
template< info t_release >
struct raii_destructor
{
	~raii_destructor( ) noexcept { [: t_release :]( m_id ); }
	GLuint	m_id{ 0 };
};


} } 


#endif



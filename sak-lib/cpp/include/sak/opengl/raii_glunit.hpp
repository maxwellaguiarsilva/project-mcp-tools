//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_655254112
#define header_guard_655254112


#include <sak/opengl/opengl.hpp>


namespace sak {
namespace opengl {


__using( ::std::, make_unique, unique_ptr )


//	handle-body base for one opengl object identifier released through a reflected delete entry point
template< info t_release >
class raii_glunit
{
protected:
	using	raii	=	raii_destructor< t_release >;

	raii_glunit( )
		:m_raii( make_unique< raii >( ) )
	{ }

	auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id[ 0 ] = value; }

private:
	unique_ptr< raii >	m_raii;
};


} } 


#endif



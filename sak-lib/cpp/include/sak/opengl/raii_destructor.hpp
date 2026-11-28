//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_034954976
#define header_guard_034954976


#include <sak/sak.hpp>
#include <meta>
#include <sak/opengl/glad/gl.h>


namespace sak {
namespace opengl {


__using( ::std::, make_unique, size_t, unique_ptr )
__using( ::std::meta::
	,info
	,is_pointer_type
	,parameters_of
	,remove_pointer
	,type_of
)


//	true when the reflected release entry point takes a count followed by an identifier array
consteval auto release_takes_count( const info t_release ) -> bool
{
	const auto parameters = parameters_of( remove_pointer( type_of( t_release ) ) );
	return	parameters.size( ) == 2 and is_pointer_type( parameters[ 1 ] );
}


//	handle-body release state for one opengl resource: its identifiers, its count and the reflected entry point that deletes them
template< info t_release >
struct raii_destructor
{
	explicit raii_destructor( const size_t count = 1 )
		:m_id( make_unique< GLuint[ ] >( count ) )
		,m_count( static_cast< GLsizei >( count ) )
	{ }

	~raii_destructor( ) noexcept
	{
		if constexpr( release_takes_count( t_release ) )
			[: t_release :]( m_count, m_id.get( ) );
		else
			[: t_release :]( m_id[ 0 ] );
	}

	unique_ptr< GLuint[ ] >	m_id;
	GLsizei	m_count{ 0 };
};


} } 


#endif



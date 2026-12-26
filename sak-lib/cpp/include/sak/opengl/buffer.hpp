//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_650382856
#define header_guard_650382856


#include <sak/opengl/opengl.hpp>
#include <sak/pattern/bitmask.hpp>


namespace sak {
namespace opengl {


__using( ::sak::pattern::, bitmask )
__using( ::std::
	,byte
	,make_unique
	,size_t
	,span
	,unique_ptr
)


//	raii owner of one opengl buffer object and its immutable byte store
//	the buffer object is agnostic to shaders and to any target or binding slot
class buffer
{
public:
	enum class flag : GLbitfield
	{
		 dynamic_storage	=	GL_DYNAMIC_STORAGE_BIT
		,map_read			=	GL_MAP_READ_BIT
		,map_write			=	GL_MAP_WRITE_BIT
		,map_persistent		=	GL_MAP_PERSISTENT_BIT
		,map_coherent		=	GL_MAP_COHERENT_BIT
		,client_storage		=	GL_CLIENT_STORAGE_BIT
	};
	using	storage_flags	=	bitmask< flag >;

	enum class target : GLenum
	{
		 atomic_counter		=	GL_ATOMIC_COUNTER_BUFFER
		,shader_storage		=	GL_SHADER_STORAGE_BUFFER
		,transform_feedback	=	GL_TRANSFORM_FEEDBACK_BUFFER
		,uniform			=	GL_UNIFORM_BUFFER
	};

	explicit buffer( const size_t size, const storage_flags flags = storage_flags{ } )
		:m_raii( make_unique< raii >( ) )
		,m_size( size )
	{
		create( nullptr, flags );
	}

	explicit buffer( const span< const byte > data, const storage_flags flags = storage_flags{ } )
		:m_raii( make_unique< raii >( ) )
		,m_size( data.size( ) )
	{
		create( data.data( ), flags );
	}

	auto update( const GLintptr offset, const span< const byte > data ) const noexcept -> void
	{ gl_named_buffer_sub_data( id( ), offset, data.size( ), data.data( ) ); }

	auto read( const GLintptr offset, const span< byte > data ) const noexcept -> void
	{ gl_get_named_buffer_sub_data( id( ), offset, data.size( ), data.data( ) ); }

	auto bind( const target binding_target, const GLuint index ) const noexcept -> void
	{ gl_bind_buffer_base( static_cast< GLenum >( binding_target ), index, id( ) ); }

	auto bind_range( const target binding_target, const GLuint index, const GLintptr offset, const GLsizeiptr size ) const noexcept -> void
	{ gl_bind_buffer_range( static_cast< GLenum >( binding_target ), index, id( ), offset, size ); }

	auto size( ) const noexcept -> size_t { return m_size; }

private:
	using	raii	=	raii_destructor< ^^gl_delete_buffers >;

	auto id( ) const noexcept -> GLuint { return m_raii->m_id[ 0 ]; }
	auto id( const GLuint value ) noexcept -> void { m_raii->m_id[ 0 ] = value; }

	auto create( const void* data, const storage_flags flags ) -> void
	{
		GLuint buffer_id = 0;
		gl_create_buffers( 1, &buffer_id );
		id( buffer_id );
		gl_named_buffer_storage( id( ), m_size, data, flags );
	}

	unique_ptr< raii >	m_raii;
	size_t				m_size;
};


} } 


#endif



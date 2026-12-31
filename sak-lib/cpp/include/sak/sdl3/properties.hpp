//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_357849594
#define header_guard_357849594


#include <sak/sak.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


__using( ::std::
	,function
	,int64_t
	,make_unique
	,optional
	,unique_ptr
)


class display;
class renderer;
class surface;
class texture;
class window;


class properties
{
public:
	enum class type
	{
		 invalid	=	SDL_PROPERTY_TYPE_INVALID
		,pointer	=	SDL_PROPERTY_TYPE_POINTER
		,text		=	SDL_PROPERTY_TYPE_STRING
		,number		=	SDL_PROPERTY_TYPE_NUMBER
		,floating	=	SDL_PROPERTY_TYPE_FLOAT
		,boolean	=	SDL_PROPERTY_TYPE_BOOLEAN
	};

	static inline const string	name_key	=	SDL_PROP_NAME_STRING;

	class pointer_value final
	{
	public:
		constexpr pointer_value( ) noexcept = default;
		constexpr explicit pointer_value( void* value ) noexcept
			:m_value( value )
		{ }

		auto id( ) const noexcept -> void* { return m_value; }
		auto valid( ) const noexcept -> bool { return m_value not_eq nullptr; }
		auto operator == ( const pointer_value& ) const noexcept -> bool = default;

	private:
		void*	m_value{ nullptr };
	};

	using	cleanup_callback	=	function< void( pointer_value ) >;

	class lock_guard final
	{
	public:
		explicit lock_guard( const properties& group )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			ensure( SDL_LockProperties( group.id( ) ), SDL_GetError( ) );
			m_raii->m_id = group.id( );
		}

	private:
		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_id not_eq 0 )
					SDL_UnlockProperties( m_id );
			}

			SDL_PropertiesID	m_id{ 0 };
		};

		unique_ptr< raii_destructor >	m_raii;
	};

	properties( )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		const auto created = SDL_CreateProperties( );
		ensure( created not_eq 0, SDL_GetError( ) );
		m_raii->m_id = created;
		m_raii->m_owned = true;
	}

	static auto global( ) -> properties
	{
		const auto group_id = SDL_GetGlobalProperties( );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	from_id( group_id, false );
	}

	auto id( ) const noexcept -> SDL_PropertiesID { return m_raii->m_id; }
	auto valid( ) const noexcept -> bool { return m_raii->m_id not_eq 0; }
	auto lock( ) const -> lock_guard { return lock_guard{ *this }; }
	auto has( const string& name ) const noexcept -> bool { return SDL_HasProperty( id( ), name.c_str( ) ); }

	auto kind( const string& name ) const noexcept -> type
	{ return static_cast< type >( SDL_GetPropertyType( id( ), name.c_str( ) ) ); }

	auto clear( const string& name ) -> void
	{ ensure( SDL_ClearProperty( id( ), name.c_str( ) ), SDL_GetError( ) ); }

	auto copy_to( properties& destination ) const -> void
	{ ensure( SDL_CopyProperties( id( ), destination.id( ) ), SDL_GetError( ) ); }

	auto pointer( const string& name ) const noexcept -> pointer_value
	{ return pointer_value{ SDL_GetPointerProperty( id( ), name.c_str( ), nullptr ) }; }

	auto pointer_or( const string& name, const pointer_value default_value ) const noexcept -> pointer_value
	{ return pointer_value{ SDL_GetPointerProperty( id( ), name.c_str( ), default_value.id( ) ) }; }

	auto pointer( const string& name, const pointer_value value ) -> void
	{ ensure( SDL_SetPointerProperty( id( ), name.c_str( ), value.id( ) ), SDL_GetError( ) ); }

	auto pointer_with_cleanup( const string& name, const pointer_value value, cleanup_callback handler ) -> void
	{
		if( not value.valid( ) )
			return	pointer( name, value );
		auto state = make_unique< cleanup_state >( cleanup_state{ ::std::move( handler ) } );
		ensure(
			SDL_SetPointerPropertyWithCleanup( id( ), name.c_str( ), value.id( ), cleanup_trampoline, state.release( ) )
			,SDL_GetError( )
		);
	}

	auto text( const string& name ) const -> optional< string >
	{
		const auto* value = SDL_GetStringProperty( id( ), name.c_str( ), nullptr );
		return	value not_eq nullptr ? optional< string >{ value } : optional< string >{ };
	}

	auto text_or( const string& name, const string& default_value ) const -> string
	{
		const auto* value = SDL_GetStringProperty( id( ), name.c_str( ), nullptr );
		return	value not_eq nullptr ? string{ value } : default_value;
	}

	auto text( const string& name, const string& value ) -> void
	{ ensure( SDL_SetStringProperty( id( ), name.c_str( ), value.c_str( ) ), SDL_GetError( ) ); }

	auto number( const string& name ) const noexcept -> int64_t
	{ return SDL_GetNumberProperty( id( ), name.c_str( ), 0 ); }

	auto number_or( const string& name, const int64_t default_value ) const noexcept -> int64_t
	{ return SDL_GetNumberProperty( id( ), name.c_str( ), default_value ); }

	auto number( const string& name, const int64_t value ) -> void
	{ ensure( SDL_SetNumberProperty( id( ), name.c_str( ), value ), SDL_GetError( ) ); }

	auto floating( const string& name ) const noexcept -> float
	{ return SDL_GetFloatProperty( id( ), name.c_str( ), 0.0f ); }

	auto floating_or( const string& name, const float default_value ) const noexcept -> float
	{ return SDL_GetFloatProperty( id( ), name.c_str( ), default_value ); }

	auto floating( const string& name, const float value ) -> void
	{ ensure( SDL_SetFloatProperty( id( ), name.c_str( ), value ), SDL_GetError( ) ); }

	auto boolean( const string& name ) const noexcept -> bool
	{ return SDL_GetBooleanProperty( id( ), name.c_str( ), false ); }

	auto boolean_or( const string& name, const bool default_value ) const noexcept -> bool
	{ return SDL_GetBooleanProperty( id( ), name.c_str( ), default_value ); }

	auto boolean( const string& name, const bool value ) -> void
	{ ensure( SDL_SetBooleanProperty( id( ), name.c_str( ), value ), SDL_GetError( ) ); }

	auto enumerate( const function< void( const string& ) >& callback ) const -> void
	{
		auto state = callback;
		ensure( SDL_EnumerateProperties( id( ), enumerate_callback, &state ), SDL_GetError( ) );
	}

private:
	friend class ::sak::sdl3::display;
	friend class ::sak::sdl3::renderer;
	friend class ::sak::sdl3::surface;
	friend class ::sak::sdl3::texture;
	friend class ::sak::sdl3::window;

	struct uninitialized_tag { };

	struct cleanup_state
	{
		cleanup_callback	handler;
	};

	static auto SDLCALL cleanup_trampoline( void* userdata, void* value ) -> void
	{
		unique_ptr< cleanup_state > state( static_cast< cleanup_state* >( userdata ) );
		if( state->handler )
			state->handler( pointer_value{ value } );
	}

	explicit properties( uninitialized_tag ) noexcept
		:m_raii( make_unique< raii_destructor >( ) )
	{ }

	static auto from_id( const SDL_PropertiesID group_id, const bool owned = false ) noexcept -> properties
	{
		auto instance = properties{ uninitialized_tag{ } };
		instance.m_raii->m_id = group_id;
		instance.m_raii->m_owned = owned;
		return	instance;
	}

	static auto SDLCALL enumerate_callback( void* userdata, SDL_PropertiesID, const char* name ) -> void
	{
		const auto& callback = *static_cast< const function< void( const string& ) >* >( userdata );
		if( callback and name not_eq nullptr )
			callback( name );
	}

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_id not_eq 0 )
				SDL_DestroyProperties( m_id );
		}

		SDL_PropertiesID	m_id{ 0 };
		bool				m_owned{ false };
	};

	unique_ptr< raii_destructor >	m_raii;
};


} } 


#endif



//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_152310294
#define header_guard_152310294


#include <sak/sak.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


__using( ::std::
	,from_chars
	,function
	,make_unique
	,optional
	,stof
	,to_string
	,unique_ptr
	,errc
)


class hints
{
public:
	enum class priority
	{
		 default_priority	=	SDL_HINT_DEFAULT
		,normal				=	SDL_HINT_NORMAL
		,override_priority	=	SDL_HINT_OVERRIDE
	};
	using	enum	priority;

	using	callback	=	function< void( const string&, optional< string >, optional< string > ) >;

	class watcher final
	{
	public:
		watcher( const string& name, callback handler )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			auto state = make_unique< callback_state >( callback_state{ name, ::std::move( handler ) } );
			ensure( SDL_AddHintCallback( name.c_str( ), hint_trampoline, state.get( ) ), SDL_GetError( ) );
			m_raii->m_state = state.release( );
		}

	private:
		struct callback_state
		{
			string		m_name;
			callback	m_handler;
		};

		static auto SDLCALL hint_trampoline( void* userdata, const char* name, const char* old_value, const char* new_value ) -> void
		{
			const auto& state = *static_cast< const callback_state* >( userdata );
			if( not state.m_handler )
				return;
			const auto previous = old_value not_eq nullptr ? optional< string >{ old_value } : optional< string >{ };
			const auto current = new_value not_eq nullptr ? optional< string >{ new_value } : optional< string >{ };
			state.m_handler( name not_eq nullptr ? name : "", previous, current );
		}

		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_state not_eq nullptr )
				{
					SDL_RemoveHintCallback( m_state->m_name.c_str( ), hint_trampoline, m_state );
					delete m_state;
				}
			}

			callback_state*	m_state{ nullptr };
		};

		unique_ptr< raii_destructor >	m_raii;
	};

	static auto set( const string& name, const string& value ) -> void
	{ ensure( SDL_SetHint( name.c_str( ), value.c_str( ) ), SDL_GetError( ) ); }

	static auto set( const string& name, const string& value, const priority level ) -> void
	{ ensure( SDL_SetHintWithPriority( name.c_str( ), value.c_str( ), static_cast< SDL_HintPriority >( level ) ), SDL_GetError( ) ); }

	static auto get( const string& name ) -> optional< string >
	{
		const auto* value = SDL_GetHint( name.c_str( ) );
		return	value not_eq nullptr ? optional< string >{ value } : optional< string >{ };
	}

	static auto get_boolean( const string& name, const bool default_value = false ) noexcept -> bool
	{ return SDL_GetHintBoolean( name.c_str( ), default_value ); }

	static auto set_boolean( const string& name, const bool value, const priority level = normal ) -> void
	{ set( name, value ? "1" : "0", level ); }

	static auto get_number( const string& name, const int default_value = 0 ) -> int
	{
		const auto raw = get( name );
		if( not raw )
			return	default_value;
		int parsed = default_value;
		const auto* first = raw->data( );
		const auto* last = first + raw->size( );
		const auto result = from_chars( first, last, parsed );
		return	( result.ec == errc{ } and result.ptr == last ) ? parsed : default_value;
	}

	static auto set_number( const string& name, const int value, const priority level = normal ) -> void
	{ set( name, to_string( value ), level ); }

	static auto get_floating( const string& name, const float default_value = 0.0f ) -> float
	{
		const auto raw = get( name );
		if( not raw )
			return	default_value;
		try
		{
			return	stof( *raw );
		}
		catch( ... )
		{
			return	default_value;
		}
	}

	static auto set_floating( const string& name, const float value, const priority level = normal ) -> void
	{ set( name, to_string( value ), level ); }

	static auto reset( const string& name ) -> void
	{ ensure( SDL_ResetHint( name.c_str( ) ), SDL_GetError( ) ); }

	static auto reset_all( ) noexcept -> void { SDL_ResetHints( ); }

	static auto watch( const string& name, callback handler ) -> watcher
	{ return watcher{ name, ::std::move( handler ) }; }
};


} } 


#endif



//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_924237253
#define header_guard_924237253


#include <sak/sak.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


__using( ::std::
	,optional
	,ranges::to
	,vector
	,views::iota
	,views::transform
)


enum class system_theme
{
	 unknown	=	SDL_SYSTEM_THEME_UNKNOWN
	,light		=	SDL_SYSTEM_THEME_LIGHT
	,dark		=	SDL_SYSTEM_THEME_DARK
};


class video
{
public:
	static constexpr const char*	wayland_display_key	=	SDL_PROP_GLOBAL_VIDEO_WAYLAND_WL_DISPLAY_POINTER;

	static auto driver_count( ) noexcept -> int { return SDL_GetNumVideoDrivers( ); }

	static auto driver( const int index ) -> optional< string >
	{
		const auto* name = SDL_GetVideoDriver( index );
		return	name not_eq nullptr ? optional< string >{ name } : optional< string >{ };
	}

	static auto drivers( ) -> vector< string >
	{
		return	iota( 0, driver_count( ) )
			| transform( [ ]( const int index ) { return string{ SDL_GetVideoDriver( index ) }; } )
			| to< vector >( );
	}

	static auto current_driver( ) -> optional< string >
	{
		const auto* name = SDL_GetCurrentVideoDriver( );
		return	name not_eq nullptr ? optional< string >{ name } : optional< string >{ };
	}

	static auto screensaver_enabled( ) noexcept -> bool { return SDL_ScreenSaverEnabled( ); }
	static auto enable_screensaver( ) -> void { ensure( SDL_EnableScreenSaver( ), SDL_GetError( ) ); }
	static auto disable_screensaver( ) -> void { ensure( SDL_DisableScreenSaver( ), SDL_GetError( ) ); }

	static auto theme( ) noexcept -> system_theme
	{ return static_cast< system_theme >( SDL_GetSystemTheme( ) ); }
};


} } 


#endif



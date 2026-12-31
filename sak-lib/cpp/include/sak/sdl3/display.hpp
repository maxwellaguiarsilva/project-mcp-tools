//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_805823872
#define header_guard_805823872


#include <sak/geometry/geometry.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


class display
{
public:
	using	geometry	=	::sak::g2i;

	enum class orientation
	{
		 unknown			=	SDL_ORIENTATION_UNKNOWN
		,landscape			=	SDL_ORIENTATION_LANDSCAPE
		,landscape_flipped	=	SDL_ORIENTATION_LANDSCAPE_FLIPPED
		,portrait			=	SDL_ORIENTATION_PORTRAIT
		,portrait_flipped	=	SDL_ORIENTATION_PORTRAIT_FLIPPED
	};
	using	enum	orientation;

	display( ) noexcept : display( SDL_GetPrimaryDisplay( ) ) { }

	explicit display( const SDL_DisplayID display_id ) noexcept
		: m_id( display_id )
	{ }

	auto id( ) const noexcept -> SDL_DisplayID { return m_id; }

	auto size( ) const noexcept -> geometry::size
	{
		SDL_Rect bounds{ };
		SDL_GetDisplayBounds( m_id, &bounds );
		return	{ bounds.w, bounds.h };
	}

	auto current_orientation( ) const noexcept -> orientation
	{ return static_cast< orientation >( SDL_GetCurrentDisplayOrientation( m_id ) ); }

	auto natural_orientation( ) const noexcept -> orientation
	{ return static_cast< orientation >( SDL_GetNaturalDisplayOrientation( m_id ) ); }

private:
	SDL_DisplayID	m_id{ 0 };
};


} } 


#endif



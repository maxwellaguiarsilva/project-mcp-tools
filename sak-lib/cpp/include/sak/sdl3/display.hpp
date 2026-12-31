//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_805823872
#define header_guard_805823872


#include <sak/sdl3/pixels.hpp>
#include <sak/sdl3/properties.hpp>


namespace sak {
namespace sdl3 {


__using( ::std::, optional, span, vector )


class renderer;
class texture;
class window;
struct display_event;


class display
{
public:
	using	geometry	=	::sak::g2i;
	__using_static( geometry::, left, top, width, height )

	enum class orientation
	{
		 unknown			=	SDL_ORIENTATION_UNKNOWN
		,landscape			=	SDL_ORIENTATION_LANDSCAPE
		,landscape_flipped	=	SDL_ORIENTATION_LANDSCAPE_FLIPPED
		,portrait			=	SDL_ORIENTATION_PORTRAIT
		,portrait_flipped	=	SDL_ORIENTATION_PORTRAIT_FLIPPED
	};
	using	enum	orientation;

	struct mode
	{
		using	enum	pixel_format;

		pixel_format	format{ unknown };
		geometry::size	size{ };
		float			pixel_density{ 0.0f };
		float			refresh_rate{ 0.0f };
		int				refresh_rate_numerator{ 0 };
		int				refresh_rate_denominator{ 0 };

	private:
		friend class ::sak::sdl3::display;
		friend class ::sak::sdl3::window;

		static auto from_sdl( const SDL_DisplayMode& source ) noexcept -> mode
		{
			mode result{ };
			result.format					=	static_cast< pixel_format >( source.format );
			result.size						=	{ source.w, source.h };
			result.pixel_density			=	source.pixel_density;
			result.refresh_rate				=	source.refresh_rate;
			result.refresh_rate_numerator	=	source.refresh_rate_numerator;
			result.refresh_rate_denominator	=	source.refresh_rate_denominator;
			result.m_raw					=	source;
			return	result;
		}

		SDL_DisplayMode	m_raw{ };
	};

	static constexpr const char*	hdr_enabled_key			=	SDL_PROP_DISPLAY_HDR_ENABLED_BOOLEAN;
	static constexpr const char*	kmsdrm_orientation_key	=	SDL_PROP_DISPLAY_KMSDRM_PANEL_ORIENTATION_NUMBER;
	static constexpr const char*	wayland_output_key		=	SDL_PROP_DISPLAY_WAYLAND_WL_OUTPUT_POINTER;
	static constexpr const char*	windows_hmonitor_key	=	SDL_PROP_DISPLAY_WINDOWS_HMONITOR_POINTER;

	display( ) noexcept : display( SDL_GetPrimaryDisplay( ) ) { }

	static auto primary( ) noexcept -> display { return display{ }; }

	static auto all( ) -> vector< display >
	{
		int count = 0;
		auto* raw = SDL_GetDisplays( &count );
		ensure( raw not_eq nullptr, SDL_GetError( ) );
		unique_ptr< SDL_DisplayID, decltype( &SDL_free ) > guard( raw, &SDL_free );
		vector< display > list;
		list.reserve( count );
		for( const auto value : span< const SDL_DisplayID >{ raw, static_cast< size_t >( count ) } )
			list.push_back( from_id( value ) );
		return	list;
	}

	static auto for_point( const geometry::position& point ) noexcept -> display
	{
		const SDL_Point value{ left( point ), top( point ) };
		return	display{ SDL_GetDisplayForPoint( &value ) };
	}

	static auto for_rect( const geometry::rectangle& area ) noexcept -> display
	{
		const auto value = to_sdl_rect( area );
		return	display{ SDL_GetDisplayForRect( &value ) };
	}

	static auto for_window( const window& target_window ) noexcept -> display;

	auto id( ) const noexcept -> SDL_DisplayID { return m_id; }
	auto valid( ) const noexcept -> bool { return m_id not_eq 0; }
	auto operator == ( const display& ) const noexcept -> bool = default;

	auto name( ) const -> optional< string >
	{
		const auto* value = SDL_GetDisplayName( m_id );
		return	value not_eq nullptr ? optional< string >{ value } : optional< string >{ };
	}

	auto properties( ) const -> ::sak::sdl3::properties
	{
		const auto group_id = SDL_GetDisplayProperties( m_id );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	::sak::sdl3::properties::from_id( group_id, false );
	}

	auto bounds( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetDisplayBounds( m_id, &value ), SDL_GetError( ) );
		return	from_sdl_rect( value );
	}

	auto usable_bounds( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetDisplayUsableBounds( m_id, &value ), SDL_GetError( ) );
		return	from_sdl_rect( value );
	}

	auto size( ) const noexcept -> geometry::size
	{
		SDL_Rect value{ };
		SDL_GetDisplayBounds( m_id, &value );
		return	{ value.w, value.h };
	}

	auto content_scale( ) const noexcept -> float { return SDL_GetDisplayContentScale( m_id ); }

	auto current_orientation( ) const noexcept -> orientation
	{ return static_cast< orientation >( SDL_GetCurrentDisplayOrientation( m_id ) ); }

	auto natural_orientation( ) const noexcept -> orientation
	{ return static_cast< orientation >( SDL_GetNaturalDisplayOrientation( m_id ) ); }

	auto desktop_mode( ) const noexcept -> optional< mode >
	{
		const auto* raw = SDL_GetDesktopDisplayMode( m_id );
		return	raw not_eq nullptr ? optional< mode >{ mode::from_sdl( *raw ) } : optional< mode >{ };
	}

	auto current_mode( ) const noexcept -> optional< mode >
	{
		const auto* raw = SDL_GetCurrentDisplayMode( m_id );
		return	raw not_eq nullptr ? optional< mode >{ mode::from_sdl( *raw ) } : optional< mode >{ };
	}

	auto fullscreen_modes( ) const -> vector< mode >
	{
		int count = 0;
		auto** raw = SDL_GetFullscreenDisplayModes( m_id, &count );
		ensure( raw not_eq nullptr, SDL_GetError( ) );
		unique_ptr< SDL_DisplayMode*, decltype( &SDL_free ) > guard( raw, &SDL_free );
		vector< mode > list;
		list.reserve( count );
		for( const auto* entry : span< SDL_DisplayMode* const >{ raw, static_cast< size_t >( count ) } )
			if( entry not_eq nullptr )
				list.push_back( mode::from_sdl( *entry ) );
		return	list;
	}

	auto closest_fullscreen_mode(
		const geometry::size& requested_size
		,const float refresh_rate = 0.0f
		,const bool include_high_density_modes = false
	) const noexcept -> optional< mode >
	{
		SDL_DisplayMode result{ };
		return	SDL_GetClosestFullscreenDisplayMode( m_id, width( requested_size ), height( requested_size ), refresh_rate, include_high_density_modes, &result )
			? optional< mode >{ mode::from_sdl( result ) }
			: optional< mode >{ };
	}

private:
	friend class ::sak::sdl3::renderer;
	friend class ::sak::sdl3::texture;
	friend class ::sak::sdl3::window;
	friend struct ::sak::sdl3::display_event;

	explicit display( const SDL_DisplayID display_id ) noexcept
		: m_id( display_id )
	{ }

	static auto from_id( const SDL_DisplayID display_id ) noexcept -> display
	{ return display{ display_id }; }

	static constexpr auto to_sdl_rect( const geometry::rectangle& area ) noexcept -> SDL_Rect
	{
		const auto extent = area.size( );
		return	{ left( area.start ), top( area.start ), width( extent ), height( extent ) };
	}

	static constexpr auto from_sdl_rect( const SDL_Rect& value ) noexcept -> geometry::rectangle
	{ return { { value.x, value.y }, { value.x + value.w, value.y + value.h } }; }

	SDL_DisplayID	m_id{ 0 };
};


} } 


#endif



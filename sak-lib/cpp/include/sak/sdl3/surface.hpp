//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_417288692
#define header_guard_417288692


#include <sak/sdl3/blend_modes.hpp>
#include <sak/sdl3/pixels.hpp>
#include <sak/sdl3/properties.hpp>


namespace sak {
namespace sdl3 {


__using( ::sak::, byte )
__using( ::sak::pattern::, bitmask )
__using( ::std::
	,make_unique
	,optional
	,span
	,uint8_t
	,uint32_t
	,unique_ptr
	,vector
)


class renderer;
class texture;
class window;


class surface
{
public:
	using	geometry	=	::sak::g2i;
	__using_static( geometry::, width, height, left, top, red, green, blue, alpha )

	enum class flag : SDL_SurfaceFlags
	{
		 preallocated	=	SDL_SURFACE_PREALLOCATED
		,lock_needed	=	SDL_SURFACE_LOCK_NEEDED
		,locked			=	SDL_SURFACE_LOCKED
		,simd_aligned	=	SDL_SURFACE_SIMD_ALIGNED
	};
	using	enum	flag;
	using	enum	scale_mode;

	using	surface_flags	=	bitmask< flag >;

	enum class flip_mode
	{
		 none						=	SDL_FLIP_NONE
		,horizontal					=	SDL_FLIP_HORIZONTAL
		,vertical					=	SDL_FLIP_VERTICAL
		,horizontal_and_vertical	=	SDL_FLIP_HORIZONTAL_AND_VERTICAL
	};

	class lock_guard final
	{
	public:
		explicit lock_guard( surface& target )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			ensure( SDL_LockSurface( target.id( ) ), SDL_GetError( ) );
			m_raii->m_surface = target.id( );
		}

		auto pixels( ) const noexcept -> span< byte >
		{
			const auto* raw = m_raii->m_surface;
			return	( raw == nullptr or raw->pixels == nullptr )
				? span< byte >{ }
				: span< byte >{ static_cast< byte* >( raw->pixels ), static_cast< size_t >( raw->pitch ) * static_cast< size_t >( raw->h ) };
		}

	private:
		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_surface not_eq nullptr )
					SDL_UnlockSurface( m_surface );
			}

			SDL_Surface*	m_surface{ nullptr };
		};

		unique_ptr< raii_destructor >	m_raii;
	};

	surface( const geometry::size& size, const pixel_format format )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateSurface( width( size ), height( size ), static_cast< SDL_PixelFormat >( format ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_surface = created;
		m_raii->m_owned = true;
	}

	surface( const geometry::size& size, const pixel_format format, span< byte > pixels, const int pitch )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateSurfaceFrom( width( size ), height( size ), static_cast< SDL_PixelFormat >( format ), pixels.data( ), pitch );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_surface = created;
		m_raii->m_owned = true;
	}

	static auto load( const string& file ) -> surface
	{ return take( SDL_LoadSurface( file.c_str( ) ) ); }

	static auto load_io( SDL_IOStream* stream, const bool close_io = false ) -> surface
	{ return take( SDL_LoadSurface_IO( stream, close_io ) ); }

	static auto load_bmp( const string& file ) -> surface
	{ return take( SDL_LoadBMP( file.c_str( ) ) ); }

	static auto load_bmp_io( SDL_IOStream* stream, const bool close_io = false ) -> surface
	{ return take( SDL_LoadBMP_IO( stream, close_io ) ); }

	static auto load_png( const string& file ) -> surface
	{ return take( SDL_LoadPNG( file.c_str( ) ) ); }

	static auto load_png_io( SDL_IOStream* stream, const bool close_io = false ) -> surface
	{ return take( SDL_LoadPNG_IO( stream, close_io ) ); }

	auto id( ) const noexcept -> SDL_Surface* { return m_raii->m_surface; }
	auto valid( ) const noexcept -> bool { return id( ) not_eq nullptr; }
	auto lock( ) -> lock_guard { return lock_guard{ *this }; }
	auto must_lock( ) const noexcept -> bool { return SDL_MUSTLOCK( id( ) ); }

	auto size( ) const noexcept -> geometry::size
	{
		const auto* raw = id( );
		return	{ raw->w, raw->h };
	}

	auto pitch( ) const noexcept -> int { return id( )->pitch; }
	auto format( ) const noexcept -> pixel_format { return static_cast< pixel_format >( id( )->format ); }
	auto flags( ) const noexcept -> surface_flags { return surface_flags{ static_cast< flag >( id( )->flags ) }; }

	auto data( ) const noexcept -> span< byte >
	{
		const auto* raw = id( );
		return	raw->pixels == nullptr
			? span< byte >{ }
			: span< byte >{ static_cast< byte* >( raw->pixels ), static_cast< size_t >( raw->pitch ) * static_cast< size_t >( raw->h ) };
	}

	auto properties( ) const -> ::sak::sdl3::properties
	{
		const auto group_id = SDL_GetSurfaceProperties( id( ) );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	::sak::sdl3::properties::from_id( group_id, false );
	}

	auto colorspace( ) const noexcept -> ::sak::sdl3::colorspace
	{ return static_cast< ::sak::sdl3::colorspace >( SDL_GetSurfaceColorspace( id( ) ) ); }

	auto colorspace( const ::sak::sdl3::colorspace value ) -> void
	{ ensure( SDL_SetSurfaceColorspace( id( ), static_cast< SDL_Colorspace >( value ) ), SDL_GetError( ) ); }

	auto create_palette( ) -> ::sak::sdl3::palette
	{
		auto* created = SDL_CreateSurfacePalette( id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		return	::sak::sdl3::palette::from_raw( created, false );
	}

	auto palette( ) const noexcept -> ::sak::sdl3::palette
	{ return ::sak::sdl3::palette::from_raw( SDL_GetSurfacePalette( id( ) ), false ); }

	auto palette( const ::sak::sdl3::palette& value ) -> void
	{ ensure( SDL_SetSurfacePalette( id( ), value.id( ) ), SDL_GetError( ) ); }

	auto add_alternate_image( const surface& image ) -> void
	{ ensure( SDL_AddSurfaceAlternateImage( id( ), image.id( ) ), SDL_GetError( ) ); }

	auto has_alternate_images( ) const noexcept -> bool
	{ return SDL_SurfaceHasAlternateImages( id( ) ); }

	auto alternate_images( ) const -> vector< surface >
	{
		int count = 0;
		auto** raw_list = SDL_GetSurfaceImages( id( ), &count );
		ensure( raw_list not_eq nullptr, SDL_GetError( ) );
		vector< surface > result;
		result.reserve( count );
		for( int index = 0; index < count; ++index )
			result.push_back( from_raw( raw_list[ index ], false ) );
		SDL_free( raw_list );
		return	result;
	}

	auto remove_alternate_images( ) noexcept -> void { SDL_RemoveSurfaceAlternateImages( id( ) ); }

	auto save_bmp( const string& file ) const -> void
	{ ensure( SDL_SaveBMP( id( ), file.c_str( ) ), SDL_GetError( ) ); }

	auto save_bmp_io( SDL_IOStream* stream, const bool close_io = false ) const -> void
	{ ensure( SDL_SaveBMP_IO( id( ), stream, close_io ), SDL_GetError( ) ); }

	auto save_png( const string& file ) const -> void
	{ ensure( SDL_SavePNG( id( ), file.c_str( ) ), SDL_GetError( ) ); }

	auto save_png_io( SDL_IOStream* stream, const bool close_io = false ) const -> void
	{ ensure( SDL_SavePNG_IO( id( ), stream, close_io ), SDL_GetError( ) ); }

	auto rle( ) const noexcept -> bool { return SDL_SurfaceHasRLE( id( ) ); }
	auto rle( const bool enabled ) -> void { ensure( SDL_SetSurfaceRLE( id( ), enabled ), SDL_GetError( ) ); }

	auto has_color_key( ) const noexcept -> bool { return SDL_SurfaceHasColorKey( id( ) ); }

	auto color_key( ) const -> optional< uint32_t >
	{
		uint32_t key = 0;
		return	SDL_GetSurfaceColorKey( id( ), &key ) ? optional< uint32_t >{ key } : optional< uint32_t >{ };
	}

	auto color_key( const uint32_t key ) -> void
	{ ensure( SDL_SetSurfaceColorKey( id( ), true, key ), SDL_GetError( ) ); }

	auto clear_color_key( ) -> void
	{ ensure( SDL_SetSurfaceColorKey( id( ), false, 0 ), SDL_GetError( ) ); }

	auto color_mod( ) const -> color
	{
		color result{ };
		ensure( SDL_GetSurfaceColorMod( id( ), &result.red, &result.green, &result.blue ), SDL_GetError( ) );
		ensure( SDL_GetSurfaceAlphaMod( id( ), &result.alpha ), SDL_GetError( ) );
		return	result;
	}

	auto color_mod( const color value ) -> void
	{
		ensure( SDL_SetSurfaceColorMod( id( ), value.red, value.green, value.blue ), SDL_GetError( ) );
		ensure( SDL_SetSurfaceAlphaMod( id( ), value.alpha ), SDL_GetError( ) );
	}

	auto alpha_mod( ) const -> uint8_t
	{
		uint8_t value = 255;
		ensure( SDL_GetSurfaceAlphaMod( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto alpha_mod( const uint8_t value ) -> void
	{ ensure( SDL_SetSurfaceAlphaMod( id( ), value ), SDL_GetError( ) ); }

	auto blend( ) const -> blend_mode
	{
		SDL_BlendMode mode = SDL_BLENDMODE_NONE;
		ensure( SDL_GetSurfaceBlendMode( id( ), &mode ), SDL_GetError( ) );
		return	static_cast< blend_mode >( mode );
	}

	auto blend( const blend_mode mode ) -> void
	{ ensure( SDL_SetSurfaceBlendMode( id( ), static_cast< SDL_BlendMode >( mode ) ), SDL_GetError( ) ); }

	auto clip_rect( ) const -> geometry::rectangle
	{
		SDL_Rect rect{ };
		ensure( SDL_GetSurfaceClipRect( id( ), &rect ), SDL_GetError( ) );
		return	from_sdl_rect( rect );
	}

	auto clip_rect( const optional< geometry::rectangle >& rect ) -> bool
	{
		if( not rect )
			return	SDL_SetSurfaceClipRect( id( ), nullptr );
		const auto raw = to_sdl_rect( *rect );
		return	SDL_SetSurfaceClipRect( id( ), &raw );
	}

	auto flip( const flip_mode mode ) -> void
	{ ensure( SDL_FlipSurface( id( ), static_cast< SDL_FlipMode >( mode ) ), SDL_GetError( ) ); }

	auto rotate( const float angle ) const -> surface
	{ return take( SDL_RotateSurface( id( ), angle ) ); }

	auto duplicate( ) const -> surface
	{ return take( SDL_DuplicateSurface( id( ) ) ); }

	auto scale( const geometry::size& target_size, const scale_mode mode = linear ) const -> surface
	{ return take( SDL_ScaleSurface( id( ), width( target_size ), height( target_size ), static_cast< SDL_ScaleMode >( mode ) ) ); }

	auto convert( const pixel_format format ) const -> surface
	{ return take( SDL_ConvertSurface( id( ), static_cast< SDL_PixelFormat >( format ) ) ); }

	auto convert(
		const pixel_format format
		,const ::sak::sdl3::colorspace target_colorspace
		,const ::sak::sdl3::palette* entries = nullptr
		,const ::sak::sdl3::properties* options = nullptr
	) const -> surface
	{
		return	take( SDL_ConvertSurfaceAndColorspace(
			id( )
			,static_cast< SDL_PixelFormat >( format )
			,entries not_eq nullptr ? entries->id( ) : nullptr
			,static_cast< SDL_Colorspace >( target_colorspace )
			,options not_eq nullptr ? options->id( ) : 0
		) );
	}

	auto premultiply_alpha( const bool linear ) -> void
	{ ensure( SDL_PremultiplySurfaceAlpha( id( ), linear ), SDL_GetError( ) ); }

	auto clear( const geometry::color& value ) -> void
	{ ensure( SDL_ClearSurface( id( ), red( value ), green( value ), blue( value ), alpha( value ) ), SDL_GetError( ) ); }

	auto fill_rect( const optional< geometry::rectangle >& rect, const uint32_t mapped_color ) -> void
	{
		const auto raw = rect ? optional< SDL_Rect >{ to_sdl_rect( *rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_FillSurfaceRect( id( ), raw ? &*raw : nullptr, mapped_color ), SDL_GetError( ) );
	}

	auto fill_rects( const span< const geometry::rectangle > rects, const uint32_t mapped_color ) -> void
	{
		vector< SDL_Rect > raw_rects;
		raw_rects.reserve( rects.size( ) );
		for( const auto& rect : rects )
			raw_rects.push_back( to_sdl_rect( rect ) );
		ensure( SDL_FillSurfaceRects( id( ), raw_rects.data( ), raw_rects.size( ), mapped_color ), SDL_GetError( ) );
	}

	auto blit(
		surface& destination
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurface( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr ), SDL_GetError( ) );
	}

	auto blit_unchecked(
		surface& destination
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurfaceUnchecked( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr ), SDL_GetError( ) );
	}

	auto blit_scaled(
		surface& destination
		,const scale_mode mode = linear
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurfaceScaled( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr, static_cast< SDL_ScaleMode >( mode ) ), SDL_GetError( ) );
	}

	auto blit_unchecked_scaled(
		surface& destination
		,const scale_mode mode = linear
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurfaceUncheckedScaled( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr, static_cast< SDL_ScaleMode >( mode ) ), SDL_GetError( ) );
	}

	auto stretch(
		surface& destination
		,const scale_mode mode = linear
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_StretchSurface( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr, static_cast< SDL_ScaleMode >( mode ) ), SDL_GetError( ) );
	}

	auto blit_tiled(
		surface& destination
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurfaceTiled( id( ), src ? &*src : nullptr, destination.id( ), dst ? &*dst : nullptr ), SDL_GetError( ) );
	}

	auto blit_tiled_scaled(
		surface& destination
		,const float scale
		,const scale_mode mode = linear
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure( SDL_BlitSurfaceTiledWithScale( id( ), src ? &*src : nullptr, scale, static_cast< SDL_ScaleMode >( mode ), destination.id( ), dst ? &*dst : nullptr ), SDL_GetError( ) );
	}

	auto blit_9grid(
		surface& destination
		,const int left_width
		,const int right_width
		,const int top_height
		,const int bottom_height
		,const float scale = 1.0f
		,const scale_mode mode = linear
		,const optional< geometry::rectangle >& source_rect = { }
		,const optional< geometry::rectangle >& destination_rect = { }
	) const -> void
	{
		const auto src = source_rect ? optional< SDL_Rect >{ to_sdl_rect( *source_rect ) } : optional< SDL_Rect >{ };
		const auto dst = destination_rect ? optional< SDL_Rect >{ to_sdl_rect( *destination_rect ) } : optional< SDL_Rect >{ };
		ensure(
			SDL_BlitSurface9Grid(
				id( )
				,src ? &*src : nullptr
				,left_width
				,right_width
				,top_height
				,bottom_height
				,scale
				,static_cast< SDL_ScaleMode >( mode )
				,destination.id( )
				,dst ? &*dst : nullptr
			)
			,SDL_GetError( )
		);
	}

	auto map_rgb( const uint8_t red_value, const uint8_t green_value, const uint8_t blue_value ) const noexcept -> uint32_t
	{ return SDL_MapSurfaceRGB( id( ), red_value, green_value, blue_value ); }

	auto map_rgba( const color value ) const noexcept -> uint32_t
	{ return SDL_MapSurfaceRGBA( id( ), value.red, value.green, value.blue, value.alpha ); }

	auto read_pixel( const geometry::position& position ) const -> color
	{
		color result{ };
		ensure( SDL_ReadSurfacePixel( id( ), left( position ), top( position ), &result.red, &result.green, &result.blue, &result.alpha ), SDL_GetError( ) );
		return	result;
	}

	auto read_pixel_float( const geometry::position& position ) const -> floating_color
	{
		floating_color result{ };
		ensure( SDL_ReadSurfacePixelFloat( id( ), left( position ), top( position ), &result.red, &result.green, &result.blue, &result.alpha ), SDL_GetError( ) );
		return	result;
	}

	auto write_pixel( const geometry::position& position, const color value ) -> void
	{ ensure( SDL_WriteSurfacePixel( id( ), left( position ), top( position ), value.red, value.green, value.blue, value.alpha ), SDL_GetError( ) ); }

	auto write_pixel_float( const geometry::position& position, const floating_color value ) -> void
	{ ensure( SDL_WriteSurfacePixelFloat( id( ), left( position ), top( position ), value.red, value.green, value.blue, value.alpha ), SDL_GetError( ) ); }

	static auto convert_pixels(
		const geometry::size& size
		,const pixel_format source_format
		,const span< const byte > source
		,const int source_pitch
		,const pixel_format destination_format
		,const span< byte > destination
		,const int destination_pitch
	) -> void
	{
		ensure(
			SDL_ConvertPixels(
				width( size )
				,height( size )
				,static_cast< SDL_PixelFormat >( source_format )
				,source.data( )
				,source_pitch
				,static_cast< SDL_PixelFormat >( destination_format )
				,destination.data( )
				,destination_pitch
			)
			,SDL_GetError( )
		);
	}

	static auto convert_pixels(
		const geometry::size& size
		,const pixel_format source_format
		,const ::sak::sdl3::colorspace source_colorspace
		,const ::sak::sdl3::properties* source_properties
		,const span< const byte > source
		,const int source_pitch
		,const pixel_format destination_format
		,const ::sak::sdl3::colorspace destination_colorspace
		,const ::sak::sdl3::properties* destination_properties
		,const span< byte > destination
		,const int destination_pitch
	) -> void
	{
		ensure(
			SDL_ConvertPixelsAndColorspace(
				width( size )
				,height( size )
				,static_cast< SDL_PixelFormat >( source_format )
				,static_cast< SDL_Colorspace >( source_colorspace )
				,source_properties not_eq nullptr ? source_properties->id( ) : 0
				,source.data( )
				,source_pitch
				,static_cast< SDL_PixelFormat >( destination_format )
				,static_cast< SDL_Colorspace >( destination_colorspace )
				,destination_properties not_eq nullptr ? destination_properties->id( ) : 0
				,destination.data( )
				,destination_pitch
			)
			,SDL_GetError( )
		);
	}

	static auto premultiply_alpha(
		const geometry::size& size
		,const pixel_format source_format
		,const span< const byte > source
		,const int source_pitch
		,const pixel_format destination_format
		,const span< byte > destination
		,const int destination_pitch
		,const bool linear
	) -> void
	{
		ensure(
			SDL_PremultiplyAlpha(
				width( size )
				,height( size )
				,static_cast< SDL_PixelFormat >( source_format )
				,source.data( )
				,source_pitch
				,static_cast< SDL_PixelFormat >( destination_format )
				,destination.data( )
				,destination_pitch
				,linear
			)
			,SDL_GetError( )
		);
	}

private:
	friend class ::sak::sdl3::renderer;
	friend class ::sak::sdl3::texture;
	friend class ::sak::sdl3::window;

	struct uninitialized_tag { };

	explicit surface( uninitialized_tag ) noexcept
		:m_raii( make_unique< raii_destructor >( ) )
	{ }

	static auto from_raw( SDL_Surface* raw, const bool owned = false ) noexcept -> surface
	{
		auto instance = surface{ uninitialized_tag{ } };
		instance.m_raii->m_surface = raw;
		instance.m_raii->m_owned = owned;
		return	instance;
	}

	static auto take( SDL_Surface* created ) -> surface
	{
		ensure( created not_eq nullptr, SDL_GetError( ) );
		return	from_raw( created, true );
	}

	static constexpr auto to_sdl_rect( const geometry::rectangle& rect ) noexcept -> SDL_Rect
	{
		const auto extent = rect.size( );
		return	{ left( rect.start ), top( rect.start ), width( extent ), height( extent ) };
	}

	static constexpr auto from_sdl_rect( const SDL_Rect& rect ) noexcept -> geometry::rectangle
	{ return { { rect.x, rect.y }, { rect.x + rect.w, rect.y + rect.h } }; }

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_surface not_eq nullptr )
				SDL_DestroySurface( m_surface );
		}

		SDL_Surface*	m_surface{ nullptr };
		bool			m_owned{ false };
	};

	unique_ptr< raii_destructor >	m_raii;
};


} } 


#endif



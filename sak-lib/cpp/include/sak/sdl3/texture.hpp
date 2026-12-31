//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_799977735
#define header_guard_799977735


#include <sak/sdl3/display.hpp>
#include <sak/sdl3/surface.hpp>


namespace sak {
namespace sdl3 {


__using( ::sak::, byte )
__using( ::std::
	,make_unique
	,optional
	,span
	,uint8_t
	,unique_ptr
)


enum class texture_access
{
	 static_access	=	SDL_TEXTUREACCESS_STATIC
	,streaming		=	SDL_TEXTUREACCESS_STREAMING
	,target			=	SDL_TEXTUREACCESS_TARGET
};

enum class texture_address_mode
{
	 invalid	=	SDL_TEXTURE_ADDRESS_INVALID
	,auto_mode	=	SDL_TEXTURE_ADDRESS_AUTO
	,clamp		=	SDL_TEXTURE_ADDRESS_CLAMP
	,wrap		=	SDL_TEXTURE_ADDRESS_WRAP
};

enum class logical_presentation_mode
{
	 disabled		=	SDL_LOGICAL_PRESENTATION_DISABLED
	,stretch		=	SDL_LOGICAL_PRESENTATION_STRETCH
	,letterbox		=	SDL_LOGICAL_PRESENTATION_LETTERBOX
	,overscan		=	SDL_LOGICAL_PRESENTATION_OVERSCAN
	,integer_scale	=	SDL_LOGICAL_PRESENTATION_INTEGER_SCALE
};


class renderer;


struct vertex
{
	using	geometry	=	::sak::g2f;

	geometry::position	position{ };
	floating_color		color{ };
	geometry::position	tex_coord{ };

private:
	friend class ::sak::sdl3::renderer;

	constexpr auto raw( ) const noexcept -> SDL_Vertex
	{
		return	{
			 .position	=	{ geometry::left( position ), geometry::top( position ) }
			,.color		=	color.raw( )
			,.tex_coord	=	{ geometry::left( tex_coord ), geometry::top( tex_coord ) }
		};
	}
};


class texture
{
	friend class ::sak::sdl3::renderer;

public:
	__using_static( g2i::, width, height )

	static constexpr const char*	create_colorspace_key				=	SDL_PROP_TEXTURE_CREATE_COLORSPACE_NUMBER;
	static constexpr const char*	create_format_key					=	SDL_PROP_TEXTURE_CREATE_FORMAT_NUMBER;
	static constexpr const char*	create_access_key					=	SDL_PROP_TEXTURE_CREATE_ACCESS_NUMBER;
	static constexpr const char*	create_width_key					=	SDL_PROP_TEXTURE_CREATE_WIDTH_NUMBER;
	static constexpr const char*	create_height_key					=	SDL_PROP_TEXTURE_CREATE_HEIGHT_NUMBER;
	static constexpr const char*	create_palette_key					=	SDL_PROP_TEXTURE_CREATE_PALETTE_POINTER;
	static constexpr const char*	create_sdr_white_point_key			=	SDL_PROP_TEXTURE_CREATE_SDR_WHITE_POINT_FLOAT;
	static constexpr const char*	create_hdr_headroom_key				=	SDL_PROP_TEXTURE_CREATE_HDR_HEADROOM_FLOAT;
	static constexpr const char*	create_d3d11_texture_key			=	SDL_PROP_TEXTURE_CREATE_D3D11_TEXTURE_POINTER;
	static constexpr const char*	create_d3d11_texture_u_key			=	SDL_PROP_TEXTURE_CREATE_D3D11_TEXTURE_U_POINTER;
	static constexpr const char*	create_d3d11_texture_v_key			=	SDL_PROP_TEXTURE_CREATE_D3D11_TEXTURE_V_POINTER;
	static constexpr const char*	create_d3d12_texture_key			=	SDL_PROP_TEXTURE_CREATE_D3D12_TEXTURE_POINTER;
	static constexpr const char*	create_d3d12_texture_u_key			=	SDL_PROP_TEXTURE_CREATE_D3D12_TEXTURE_U_POINTER;
	static constexpr const char*	create_d3d12_texture_v_key			=	SDL_PROP_TEXTURE_CREATE_D3D12_TEXTURE_V_POINTER;
	static constexpr const char*	create_metal_pixelbuffer_key		=	SDL_PROP_TEXTURE_CREATE_METAL_PIXELBUFFER_POINTER;
	static constexpr const char*	create_opengl_texture_key			=	SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_NUMBER;
	static constexpr const char*	create_opengl_texture_uv_key		=	SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_UV_NUMBER;
	static constexpr const char*	create_opengl_texture_u_key			=	SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_U_NUMBER;
	static constexpr const char*	create_opengl_texture_v_key			=	SDL_PROP_TEXTURE_CREATE_OPENGL_TEXTURE_V_NUMBER;
	static constexpr const char*	create_opengles2_texture_key		=	SDL_PROP_TEXTURE_CREATE_OPENGLES2_TEXTURE_NUMBER;
	static constexpr const char*	create_opengles2_texture_uv_key		=	SDL_PROP_TEXTURE_CREATE_OPENGLES2_TEXTURE_UV_NUMBER;
	static constexpr const char*	create_opengles2_texture_u_key		=	SDL_PROP_TEXTURE_CREATE_OPENGLES2_TEXTURE_U_NUMBER;
	static constexpr const char*	create_opengles2_texture_v_key		=	SDL_PROP_TEXTURE_CREATE_OPENGLES2_TEXTURE_V_NUMBER;
	static constexpr const char*	create_vulkan_texture_key			=	SDL_PROP_TEXTURE_CREATE_VULKAN_TEXTURE_NUMBER;
	static constexpr const char*	create_vulkan_layout_key			=	SDL_PROP_TEXTURE_CREATE_VULKAN_LAYOUT_NUMBER;
	static constexpr const char*	create_gpu_texture_key				=	SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_POINTER;
	static constexpr const char*	create_gpu_texture_uv_key			=	SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_UV_POINTER;
	static constexpr const char*	create_gpu_texture_u_key			=	SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_U_POINTER;
	static constexpr const char*	create_gpu_texture_v_key			=	SDL_PROP_TEXTURE_CREATE_GPU_TEXTURE_V_POINTER;

	static constexpr const char*	colorspace_key						=	SDL_PROP_TEXTURE_COLORSPACE_NUMBER;
	static constexpr const char*	format_key							=	SDL_PROP_TEXTURE_FORMAT_NUMBER;
	static constexpr const char*	access_key							=	SDL_PROP_TEXTURE_ACCESS_NUMBER;
	static constexpr const char*	width_key							=	SDL_PROP_TEXTURE_WIDTH_NUMBER;
	static constexpr const char*	height_key							=	SDL_PROP_TEXTURE_HEIGHT_NUMBER;
	static constexpr const char*	sdr_white_point_key					=	SDL_PROP_TEXTURE_SDR_WHITE_POINT_FLOAT;
	static constexpr const char*	hdr_headroom_key					=	SDL_PROP_TEXTURE_HDR_HEADROOM_FLOAT;
	static constexpr const char*	d3d11_texture_key					=	SDL_PROP_TEXTURE_D3D11_TEXTURE_POINTER;
	static constexpr const char*	d3d11_texture_u_key					=	SDL_PROP_TEXTURE_D3D11_TEXTURE_U_POINTER;
	static constexpr const char*	d3d11_texture_v_key					=	SDL_PROP_TEXTURE_D3D11_TEXTURE_V_POINTER;
	static constexpr const char*	d3d12_texture_key					=	SDL_PROP_TEXTURE_D3D12_TEXTURE_POINTER;
	static constexpr const char*	d3d12_texture_u_key					=	SDL_PROP_TEXTURE_D3D12_TEXTURE_U_POINTER;
	static constexpr const char*	d3d12_texture_v_key					=	SDL_PROP_TEXTURE_D3D12_TEXTURE_V_POINTER;
	static constexpr const char*	opengl_texture_key					=	SDL_PROP_TEXTURE_OPENGL_TEXTURE_NUMBER;
	static constexpr const char*	opengl_texture_uv_key				=	SDL_PROP_TEXTURE_OPENGL_TEXTURE_UV_NUMBER;
	static constexpr const char*	opengl_texture_u_key				=	SDL_PROP_TEXTURE_OPENGL_TEXTURE_U_NUMBER;
	static constexpr const char*	opengl_texture_v_key				=	SDL_PROP_TEXTURE_OPENGL_TEXTURE_V_NUMBER;
	static constexpr const char*	opengl_texture_target_key			=	SDL_PROP_TEXTURE_OPENGL_TEXTURE_TARGET_NUMBER;
	static constexpr const char*	opengl_tex_width_key				=	SDL_PROP_TEXTURE_OPENGL_TEX_W_FLOAT;
	static constexpr const char*	opengl_tex_height_key				=	SDL_PROP_TEXTURE_OPENGL_TEX_H_FLOAT;
	static constexpr const char*	opengles2_texture_key				=	SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_NUMBER;
	static constexpr const char*	opengles2_texture_uv_key			=	SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_UV_NUMBER;
	static constexpr const char*	opengles2_texture_u_key				=	SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_U_NUMBER;
	static constexpr const char*	opengles2_texture_v_key				=	SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_V_NUMBER;
	static constexpr const char*	opengles2_texture_target_key		=	SDL_PROP_TEXTURE_OPENGLES2_TEXTURE_TARGET_NUMBER;
	static constexpr const char*	vulkan_texture_key					=	SDL_PROP_TEXTURE_VULKAN_TEXTURE_NUMBER;
	static constexpr const char*	gpu_texture_key						=	SDL_PROP_TEXTURE_GPU_TEXTURE_POINTER;
	static constexpr const char*	gpu_texture_uv_key					=	SDL_PROP_TEXTURE_GPU_TEXTURE_UV_POINTER;
	static constexpr const char*	gpu_texture_u_key					=	SDL_PROP_TEXTURE_GPU_TEXTURE_U_POINTER;
	static constexpr const char*	gpu_texture_v_key					=	SDL_PROP_TEXTURE_GPU_TEXTURE_V_POINTER;

	class lock_guard final
	{
	public:
		explicit lock_guard( texture& target, const optional< g2i::rectangle >& area = { } )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			const auto raw_area = to_optional_rect( area );
			void* raw_pixels = nullptr;
			ensure( SDL_LockTexture( target.id( ), raw_area ? &*raw_area : nullptr, &raw_pixels, &m_pitch ), SDL_GetError( ) );
			m_raii->m_texture = target.id( );
			const auto texture_size = area ? area->size( ) : g2i::size{ target.size( ) };
			m_size = texture_size;
			m_pixels = static_cast< byte* >( raw_pixels );
		}

		auto pitch( ) const noexcept -> int { return m_pitch; }
		auto size( ) const noexcept -> const g2i::size& { return m_size; }

		auto pixels( ) const noexcept -> span< byte >
		{
			return	( m_pixels == nullptr or m_pitch <= 0 )
				? span< byte >{ }
				: span< byte >{ m_pixels, static_cast< size_t >( m_pitch ) * static_cast< size_t >( height( m_size ) ) };
		}

	private:
		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_texture not_eq nullptr )
					SDL_UnlockTexture( m_texture );
			}

			SDL_Texture*	m_texture{ nullptr };
		};

		unique_ptr< raii_destructor >	m_raii;
		byte*							m_pixels{ nullptr };
		int								m_pitch{ 0 };
		g2i::size					m_size{ };
	};

	class surface_lock_guard final
	{
	public:
		explicit surface_lock_guard( texture& target, const optional< g2i::rectangle >& area = { } )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			const auto raw_area = to_optional_rect( area );
			SDL_Surface* locked_surface = nullptr;
			ensure( SDL_LockTextureToSurface( target.id( ), raw_area ? &*raw_area : nullptr, &locked_surface ), SDL_GetError( ) );
			m_raii->m_texture = target.id( );
			m_surface = locked_surface;
		}

		auto target( ) const noexcept -> surface { return wrap_surface( m_surface ); }

	private:
		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_texture not_eq nullptr )
					SDL_UnlockTexture( m_texture );
			}

			SDL_Texture*	m_texture{ nullptr };
		};

		unique_ptr< raii_destructor >	m_raii;
		SDL_Surface*					m_surface{ nullptr };
	};

	auto id( ) const noexcept -> SDL_Texture* { return m_raii->m_texture; }
	auto valid( ) const noexcept -> bool { return id( ) not_eq nullptr; }

	auto properties( ) const -> ::sak::sdl3::properties
	{
		const auto group_id = SDL_GetTextureProperties( id( ) );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	::sak::sdl3::properties::from_id( group_id, false );
	}

	auto size( ) const -> g2f::size
	{
		float texture_width = 0.0f;
		float texture_height = 0.0f;
		ensure( SDL_GetTextureSize( id( ), &texture_width, &texture_height ), SDL_GetError( ) );
		return	{ texture_width, texture_height };
	}

	auto palette( ) const noexcept -> ::sak::sdl3::palette
	{ return ::sak::sdl3::palette::from_raw( SDL_GetTexturePalette( id( ) ), false ); }

	auto palette( const ::sak::sdl3::palette* entries ) -> void
	{ ensure( SDL_SetTexturePalette( id( ), entries not_eq nullptr ? entries->id( ) : nullptr ), SDL_GetError( ) ); }

	auto color_mod( ) const -> color
	{
		color result{ };
		ensure( SDL_GetTextureColorMod( id( ), &result.red, &result.green, &result.blue ), SDL_GetError( ) );
		return	result;
	}

	auto color_mod( const color value ) -> void
	{ ensure( SDL_SetTextureColorMod( id( ), value.red, value.green, value.blue ), SDL_GetError( ) ); }

	auto color_mod_float( ) const -> floating_color
	{
		floating_color result{ };
		ensure( SDL_GetTextureColorModFloat( id( ), &result.red, &result.green, &result.blue ), SDL_GetError( ) );
		return	result;
	}

	auto color_mod_float( const floating_color value ) -> void
	{ ensure( SDL_SetTextureColorModFloat( id( ), value.red, value.green, value.blue ), SDL_GetError( ) ); }

	auto alpha_mod( ) const -> uint8_t
	{
		uint8_t value = 255;
		ensure( SDL_GetTextureAlphaMod( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto alpha_mod( const uint8_t value ) -> void
	{ ensure( SDL_SetTextureAlphaMod( id( ), value ), SDL_GetError( ) ); }

	auto alpha_mod_float( ) const -> float
	{
		float value = 1.0f;
		ensure( SDL_GetTextureAlphaModFloat( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto alpha_mod_float( const float value ) -> void
	{ ensure( SDL_SetTextureAlphaModFloat( id( ), value ), SDL_GetError( ) ); }

	auto blend( ) const -> blend_mode
	{
		SDL_BlendMode mode = SDL_BLENDMODE_NONE;
		ensure( SDL_GetTextureBlendMode( id( ), &mode ), SDL_GetError( ) );
		return	static_cast< blend_mode >( mode );
	}

	auto blend( const blend_mode mode ) -> void
	{ ensure( SDL_SetTextureBlendMode( id( ), static_cast< SDL_BlendMode >( mode ) ), SDL_GetError( ) ); }

	auto scale( ) const -> scale_mode
	{
		SDL_ScaleMode mode = SDL_SCALEMODE_INVALID;
		ensure( SDL_GetTextureScaleMode( id( ), &mode ), SDL_GetError( ) );
		return	static_cast< scale_mode >( mode );
	}

	auto scale( const scale_mode mode ) -> void
	{ ensure( SDL_SetTextureScaleMode( id( ), static_cast< SDL_ScaleMode >( mode ) ), SDL_GetError( ) ); }

	auto update( const optional< g2i::rectangle >& area, const span< const byte > pixels, const int pitch ) -> void
	{
		const auto raw_area = to_optional_rect( area );
		ensure( SDL_UpdateTexture( id( ), raw_area ? &*raw_area : nullptr, pixels.data( ), pitch ), SDL_GetError( ) );
	}

	auto update_yuv(
		const optional< g2i::rectangle >& area
		,const span< const byte > y_plane
		,const int y_pitch
		,const span< const byte > u_plane
		,const int u_pitch
		,const span< const byte > v_plane
		,const int v_pitch
	) -> void
	{
		const auto raw_area = to_optional_rect( area );
		ensure(
			SDL_UpdateYUVTexture(
				id( )
				,raw_area ? &*raw_area : nullptr
				,y_plane.data( )
				,y_pitch
				,u_plane.data( )
				,u_pitch
				,v_plane.data( )
				,v_pitch
			)
			,SDL_GetError( )
		);
	}

	auto update_nv(
		const optional< g2i::rectangle >& area
		,const span< const byte > y_plane
		,const int y_pitch
		,const span< const byte > uv_plane
		,const int uv_pitch
	) -> void
	{
		const auto raw_area = to_optional_rect( area );
		ensure(
			SDL_UpdateNVTexture(
				id( )
				,raw_area ? &*raw_area : nullptr
				,y_plane.data( )
				,y_pitch
				,uv_plane.data( )
				,uv_pitch
			)
			,SDL_GetError( )
		);
	}

	auto lock( const optional< g2i::rectangle >& area = { } ) -> lock_guard
	{ return lock_guard{ *this, area }; }

	auto lock_surface( const optional< g2i::rectangle >& area = { } ) -> surface_lock_guard
	{ return surface_lock_guard{ *this, area }; }

private:
	struct uninitialized_tag { };

	texture(
		SDL_Renderer* raw_renderer
		,const pixel_format format
		,const texture_access access
		,const g2i::size& size
	)
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateTexture(
			raw_renderer
			,static_cast< SDL_PixelFormat >( format )
			,static_cast< SDL_TextureAccess >( access )
			,width( size )
			,height( size )
		);
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_texture = created;
		m_raii->m_owned = true;
	}

	texture( SDL_Renderer* raw_renderer, const surface& source )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateTextureFromSurface( raw_renderer, source.id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_texture = created;
		m_raii->m_owned = true;
	}

	texture( SDL_Renderer* raw_renderer, const ::sak::sdl3::properties& creation_properties )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateTextureWithProperties( raw_renderer, creation_properties.id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_texture = created;
		m_raii->m_owned = true;
	}

	static auto from_raw( SDL_Texture* raw, const bool owned = false ) noexcept -> texture
	{
		auto instance = texture{ uninitialized_tag{ } };
		instance.m_raii->m_texture = raw;
		instance.m_raii->m_owned = owned;
		return	instance;
	}

	auto renderer_raw( ) const noexcept -> SDL_Renderer* { return SDL_GetRendererFromTexture( id( ) ); }

	static auto wrap_surface( SDL_Surface* raw ) noexcept -> surface
	{ return surface::from_raw( raw, false ); }

	explicit texture( uninitialized_tag ) noexcept
		:m_raii( make_unique< raii_destructor >( ) )
	{ }

	static constexpr auto to_optional_rect( const optional< g2i::rectangle >& area ) noexcept -> optional< SDL_Rect >
	{
		return	area
			? optional< SDL_Rect >{ display::to_sdl_rect( *area ) }
			: optional< SDL_Rect >{ };
	}

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_texture not_eq nullptr )
				SDL_DestroyTexture( m_texture );
		}

		SDL_Texture*	m_texture{ nullptr };
		bool			m_owned{ false };
	};

	unique_ptr< raii_destructor >	m_raii;
};


} } 


#endif



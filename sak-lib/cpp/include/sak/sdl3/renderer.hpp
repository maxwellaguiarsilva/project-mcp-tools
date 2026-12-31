//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_802716706
#define header_guard_802716706


#include <sak/sdl3/texture.hpp>
#include <sak/sdl3/window.hpp>


namespace sak {
namespace sdl3 {


__using( ::sak::, byte )
__using( ::std::
	,int64_t
	,make_unique
	,optional
	,span
	,uint32_t
	,unique_ptr
	,vector
)


class renderer
{
public:
	using	geometry		=	::sak::g2i;
	using	geometry_float	=	::sak::g2f;
	__using_static( geometry::, width, height )

	struct logical_presentation_state
	{
		geometry::size				size{ };
		logical_presentation_mode	mode{ logical_presentation_mode::disabled };
	};

	struct texture_address_state
	{
		texture_address_mode	horizontal{ texture_address_mode::auto_mode };
		texture_address_mode	vertical{ texture_address_mode::auto_mode };
	};

	struct window_and_renderer;

	class gpu_render_state final
	{
	public:
		gpu_render_state( SDL_Renderer* raw_renderer, const SDL_GPURenderStateCreateInfo& create_info )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			auto* created = SDL_CreateGPURenderState( raw_renderer, &create_info );
			ensure( created not_eq nullptr, SDL_GetError( ) );
			m_raii->m_state = created;
			m_raii->m_owned = true;
		}

		static auto from_raw( SDL_GPURenderState* raw, const bool owned = false ) noexcept -> gpu_render_state
		{
			auto instance = gpu_render_state{ uninitialized_tag{ } };
			instance.m_raii->m_state = raw;
			instance.m_raii->m_owned = owned;
			return	instance;
		}

		auto id( ) const noexcept -> SDL_GPURenderState* { return m_raii->m_state; }
		auto valid( ) const noexcept -> bool { return id( ) not_eq nullptr; }

		auto fragment_uniforms( const uint32_t slot_index, const span< const byte > data ) -> void
		{ ensure( SDL_SetGPURenderStateFragmentUniforms( id( ), slot_index, data.data( ), data.size( ) ), SDL_GetError( ) ); }

	private:
		struct uninitialized_tag { };

		explicit gpu_render_state( uninitialized_tag ) noexcept
			:m_raii( make_unique< raii_destructor >( ) )
		{ }

		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_owned and m_state not_eq nullptr )
					SDL_DestroyGPURenderState( m_state );
			}

			SDL_GPURenderState*	m_state{ nullptr };
			bool				m_owned{ false };
		};

		unique_ptr< raii_destructor >	m_raii;
	};

	static constexpr int			debug_text_font_character_size	=	SDL_DEBUG_TEXT_FONT_CHARACTER_SIZE;
	static constexpr const char*	gpu_driver_name					=	SDL_GPU_RENDERER;
	static constexpr const char*	software_driver_name			=	SDL_SOFTWARE_RENDERER;
	static constexpr int			vsync_disabled					=	SDL_RENDERER_VSYNC_DISABLED;
	static constexpr int			vsync_adaptive					=	SDL_RENDERER_VSYNC_ADAPTIVE;

	static constexpr const char*	create_name_key										=	SDL_PROP_RENDERER_CREATE_NAME_STRING;
	static constexpr const char*	create_window_key									=	SDL_PROP_RENDERER_CREATE_WINDOW_POINTER;
	static constexpr const char*	create_surface_key									=	SDL_PROP_RENDERER_CREATE_SURFACE_POINTER;
	static constexpr const char*	create_output_colorspace_key						=	SDL_PROP_RENDERER_CREATE_OUTPUT_COLORSPACE_NUMBER;
	static constexpr const char*	create_present_vsync_key							=	SDL_PROP_RENDERER_CREATE_PRESENT_VSYNC_NUMBER;
	static constexpr const char*	create_gpu_device_key								=	SDL_PROP_RENDERER_CREATE_GPU_DEVICE_POINTER;
	static constexpr const char*	create_gpu_shaders_spirv_key						=	SDL_PROP_RENDERER_CREATE_GPU_SHADERS_SPIRV_BOOLEAN;
	static constexpr const char*	create_gpu_shaders_dxil_key							=	SDL_PROP_RENDERER_CREATE_GPU_SHADERS_DXIL_BOOLEAN;
	static constexpr const char*	create_gpu_shaders_msl_key							=	SDL_PROP_RENDERER_CREATE_GPU_SHADERS_MSL_BOOLEAN;
	static constexpr const char*	create_vulkan_instance_key							=	SDL_PROP_RENDERER_CREATE_VULKAN_INSTANCE_POINTER;
	static constexpr const char*	create_vulkan_surface_key							=	SDL_PROP_RENDERER_CREATE_VULKAN_SURFACE_NUMBER;
	static constexpr const char*	create_vulkan_physical_device_key					=	SDL_PROP_RENDERER_CREATE_VULKAN_PHYSICAL_DEVICE_POINTER;
	static constexpr const char*	create_vulkan_device_key							=	SDL_PROP_RENDERER_CREATE_VULKAN_DEVICE_POINTER;
	static constexpr const char*	create_vulkan_graphics_queue_family_index_key		=	SDL_PROP_RENDERER_CREATE_VULKAN_GRAPHICS_QUEUE_FAMILY_INDEX_NUMBER;
	static constexpr const char*	create_vulkan_present_queue_family_index_key		=	SDL_PROP_RENDERER_CREATE_VULKAN_PRESENT_QUEUE_FAMILY_INDEX_NUMBER;

	static constexpr const char*	name_key											=	SDL_PROP_RENDERER_NAME_STRING;
	static constexpr const char*	window_key											=	SDL_PROP_RENDERER_WINDOW_POINTER;
	static constexpr const char*	surface_key											=	SDL_PROP_RENDERER_SURFACE_POINTER;
	static constexpr const char*	vsync_key											=	SDL_PROP_RENDERER_VSYNC_NUMBER;
	static constexpr const char*	max_texture_size_key								=	SDL_PROP_RENDERER_MAX_TEXTURE_SIZE_NUMBER;
	static constexpr const char*	texture_formats_key									=	SDL_PROP_RENDERER_TEXTURE_FORMATS_POINTER;
	static constexpr const char*	texture_wrapping_key								=	SDL_PROP_RENDERER_TEXTURE_WRAPPING_BOOLEAN;
	static constexpr const char*	output_colorspace_key								=	SDL_PROP_RENDERER_OUTPUT_COLORSPACE_NUMBER;
	static constexpr const char*	hdr_enabled_key										=	SDL_PROP_RENDERER_HDR_ENABLED_BOOLEAN;
	static constexpr const char*	sdr_white_point_key									=	SDL_PROP_RENDERER_SDR_WHITE_POINT_FLOAT;
	static constexpr const char*	hdr_headroom_key									=	SDL_PROP_RENDERER_HDR_HEADROOM_FLOAT;
	static constexpr const char*	d3d9_device_key										=	SDL_PROP_RENDERER_D3D9_DEVICE_POINTER;
	static constexpr const char*	d3d11_device_key									=	SDL_PROP_RENDERER_D3D11_DEVICE_POINTER;
	static constexpr const char*	d3d11_swapchain_key									=	SDL_PROP_RENDERER_D3D11_SWAPCHAIN_POINTER;
	static constexpr const char*	d3d12_device_key									=	SDL_PROP_RENDERER_D3D12_DEVICE_POINTER;
	static constexpr const char*	d3d12_swapchain_key									=	SDL_PROP_RENDERER_D3D12_SWAPCHAIN_POINTER;
	static constexpr const char*	d3d12_command_queue_key								=	SDL_PROP_RENDERER_D3D12_COMMAND_QUEUE_POINTER;
	static constexpr const char*	vulkan_instance_key									=	SDL_PROP_RENDERER_VULKAN_INSTANCE_POINTER;
	static constexpr const char*	vulkan_surface_key									=	SDL_PROP_RENDERER_VULKAN_SURFACE_NUMBER;
	static constexpr const char*	vulkan_physical_device_key							=	SDL_PROP_RENDERER_VULKAN_PHYSICAL_DEVICE_POINTER;
	static constexpr const char*	vulkan_device_key									=	SDL_PROP_RENDERER_VULKAN_DEVICE_POINTER;
	static constexpr const char*	vulkan_graphics_queue_family_index_key				=	SDL_PROP_RENDERER_VULKAN_GRAPHICS_QUEUE_FAMILY_INDEX_NUMBER;
	static constexpr const char*	vulkan_present_queue_family_index_key				=	SDL_PROP_RENDERER_VULKAN_PRESENT_QUEUE_FAMILY_INDEX_NUMBER;
	static constexpr const char*	vulkan_swapchain_image_count_key					=	SDL_PROP_RENDERER_VULKAN_SWAPCHAIN_IMAGE_COUNT_NUMBER;
	static constexpr const char*	gpu_device_key										=	SDL_PROP_RENDERER_GPU_DEVICE_POINTER;

	static auto driver_count( ) noexcept -> int { return SDL_GetNumRenderDrivers( ); }

	static auto driver( const int index ) -> optional< string >
	{
		const auto* value = SDL_GetRenderDriver( index );
		return	value not_eq nullptr ? optional< string >{ value } : optional< string >{ };
	}

	static auto drivers( ) -> vector< string >
	{
		const auto count = driver_count( );
		vector< string > list;
		list.reserve( count > 0 ? count : 0 );
		for( int index = 0; index < count; ++index )
			if( const auto value = driver( index ) )
				list.push_back( *value );
		return	list;
	}

	explicit renderer( const ::sak::sdl3::window& target_window, const optional< string >& driver_name = { } )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateRenderer( target_window.id( ), driver_name ? driver_name->c_str( ) : nullptr );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_renderer = created;
		m_raii->m_owned = true;
	}

	explicit renderer( const ::sak::sdl3::surface& target_surface )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateSoftwareRenderer( target_surface.id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_renderer = created;
		m_raii->m_owned = true;
	}

	explicit renderer( const ::sak::sdl3::properties& creation_properties )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreateRendererWithProperties( creation_properties.id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_renderer = created;
		m_raii->m_owned = true;
	}

	static auto create_gpu( SDL_GPUDevice* device, const ::sak::sdl3::window* target_window = nullptr ) -> renderer
	{
		auto* created = SDL_CreateGPURenderer( device, target_window not_eq nullptr ? target_window->id( ) : nullptr );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		return	from_raw( created, true );
	}

	static auto create_window_and_renderer(
		const string& title
		,const geometry::size& size
		,const ::sak::sdl3::window::window_flags flags = { }
	) -> window_and_renderer;

	static auto from_window( const ::sak::sdl3::window& target_window ) noexcept -> optional< renderer >
	{
		auto* raw = SDL_GetRenderer( target_window.id( ) );
		return	raw not_eq nullptr ? optional< renderer >{ from_raw( raw, false ) } : optional< renderer >{ };
	}

	static auto from_texture( const texture& target_texture ) noexcept -> optional< renderer >
	{
		auto* raw = target_texture.renderer_raw( );
		return	raw not_eq nullptr ? optional< renderer >{ from_raw( raw, false ) } : optional< renderer >{ };
	}

	static auto from_raw( SDL_Renderer* raw, const bool owned = false ) noexcept -> renderer
	{
		auto instance = renderer{ uninitialized_tag{ } };
		instance.m_raii->m_renderer = raw;
		instance.m_raii->m_owned = owned;
		return	instance;
	}

	auto id( ) const noexcept -> SDL_Renderer* { return m_raii->m_renderer; }
	auto valid( ) const noexcept -> bool { return id( ) not_eq nullptr; }

	auto name( ) const -> string
	{
		const auto* value = SDL_GetRendererName( id( ) );
		return	value not_eq nullptr ? string{ value } : string{ };
	}

	auto window_handle( ) const noexcept -> optional< ::sak::sdl3::window >
	{
		auto* raw = SDL_GetRenderWindow( id( ) );
		return	raw not_eq nullptr ? optional< ::sak::sdl3::window >{ ::sak::sdl3::window::from_raw( raw, false ) } : optional< ::sak::sdl3::window >{ };
	}

	auto gpu_device( ) const noexcept -> SDL_GPUDevice* { return SDL_GetGPURendererDevice( id( ) ); }

	auto properties( ) const -> ::sak::sdl3::properties
	{
		const auto group_id = SDL_GetRendererProperties( id( ) );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	::sak::sdl3::properties::from_id( group_id, false );
	}

	auto create_texture(
		const pixel_format format
		,const texture_access access
		,const geometry::size& size
	) const -> texture
	{ return texture{ id( ), format, access, size }; }

	auto create_texture( const ::sak::sdl3::surface& source ) const -> texture
	{ return texture{ id( ), source }; }

	auto create_texture( const ::sak::sdl3::properties& creation_properties ) const -> texture
	{ return texture{ id( ), creation_properties }; }

	auto create_gpu_render_state( const SDL_GPURenderStateCreateInfo& create_info ) const -> gpu_render_state
	{ return gpu_render_state{ id( ), create_info }; }

	auto set_gpu_render_state( const gpu_render_state* state ) -> void
	{ ensure( SDL_SetGPURenderState( id( ), state not_eq nullptr ? state->id( ) : nullptr ), SDL_GetError( ) ); }

	auto output_size( ) const -> geometry::size
	{
		int output_width = 0;
		int output_height = 0;
		ensure( SDL_GetRenderOutputSize( id( ), &output_width, &output_height ), SDL_GetError( ) );
		return	{ output_width, output_height };
	}

	auto current_output_size( ) const -> geometry::size
	{
		int output_width = 0;
		int output_height = 0;
		ensure( SDL_GetCurrentRenderOutputSize( id( ), &output_width, &output_height ), SDL_GetError( ) );
		return	{ output_width, output_height };
	}

	auto safe_area( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetRenderSafeArea( id( ), &value ), SDL_GetError( ) );
		return	display::from_sdl_rect( value );
	}

	auto target( ) const noexcept -> optional< texture >
	{
		auto* raw = SDL_GetRenderTarget( id( ) );
		return	raw not_eq nullptr ? optional< texture >{ texture::from_raw( raw, false ) } : optional< texture >{ };
	}

	auto target( const texture* target_texture ) -> void
	{ ensure( SDL_SetRenderTarget( id( ), target_texture not_eq nullptr ? target_texture->id( ) : nullptr ), SDL_GetError( ) ); }

	auto logical_presentation( ) const -> logical_presentation_state
	{
		int logical_width = 0;
		int logical_height = 0;
		SDL_RendererLogicalPresentation mode = SDL_LOGICAL_PRESENTATION_DISABLED;
		ensure( SDL_GetRenderLogicalPresentation( id( ), &logical_width, &logical_height, &mode ), SDL_GetError( ) );
		return	{
			 .size	=	{ logical_width, logical_height }
			,.mode	=	static_cast< logical_presentation_mode >( mode )
		};
	}

	auto logical_presentation( const geometry::size& size, const logical_presentation_mode mode ) -> void
	{ ensure( SDL_SetRenderLogicalPresentation( id( ), width( size ), height( size ), static_cast< SDL_RendererLogicalPresentation >( mode ) ), SDL_GetError( ) ); }

	auto logical_presentation_rect( ) const -> geometry_float::rectangle
	{
		SDL_FRect value{ };
		ensure( SDL_GetRenderLogicalPresentationRect( id( ), &value ), SDL_GetError( ) );
		return	from_sdl_frect( value );
	}

	auto coordinates_from_window( const geometry_float::position& window_point ) const -> geometry_float::position
	{
		float render_left = 0.0f;
		float render_top = 0.0f;
		ensure( SDL_RenderCoordinatesFromWindow( id( ), geometry_float::left( window_point ), geometry_float::top( window_point ), &render_left, &render_top ), SDL_GetError( ) );
		return	{ render_left, render_top };
	}

	auto coordinates_to_window( const geometry_float::position& render_point ) const -> geometry_float::position
	{
		float window_left = 0.0f;
		float window_top = 0.0f;
		ensure( SDL_RenderCoordinatesToWindow( id( ), geometry_float::left( render_point ), geometry_float::top( render_point ), &window_left, &window_top ), SDL_GetError( ) );
		return	{ window_left, window_top };
	}

	auto convert_event_coordinates( SDL_Event& event ) const -> void
	{ ensure( SDL_ConvertEventToRenderCoordinates( id( ), &event ), SDL_GetError( ) ); }

	auto viewport( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetRenderViewport( id( ), &value ), SDL_GetError( ) );
		return	display::from_sdl_rect( value );
	}

	auto viewport( const optional< geometry::rectangle >& area ) -> void
	{
		const auto raw = to_optional_rect( area );
		ensure( SDL_SetRenderViewport( id( ), raw ? &*raw : nullptr ), SDL_GetError( ) );
	}

	auto viewport_set( ) const noexcept -> bool { return SDL_RenderViewportSet( id( ) ); }

	auto clip_rect( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetRenderClipRect( id( ), &value ), SDL_GetError( ) );
		return	display::from_sdl_rect( value );
	}

	auto clip_rect( const optional< geometry::rectangle >& area ) -> void
	{
		const auto raw = to_optional_rect( area );
		ensure( SDL_SetRenderClipRect( id( ), raw ? &*raw : nullptr ), SDL_GetError( ) );
	}

	auto clip_enabled( ) const noexcept -> bool { return SDL_RenderClipEnabled( id( ) ); }

	auto scale( ) const -> geometry_float::size
	{
		float scale_width = 1.0f;
		float scale_height = 1.0f;
		ensure( SDL_GetRenderScale( id( ), &scale_width, &scale_height ), SDL_GetError( ) );
		return	{ scale_width, scale_height };
	}

	auto scale( const geometry_float::size& factor ) -> void
	{ ensure( SDL_SetRenderScale( id( ), geometry_float::width( factor ), geometry_float::height( factor ) ), SDL_GetError( ) ); }

	auto draw_color( ) const -> color
	{
		color result{ };
		ensure( SDL_GetRenderDrawColor( id( ), &result.red, &result.green, &result.blue, &result.alpha ), SDL_GetError( ) );
		return	result;
	}

	auto draw_color( const color value ) -> void
	{ ensure( SDL_SetRenderDrawColor( id( ), value.red, value.green, value.blue, value.alpha ), SDL_GetError( ) ); }

	auto draw_color_float( ) const -> floating_color
	{
		floating_color result{ };
		ensure( SDL_GetRenderDrawColorFloat( id( ), &result.red, &result.green, &result.blue, &result.alpha ), SDL_GetError( ) );
		return	result;
	}

	auto draw_color_float( const floating_color value ) -> void
	{ ensure( SDL_SetRenderDrawColorFloat( id( ), value.red, value.green, value.blue, value.alpha ), SDL_GetError( ) ); }

	auto color_scale( ) const -> float
	{
		float value = 1.0f;
		ensure( SDL_GetRenderColorScale( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto color_scale( const float value ) -> void
	{ ensure( SDL_SetRenderColorScale( id( ), value ), SDL_GetError( ) ); }

	auto draw_blend( ) const -> blend_mode
	{
		SDL_BlendMode mode = SDL_BLENDMODE_NONE;
		ensure( SDL_GetRenderDrawBlendMode( id( ), &mode ), SDL_GetError( ) );
		return	static_cast< blend_mode >( mode );
	}

	auto draw_blend( const blend_mode mode ) -> void
	{ ensure( SDL_SetRenderDrawBlendMode( id( ), static_cast< SDL_BlendMode >( mode ) ), SDL_GetError( ) ); }

	auto address_mode( ) const -> texture_address_state
	{
		SDL_TextureAddressMode horizontal_mode = SDL_TEXTURE_ADDRESS_INVALID;
		SDL_TextureAddressMode vertical_mode = SDL_TEXTURE_ADDRESS_INVALID;
		ensure( SDL_GetRenderTextureAddressMode( id( ), &horizontal_mode, &vertical_mode ), SDL_GetError( ) );
		return	{
			 .horizontal	=	static_cast< texture_address_mode >( horizontal_mode )
			,.vertical		=	static_cast< texture_address_mode >( vertical_mode )
		};
	}

	auto address_mode( const texture_address_state modes ) -> void
	{
		ensure(
			SDL_SetRenderTextureAddressMode(
				id( )
				,static_cast< SDL_TextureAddressMode >( modes.horizontal )
				,static_cast< SDL_TextureAddressMode >( modes.vertical )
			)
			,SDL_GetError( )
		);
	}

	auto default_texture_scale_mode( ) const -> scale_mode
	{
		SDL_ScaleMode mode = SDL_SCALEMODE_INVALID;
		ensure( SDL_GetDefaultTextureScaleMode( id( ), &mode ), SDL_GetError( ) );
		return	static_cast< scale_mode >( mode );
	}

	auto default_texture_scale_mode( const scale_mode mode ) -> void
	{ ensure( SDL_SetDefaultTextureScaleMode( id( ), static_cast< SDL_ScaleMode >( mode ) ), SDL_GetError( ) ); }

	auto vsync( ) const -> int
	{
		int value = 0;
		ensure( SDL_GetRenderVSync( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto vsync( const int value ) -> void
	{ ensure( SDL_SetRenderVSync( id( ), value ), SDL_GetError( ) ); }

	auto clear( ) -> void { ensure( SDL_RenderClear( id( ) ), SDL_GetError( ) ); }
	auto present( ) -> void { ensure( SDL_RenderPresent( id( ) ), SDL_GetError( ) ); }
	auto flush( ) -> void { ensure( SDL_FlushRenderer( id( ) ), SDL_GetError( ) ); }

	auto draw_point( const geometry_float::position& point ) -> void
	{ ensure( SDL_RenderPoint( id( ), geometry_float::left( point ), geometry_float::top( point ) ), SDL_GetError( ) ); }

	auto draw_points( const span< const geometry_float::position > points ) -> void
	{
		const auto native = to_sdl_fpoints( points );
		ensure( SDL_RenderPoints( id( ), native.data( ), native.size( ) ), SDL_GetError( ) );
	}

	auto draw_line( const geometry_float::position& start, const geometry_float::position& end ) -> void
	{
		ensure(
			SDL_RenderLine(
				id( )
				,geometry_float::left( start )
				,geometry_float::top( start )
				,geometry_float::left( end )
				,geometry_float::top( end )
			)
			,SDL_GetError( )
		);
	}

	auto draw_lines( const span< const geometry_float::position > points ) -> void
	{
		const auto native = to_sdl_fpoints( points );
		ensure( SDL_RenderLines( id( ), native.data( ), native.size( ) ), SDL_GetError( ) );
	}

	auto draw_rect( const optional< geometry_float::rectangle >& area = { } ) -> void
	{
		const auto raw = to_optional_frect( area );
		ensure( SDL_RenderRect( id( ), raw ? &*raw : nullptr ), SDL_GetError( ) );
	}

	auto draw_rects( const span< const geometry_float::rectangle > areas ) -> void
	{
		const auto native = to_sdl_frects( areas );
		ensure( SDL_RenderRects( id( ), native.data( ), native.size( ) ), SDL_GetError( ) );
	}

	auto fill_rect( const optional< geometry_float::rectangle >& area = { } ) -> void
	{
		const auto raw = to_optional_frect( area );
		ensure( SDL_RenderFillRect( id( ), raw ? &*raw : nullptr ), SDL_GetError( ) );
	}

	auto fill_rects( const span< const geometry_float::rectangle > areas ) -> void
	{
		const auto native = to_sdl_frects( areas );
		ensure( SDL_RenderFillRects( id( ), native.data( ), native.size( ) ), SDL_GetError( ) );
	}

	auto draw_texture(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect = { }
		,const optional< geometry_float::rectangle >& destination_rect = { }
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_destination = to_optional_frect( destination_rect );
		ensure(
			SDL_RenderTexture(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,raw_destination ? &*raw_destination : nullptr
			)
			,SDL_GetError( )
		);
	}

	auto draw_texture_rotated(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect
		,const optional< geometry_float::rectangle >& destination_rect
		,const double angle
		,const optional< geometry_float::position >& center = { }
		,const surface::flip_mode flip = surface::flip_mode::none
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_destination = to_optional_frect( destination_rect );
		const auto raw_center = to_optional_fpoint( center );
		ensure(
			SDL_RenderTextureRotated(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,raw_destination ? &*raw_destination : nullptr
				,angle
				,raw_center ? &*raw_center : nullptr
				,static_cast< SDL_FlipMode >( flip )
			)
			,SDL_GetError( )
		);
	}

	auto draw_texture_affine(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect
		,const optional< geometry_float::position >& origin
		,const optional< geometry_float::position >& right
		,const optional< geometry_float::position >& down
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_origin = to_optional_fpoint( origin );
		const auto raw_right = to_optional_fpoint( right );
		const auto raw_down = to_optional_fpoint( down );
		ensure(
			SDL_RenderTextureAffine(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,raw_origin ? &*raw_origin : nullptr
				,raw_right ? &*raw_right : nullptr
				,raw_down ? &*raw_down : nullptr
			)
			,SDL_GetError( )
		);
	}

	auto draw_texture_tiled(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect
		,const float tile_scale
		,const optional< geometry_float::rectangle >& destination_rect = { }
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_destination = to_optional_frect( destination_rect );
		ensure(
			SDL_RenderTextureTiled(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,tile_scale
				,raw_destination ? &*raw_destination : nullptr
			)
			,SDL_GetError( )
		);
	}

	auto draw_texture_9grid(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect
		,const float left_width
		,const float right_width
		,const float top_height
		,const float bottom_height
		,const float grid_scale
		,const optional< geometry_float::rectangle >& destination_rect = { }
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_destination = to_optional_frect( destination_rect );
		ensure(
			SDL_RenderTexture9Grid(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,left_width
				,right_width
				,top_height
				,bottom_height
				,grid_scale
				,raw_destination ? &*raw_destination : nullptr
			)
			,SDL_GetError( )
		);
	}

	auto draw_texture_9grid_tiled(
		const texture& source_texture
		,const optional< geometry_float::rectangle >& source_rect
		,const float left_width
		,const float right_width
		,const float top_height
		,const float bottom_height
		,const float grid_scale
		,const optional< geometry_float::rectangle >& destination_rect
		,const float tile_scale
	) -> void
	{
		const auto raw_source = to_optional_frect( source_rect );
		const auto raw_destination = to_optional_frect( destination_rect );
		ensure(
			SDL_RenderTexture9GridTiled(
				id( )
				,source_texture.id( )
				,raw_source ? &*raw_source : nullptr
				,left_width
				,right_width
				,top_height
				,bottom_height
				,grid_scale
				,raw_destination ? &*raw_destination : nullptr
				,tile_scale
			)
			,SDL_GetError( )
		);
	}

	auto draw_geometry(
		const texture* source_texture
		,const span< const vertex > vertices
		,const span< const int > indices = { }
	) -> void
	{
		vector< SDL_Vertex > native;
		native.reserve( vertices.size( ) );
		for( const auto& entry : vertices )
			native.push_back( entry.raw( ) );
		ensure(
			SDL_RenderGeometry(
				id( )
				,source_texture not_eq nullptr ? source_texture->id( ) : nullptr
				,native.data( )
				,native.size( )
				,indices.empty( ) ? nullptr : indices.data( )
				,indices.size( )
			)
			,SDL_GetError( )
		);
	}

	auto draw_geometry_raw(
		const texture* source_texture
		,const float* positions
		,const int position_stride
		,const SDL_FColor* colors
		,const int color_stride
		,const float* tex_coords
		,const int tex_coord_stride
		,const int vertex_count
		,const void* indices
		,const int index_count
		,const int index_size
	) -> void
	{
		ensure(
			SDL_RenderGeometryRaw(
				id( )
				,source_texture not_eq nullptr ? source_texture->id( ) : nullptr
				,positions
				,position_stride
				,colors
				,color_stride
				,tex_coords
				,tex_coord_stride
				,vertex_count
				,indices
				,index_count
				,index_size
			)
			,SDL_GetError( )
		);
	}

	auto read_pixels( const optional< geometry::rectangle >& area = { } ) const -> surface
	{
		const auto raw = to_optional_rect( area );
		auto* created = SDL_RenderReadPixels( id( ), raw ? &*raw : nullptr );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		return	surface::from_raw( created, true );
	}

	auto debug_text( const geometry_float::position& location, const string& text ) -> void
	{ ensure( SDL_RenderDebugText( id( ), geometry_float::left( location ), geometry_float::top( location ), text.c_str( ) ), SDL_GetError( ) ); }

	template< typename... t_args >
	auto debug_text_format( const geometry_float::position& location, const char* format_text, t_args... arguments ) -> void
	{ ensure( SDL_RenderDebugTextFormat( id( ), geometry_float::left( location ), geometry_float::top( location ), format_text, arguments... ), SDL_GetError( ) ); }

	auto metal_layer( ) const noexcept -> void* { return SDL_GetRenderMetalLayer( id( ) ); }
	auto metal_command_encoder( ) const noexcept -> void* { return SDL_GetRenderMetalCommandEncoder( id( ) ); }

	auto add_vulkan_semaphores(
		const uint32_t wait_stage_mask
		,const int64_t wait_semaphore
		,const int64_t signal_semaphore
	) -> void
	{ ensure( SDL_AddVulkanRenderSemaphores( id( ), wait_stage_mask, wait_semaphore, signal_semaphore ), SDL_GetError( ) ); }

	static constexpr auto to_sdl_frect( const geometry_float::rectangle& area ) noexcept -> SDL_FRect
	{
		const auto extent = area.size( );
		return	{
			 geometry_float::left( area.start )
			,geometry_float::top( area.start )
			,geometry_float::width( extent )
			,geometry_float::height( extent )
		};
	}

	static constexpr auto from_sdl_frect( const SDL_FRect& value ) noexcept -> geometry_float::rectangle
	{ return { { value.x, value.y }, { value.x + value.w, value.y + value.h } }; }

	static constexpr auto to_sdl_fpoint( const geometry_float::position& point ) noexcept -> SDL_FPoint
	{ return { geometry_float::left( point ), geometry_float::top( point ) }; }

private:
	struct uninitialized_tag { };

	explicit renderer( uninitialized_tag ) noexcept
		:m_raii( make_unique< raii_destructor >( ) )
	{ }

	static constexpr auto to_optional_rect( const optional< geometry::rectangle >& area ) noexcept -> optional< SDL_Rect >
	{
		return	area
			? optional< SDL_Rect >{ display::to_sdl_rect( *area ) }
			: optional< SDL_Rect >{ };
	}

	static constexpr auto to_optional_frect( const optional< geometry_float::rectangle >& area ) noexcept -> optional< SDL_FRect >
	{
		return	area
			? optional< SDL_FRect >{ to_sdl_frect( *area ) }
			: optional< SDL_FRect >{ };
	}

	static constexpr auto to_optional_fpoint( const optional< geometry_float::position >& point ) noexcept -> optional< SDL_FPoint >
	{
		return	point
			? optional< SDL_FPoint >{ to_sdl_fpoint( *point ) }
			: optional< SDL_FPoint >{ };
	}

	static auto to_sdl_fpoints( const span< const geometry_float::position > points ) -> vector< SDL_FPoint >
	{
		vector< SDL_FPoint > native;
		native.reserve( points.size( ) );
		for( const auto& entry : points )
			native.push_back( to_sdl_fpoint( entry ) );
		return	native;
	}

	static auto to_sdl_frects( const span< const geometry_float::rectangle > areas ) -> vector< SDL_FRect >
	{
		vector< SDL_FRect > native;
		native.reserve( areas.size( ) );
		for( const auto& entry : areas )
			native.push_back( to_sdl_frect( entry ) );
		return	native;
	}

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_renderer not_eq nullptr )
				SDL_DestroyRenderer( m_renderer );
		}

		SDL_Renderer*	m_renderer{ nullptr };
		bool			m_owned{ false };
	};

	unique_ptr< raii_destructor >	m_raii;
};


struct renderer::window_and_renderer
{
	::sak::sdl3::window	window;
	renderer			context;
};


inline auto renderer::create_window_and_renderer(
	const string& title
	,const geometry::size& size
	,const ::sak::sdl3::window::window_flags flags
) -> window_and_renderer
{
	SDL_Window* created_window = nullptr;
	SDL_Renderer* created_renderer = nullptr;
	ensure( SDL_CreateWindowAndRenderer( title.c_str( ), width( size ), height( size ), flags, &created_window, &created_renderer ), SDL_GetError( ) );
	return	{
		 .window	=	::sak::sdl3::window::from_raw( created_window, true )
		,.context	=	from_raw( created_renderer, true )
	};
}


} } 


#endif



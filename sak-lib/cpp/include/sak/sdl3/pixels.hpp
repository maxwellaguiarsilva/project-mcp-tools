//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_388181929
#define header_guard_388181929


#include <sak/sak.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


__using( ::std::
	,make_unique
	,optional
	,span
	,uint8_t
	,uint32_t
	,unique_ptr
	,vector
)


enum class pixel_type
{
	 unknown	=	SDL_PIXELTYPE_UNKNOWN
	,index1		=	SDL_PIXELTYPE_INDEX1
	,index2		=	SDL_PIXELTYPE_INDEX2
	,index4		=	SDL_PIXELTYPE_INDEX4
	,index8		=	SDL_PIXELTYPE_INDEX8
	,packed8	=	SDL_PIXELTYPE_PACKED8
	,packed16	=	SDL_PIXELTYPE_PACKED16
	,packed32	=	SDL_PIXELTYPE_PACKED32
	,array_u8	=	SDL_PIXELTYPE_ARRAYU8
	,array_u16	=	SDL_PIXELTYPE_ARRAYU16
	,array_u32	=	SDL_PIXELTYPE_ARRAYU32
	,array_f16	=	SDL_PIXELTYPE_ARRAYF16
	,array_f32	=	SDL_PIXELTYPE_ARRAYF32
};

enum class bitmap_order
{
	 none		=	SDL_BITMAPORDER_NONE
	,order_4321	=	SDL_BITMAPORDER_4321
	,order_1234	=	SDL_BITMAPORDER_1234
};

enum class packed_order
{
	 none	=	SDL_PACKEDORDER_NONE
	,xrgb	=	SDL_PACKEDORDER_XRGB
	,rgbx	=	SDL_PACKEDORDER_RGBX
	,argb	=	SDL_PACKEDORDER_ARGB
	,rgba	=	SDL_PACKEDORDER_RGBA
	,xbgr	=	SDL_PACKEDORDER_XBGR
	,bgrx	=	SDL_PACKEDORDER_BGRX
	,abgr	=	SDL_PACKEDORDER_ABGR
	,bgra	=	SDL_PACKEDORDER_BGRA
};

enum class array_order
{
	 none	=	SDL_ARRAYORDER_NONE
	,rgb	=	SDL_ARRAYORDER_RGB
	,rgba	=	SDL_ARRAYORDER_RGBA
	,argb	=	SDL_ARRAYORDER_ARGB
	,bgr	=	SDL_ARRAYORDER_BGR
	,bgra	=	SDL_ARRAYORDER_BGRA
	,abgr	=	SDL_ARRAYORDER_ABGR
};

enum class packed_layout
{
	 none			=	SDL_PACKEDLAYOUT_NONE
	,layout_332		=	SDL_PACKEDLAYOUT_332
	,layout_4444	=	SDL_PACKEDLAYOUT_4444
	,layout_1555	=	SDL_PACKEDLAYOUT_1555
	,layout_5551	=	SDL_PACKEDLAYOUT_5551
	,layout_565		=	SDL_PACKEDLAYOUT_565
	,layout_8888	=	SDL_PACKEDLAYOUT_8888
	,layout_2101010	=	SDL_PACKEDLAYOUT_2101010
	,layout_1010102	=	SDL_PACKEDLAYOUT_1010102
};

enum class pixel_format
{
	 unknown			=	SDL_PIXELFORMAT_UNKNOWN
	,index1_lsb			=	SDL_PIXELFORMAT_INDEX1LSB
	,index1_msb			=	SDL_PIXELFORMAT_INDEX1MSB
	,index2_lsb			=	SDL_PIXELFORMAT_INDEX2LSB
	,index2_msb			=	SDL_PIXELFORMAT_INDEX2MSB
	,index4_lsb			=	SDL_PIXELFORMAT_INDEX4LSB
	,index4_msb			=	SDL_PIXELFORMAT_INDEX4MSB
	,index8				=	SDL_PIXELFORMAT_INDEX8
	,rgb332				=	SDL_PIXELFORMAT_RGB332
	,xrgb4444			=	SDL_PIXELFORMAT_XRGB4444
	,xbgr4444			=	SDL_PIXELFORMAT_XBGR4444
	,xrgb1555			=	SDL_PIXELFORMAT_XRGB1555
	,xbgr1555			=	SDL_PIXELFORMAT_XBGR1555
	,argb4444			=	SDL_PIXELFORMAT_ARGB4444
	,rgba4444			=	SDL_PIXELFORMAT_RGBA4444
	,abgr4444			=	SDL_PIXELFORMAT_ABGR4444
	,bgra4444			=	SDL_PIXELFORMAT_BGRA4444
	,argb1555			=	SDL_PIXELFORMAT_ARGB1555
	,rgba5551			=	SDL_PIXELFORMAT_RGBA5551
	,abgr1555			=	SDL_PIXELFORMAT_ABGR1555
	,bgra5551			=	SDL_PIXELFORMAT_BGRA5551
	,rgb565				=	SDL_PIXELFORMAT_RGB565
	,bgr565				=	SDL_PIXELFORMAT_BGR565
	,rgb24				=	SDL_PIXELFORMAT_RGB24
	,bgr24				=	SDL_PIXELFORMAT_BGR24
	,xrgb8888			=	SDL_PIXELFORMAT_XRGB8888
	,rgbx8888			=	SDL_PIXELFORMAT_RGBX8888
	,xbgr8888			=	SDL_PIXELFORMAT_XBGR8888
	,bgrx8888			=	SDL_PIXELFORMAT_BGRX8888
	,argb8888			=	SDL_PIXELFORMAT_ARGB8888
	,rgba8888			=	SDL_PIXELFORMAT_RGBA8888
	,abgr8888			=	SDL_PIXELFORMAT_ABGR8888
	,bgra8888			=	SDL_PIXELFORMAT_BGRA8888
	,xrgb2101010		=	SDL_PIXELFORMAT_XRGB2101010
	,xbgr2101010		=	SDL_PIXELFORMAT_XBGR2101010
	,argb2101010		=	SDL_PIXELFORMAT_ARGB2101010
	,abgr2101010		=	SDL_PIXELFORMAT_ABGR2101010
	,rgb48				=	SDL_PIXELFORMAT_RGB48
	,bgr48				=	SDL_PIXELFORMAT_BGR48
	,rgba64				=	SDL_PIXELFORMAT_RGBA64
	,argb64				=	SDL_PIXELFORMAT_ARGB64
	,bgra64				=	SDL_PIXELFORMAT_BGRA64
	,abgr64				=	SDL_PIXELFORMAT_ABGR64
	,rgb48_float		=	SDL_PIXELFORMAT_RGB48_FLOAT
	,bgr48_float		=	SDL_PIXELFORMAT_BGR48_FLOAT
	,rgba64_float		=	SDL_PIXELFORMAT_RGBA64_FLOAT
	,argb64_float		=	SDL_PIXELFORMAT_ARGB64_FLOAT
	,bgra64_float		=	SDL_PIXELFORMAT_BGRA64_FLOAT
	,abgr64_float		=	SDL_PIXELFORMAT_ABGR64_FLOAT
	,rgb96_float		=	SDL_PIXELFORMAT_RGB96_FLOAT
	,bgr96_float		=	SDL_PIXELFORMAT_BGR96_FLOAT
	,rgba128_float		=	SDL_PIXELFORMAT_RGBA128_FLOAT
	,argb128_float		=	SDL_PIXELFORMAT_ARGB128_FLOAT
	,bgra128_float		=	SDL_PIXELFORMAT_BGRA128_FLOAT
	,abgr128_float		=	SDL_PIXELFORMAT_ABGR128_FLOAT
	,yv12				=	SDL_PIXELFORMAT_YV12
	,iyuv				=	SDL_PIXELFORMAT_IYUV
	,yuy2				=	SDL_PIXELFORMAT_YUY2
	,uyvy				=	SDL_PIXELFORMAT_UYVY
	,yvyu				=	SDL_PIXELFORMAT_YVYU
	,nv12				=	SDL_PIXELFORMAT_NV12
	,nv21				=	SDL_PIXELFORMAT_NV21
	,p010				=	SDL_PIXELFORMAT_P010
	,external_oes		=	SDL_PIXELFORMAT_EXTERNAL_OES
	,mjpg				=	SDL_PIXELFORMAT_MJPG
	,rgba32				=	SDL_PIXELFORMAT_RGBA32
	,argb32				=	SDL_PIXELFORMAT_ARGB32
	,bgra32				=	SDL_PIXELFORMAT_BGRA32
	,abgr32				=	SDL_PIXELFORMAT_ABGR32
	,rgbx32				=	SDL_PIXELFORMAT_RGBX32
	,xrgb32				=	SDL_PIXELFORMAT_XRGB32
	,bgrx32				=	SDL_PIXELFORMAT_BGRX32
	,xbgr32				=	SDL_PIXELFORMAT_XBGR32
};

enum class color_type
{
	 unknown	=	SDL_COLOR_TYPE_UNKNOWN
	,rgb		=	SDL_COLOR_TYPE_RGB
	,ycbcr		=	SDL_COLOR_TYPE_YCBCR
};

enum class color_range
{
	 unknown	=	SDL_COLOR_RANGE_UNKNOWN
	,limited	=	SDL_COLOR_RANGE_LIMITED
	,full		=	SDL_COLOR_RANGE_FULL
};

enum class color_primaries
{
	 unknown		=	SDL_COLOR_PRIMARIES_UNKNOWN
	,bt709			=	SDL_COLOR_PRIMARIES_BT709
	,unspecified	=	SDL_COLOR_PRIMARIES_UNSPECIFIED
	,bt470m			=	SDL_COLOR_PRIMARIES_BT470M
	,bt470bg		=	SDL_COLOR_PRIMARIES_BT470BG
	,bt601			=	SDL_COLOR_PRIMARIES_BT601
	,smpte240		=	SDL_COLOR_PRIMARIES_SMPTE240
	,generic_film	=	SDL_COLOR_PRIMARIES_GENERIC_FILM
	,bt2020			=	SDL_COLOR_PRIMARIES_BT2020
	,xyz			=	SDL_COLOR_PRIMARIES_XYZ
	,smpte431		=	SDL_COLOR_PRIMARIES_SMPTE431
	,smpte432		=	SDL_COLOR_PRIMARIES_SMPTE432
	,ebu3213		=	SDL_COLOR_PRIMARIES_EBU3213
	,custom			=	SDL_COLOR_PRIMARIES_CUSTOM
};

enum class transfer_characteristics
{
	 unknown		=	SDL_TRANSFER_CHARACTERISTICS_UNKNOWN
	,bt709			=	SDL_TRANSFER_CHARACTERISTICS_BT709
	,unspecified	=	SDL_TRANSFER_CHARACTERISTICS_UNSPECIFIED
	,gamma22		=	SDL_TRANSFER_CHARACTERISTICS_GAMMA22
	,gamma28		=	SDL_TRANSFER_CHARACTERISTICS_GAMMA28
	,bt601			=	SDL_TRANSFER_CHARACTERISTICS_BT601
	,smpte240		=	SDL_TRANSFER_CHARACTERISTICS_SMPTE240
	,linear			=	SDL_TRANSFER_CHARACTERISTICS_LINEAR
	,log100			=	SDL_TRANSFER_CHARACTERISTICS_LOG100
	,log100_sqrt10	=	SDL_TRANSFER_CHARACTERISTICS_LOG100_SQRT10
	,iec61966		=	SDL_TRANSFER_CHARACTERISTICS_IEC61966
	,bt1361			=	SDL_TRANSFER_CHARACTERISTICS_BT1361
	,srgb			=	SDL_TRANSFER_CHARACTERISTICS_SRGB
	,bt2020_10bit	=	SDL_TRANSFER_CHARACTERISTICS_BT2020_10BIT
	,bt2020_12bit	=	SDL_TRANSFER_CHARACTERISTICS_BT2020_12BIT
	,pq				=	SDL_TRANSFER_CHARACTERISTICS_PQ
	,smpte428		=	SDL_TRANSFER_CHARACTERISTICS_SMPTE428
	,hlg			=	SDL_TRANSFER_CHARACTERISTICS_HLG
	,custom			=	SDL_TRANSFER_CHARACTERISTICS_CUSTOM
};

enum class matrix_coefficients
{
	 identity			=	SDL_MATRIX_COEFFICIENTS_IDENTITY
	,bt709				=	SDL_MATRIX_COEFFICIENTS_BT709
	,unspecified		=	SDL_MATRIX_COEFFICIENTS_UNSPECIFIED
	,fcc				=	SDL_MATRIX_COEFFICIENTS_FCC
	,bt470bg			=	SDL_MATRIX_COEFFICIENTS_BT470BG
	,bt601				=	SDL_MATRIX_COEFFICIENTS_BT601
	,smpte240			=	SDL_MATRIX_COEFFICIENTS_SMPTE240
	,ycgco				=	SDL_MATRIX_COEFFICIENTS_YCGCO
	,bt2020_ncl			=	SDL_MATRIX_COEFFICIENTS_BT2020_NCL
	,bt2020_cl			=	SDL_MATRIX_COEFFICIENTS_BT2020_CL
	,smpte2085			=	SDL_MATRIX_COEFFICIENTS_SMPTE2085
	,chroma_derived_ncl	=	SDL_MATRIX_COEFFICIENTS_CHROMA_DERIVED_NCL
	,chroma_derived_cl	=	SDL_MATRIX_COEFFICIENTS_CHROMA_DERIVED_CL
	,ictcp				=	SDL_MATRIX_COEFFICIENTS_ICTCP
	,custom				=	SDL_MATRIX_COEFFICIENTS_CUSTOM
};

enum class chroma_location
{
	 none		=	SDL_CHROMA_LOCATION_NONE
	,left		=	SDL_CHROMA_LOCATION_LEFT
	,center		=	SDL_CHROMA_LOCATION_CENTER
	,top_left	=	SDL_CHROMA_LOCATION_TOPLEFT
};

enum class colorspace
{
	 unknown		=	SDL_COLORSPACE_UNKNOWN
	,srgb			=	SDL_COLORSPACE_SRGB
	,srgb_linear	=	SDL_COLORSPACE_SRGB_LINEAR
	,hdr10			=	SDL_COLORSPACE_HDR10
	,jpeg			=	SDL_COLORSPACE_JPEG
	,bt601_limited	=	SDL_COLORSPACE_BT601_LIMITED
	,bt601_full		=	SDL_COLORSPACE_BT601_FULL
	,bt709_limited	=	SDL_COLORSPACE_BT709_LIMITED
	,bt709_full		=	SDL_COLORSPACE_BT709_FULL
	,bt2020_limited	=	SDL_COLORSPACE_BT2020_LIMITED
	,bt2020_full	=	SDL_COLORSPACE_BT2020_FULL
	,rgb_default	=	SDL_COLORSPACE_RGB_DEFAULT
	,yuv_default	=	SDL_COLORSPACE_YUV_DEFAULT
};


struct vertex;


struct color
{
	uint8_t	red{ 0 };
	uint8_t	green{ 0 };
	uint8_t	blue{ 0 };
	uint8_t	alpha{ 255 };

private:
	friend struct ::sak::sdl3::vertex;

	constexpr auto raw( ) const noexcept -> SDL_Color { return { red, green, blue, alpha }; }
};

struct floating_color
{
	float	red{ 0.0f };
	float	green{ 0.0f };
	float	blue{ 0.0f };
	float	alpha{ 1.0f };

private:
	friend struct ::sak::sdl3::vertex;

	constexpr auto raw( ) const noexcept -> SDL_FColor { return { red, green, blue, alpha }; }
};

struct pixel_masks
{
	int			bits_per_pixel{ 0 };
	uint32_t	red{ 0 };
	uint32_t	green{ 0 };
	uint32_t	blue{ 0 };
	uint32_t	alpha{ 0 };
};


class pixels;
class surface;
class texture;


class palette final
{
public:
	explicit palette( const int count )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		auto* created = SDL_CreatePalette( count );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		m_raii->m_palette = created;
		m_raii->m_owned = true;
	}

	auto id( ) const noexcept -> SDL_Palette* { return m_raii->m_palette; }
	auto valid( ) const noexcept -> bool { return id( ) not_eq nullptr; }

	auto count( ) const noexcept -> int
	{
		const auto* raw = id( );
		return	raw not_eq nullptr ? raw->ncolors : 0;
	}

	auto colors( ) const -> vector< color >
	{
		const auto* raw = id( );
		vector< color > result;
		if( raw == nullptr or raw->colors == nullptr )
			return	result;
		result.reserve( static_cast< size_t >( raw->ncolors ) );
		for( int index = 0; index < raw->ncolors; ++index )
		{
			const auto& entry = raw->colors[ index ];
			result.push_back( { entry.r, entry.g, entry.b, entry.a } );
		}
		return	result;
	}

	auto colors( const span< const color > entries, const int first_color = 0 ) -> void
	{
		vector< SDL_Color > native;
		native.reserve( entries.size( ) );
		for( const auto& entry : entries )
			native.push_back( { entry.red, entry.green, entry.blue, entry.alpha } );
		ensure( SDL_SetPaletteColors( id( ), native.data( ), first_color, native.size( ) ), SDL_GetError( ) );
	}

private:
	friend class ::sak::sdl3::surface;
	friend class ::sak::sdl3::texture;

	struct uninitialized_tag { };

	explicit palette( uninitialized_tag ) noexcept
		:m_raii( make_unique< raii_destructor >( ) )
	{ }

	static auto from_raw( SDL_Palette* raw, const bool owned = false ) noexcept -> palette
	{
		auto instance = palette{ uninitialized_tag{ } };
		instance.m_raii->m_palette = raw;
		instance.m_raii->m_owned = owned;
		return	instance;
	}

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_palette not_eq nullptr )
				SDL_DestroyPalette( m_palette );
		}

		SDL_Palette*	m_palette{ nullptr };
		bool			m_owned{ false };
	};

	unique_ptr< raii_destructor >	m_raii;
};


class pixel_format_details final
{
public:
	pixel_format	format{ pixel_format::unknown };
	uint8_t			bits_per_pixel{ 0 };
	uint8_t			bytes_per_pixel{ 0 };
	uint32_t		red_mask{ 0 };
	uint32_t		green_mask{ 0 };
	uint32_t		blue_mask{ 0 };
	uint32_t		alpha_mask{ 0 };
	uint8_t			red_bits{ 0 };
	uint8_t			green_bits{ 0 };
	uint8_t			blue_bits{ 0 };
	uint8_t			alpha_bits{ 0 };
	uint8_t			red_shift{ 0 };
	uint8_t			green_shift{ 0 };
	uint8_t			blue_shift{ 0 };
	uint8_t			alpha_shift{ 0 };

private:
	friend class pixels;

	explicit pixel_format_details( const SDL_PixelFormatDetails* raw ) noexcept
		:format( static_cast< pixel_format >( raw->format ) )
		,bits_per_pixel( raw->bits_per_pixel )
		,bytes_per_pixel( raw->bytes_per_pixel )
		,red_mask( raw->Rmask )
		,green_mask( raw->Gmask )
		,blue_mask( raw->Bmask )
		,alpha_mask( raw->Amask )
		,red_bits( raw->Rbits )
		,green_bits( raw->Gbits )
		,blue_bits( raw->Bbits )
		,alpha_bits( raw->Abits )
		,red_shift( raw->Rshift )
		,green_shift( raw->Gshift )
		,blue_shift( raw->Bshift )
		,alpha_shift( raw->Ashift )
		,m_raw( raw )
	{ }

	const SDL_PixelFormatDetails*	m_raw{ nullptr };
};


class pixels
{
public:
	static auto format_name( const pixel_format format ) -> string
	{
		const auto* text = SDL_GetPixelFormatName( static_cast< SDL_PixelFormat >( format ) );
		return	text not_eq nullptr ? string{ text } : "";
	}

	static auto masks( const pixel_format format ) -> pixel_masks
	{
		pixel_masks result{ };
		ensure(
			SDL_GetMasksForPixelFormat(
				static_cast< SDL_PixelFormat >( format )
				,&result.bits_per_pixel
				,&result.red
				,&result.green
				,&result.blue
				,&result.alpha
			)
			,SDL_GetError( )
		);
		return	result;
	}

	static auto format_for( const pixel_masks& value ) noexcept -> pixel_format
	{
		return	static_cast< pixel_format >( SDL_GetPixelFormatForMasks(
			value.bits_per_pixel
			,value.red
			,value.green
			,value.blue
			,value.alpha
		) );
	}

	static auto details( const pixel_format format ) noexcept -> optional< pixel_format_details >
	{
		const auto* raw = SDL_GetPixelFormatDetails( static_cast< SDL_PixelFormat >( format ) );
		return	raw not_eq nullptr
			? optional< pixel_format_details >{ pixel_format_details{ raw } }
			: optional< pixel_format_details >{ };
	}

	static auto map_rgb(
		const pixel_format_details& format
		,const uint8_t red
		,const uint8_t green
		,const uint8_t blue
		,const palette* entries = nullptr
	) noexcept -> uint32_t
	{ return SDL_MapRGB( format.m_raw, entries not_eq nullptr ? entries->id( ) : nullptr, red, green, blue ); }

	static auto map_rgba(
		const pixel_format_details& format
		,const color value
		,const palette* entries = nullptr
	) noexcept -> uint32_t
	{ return SDL_MapRGBA( format.m_raw, entries not_eq nullptr ? entries->id( ) : nullptr, value.red, value.green, value.blue, value.alpha ); }

	static auto read_rgb(
		const uint32_t pixel_value
		,const pixel_format_details& format
		,const palette* entries = nullptr
	) noexcept -> color
	{
		color result{ };
		SDL_GetRGB( pixel_value, format.m_raw, entries not_eq nullptr ? entries->id( ) : nullptr, &result.red, &result.green, &result.blue );
		return	result;
	}

	static auto read_rgba(
		const uint32_t pixel_value
		,const pixel_format_details& format
		,const palette* entries = nullptr
	) noexcept -> color
	{
		color result{ };
		SDL_GetRGBA( pixel_value, format.m_raw, entries not_eq nullptr ? entries->id( ) : nullptr, &result.red, &result.green, &result.blue, &result.alpha );
		return	result;
	}
};


} } 


#endif



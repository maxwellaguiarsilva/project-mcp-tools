//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_362530233
#define header_guard_362530233


#include <sak/sak.hpp>
#include <SDL3/SDL.h>


namespace sak {
namespace sdl3 {


__using( ::std::, uint32_t )


enum class blend_mode : uint32_t
{
	 none					=	SDL_BLENDMODE_NONE
	,blend					=	SDL_BLENDMODE_BLEND
	,blend_premultiplied	=	SDL_BLENDMODE_BLEND_PREMULTIPLIED
	,add					=	SDL_BLENDMODE_ADD
	,add_premultiplied		=	SDL_BLENDMODE_ADD_PREMULTIPLIED
	,mod					=	SDL_BLENDMODE_MOD
	,mul					=	SDL_BLENDMODE_MUL
	,invalid				=	SDL_BLENDMODE_INVALID
};

enum class blend_operation
{
	 add				=	SDL_BLENDOPERATION_ADD
	,subtract			=	SDL_BLENDOPERATION_SUBTRACT
	,reverse_subtract	=	SDL_BLENDOPERATION_REV_SUBTRACT
	,minimum			=	SDL_BLENDOPERATION_MINIMUM
	,maximum			=	SDL_BLENDOPERATION_MAXIMUM
};

enum class blend_factor
{
	 zero						=	SDL_BLENDFACTOR_ZERO
	,one						=	SDL_BLENDFACTOR_ONE
	,source_color				=	SDL_BLENDFACTOR_SRC_COLOR
	,one_minus_source_color		=	SDL_BLENDFACTOR_ONE_MINUS_SRC_COLOR
	,source_alpha				=	SDL_BLENDFACTOR_SRC_ALPHA
	,one_minus_source_alpha		=	SDL_BLENDFACTOR_ONE_MINUS_SRC_ALPHA
	,destination_color			=	SDL_BLENDFACTOR_DST_COLOR
	,one_minus_destination_color	=	SDL_BLENDFACTOR_ONE_MINUS_DST_COLOR
	,destination_alpha			=	SDL_BLENDFACTOR_DST_ALPHA
	,one_minus_destination_alpha	=	SDL_BLENDFACTOR_ONE_MINUS_DST_ALPHA
};

enum class scale_mode
{
	 invalid	=	SDL_SCALEMODE_INVALID
	,nearest	=	SDL_SCALEMODE_NEAREST
	,linear		=	SDL_SCALEMODE_LINEAR
	,pixel_art	=	SDL_SCALEMODE_PIXELART
};


class blend_modes
{
public:
	static auto compose(
		const blend_factor source_color
		,const blend_factor destination_color
		,const blend_operation color_operation
		,const blend_factor source_alpha
		,const blend_factor destination_alpha
		,const blend_operation alpha_operation
	) noexcept -> blend_mode
	{
		return	static_cast< blend_mode >( SDL_ComposeCustomBlendMode(
			static_cast< SDL_BlendFactor >( source_color )
			,static_cast< SDL_BlendFactor >( destination_color )
			,static_cast< SDL_BlendOperation >( color_operation )
			,static_cast< SDL_BlendFactor >( source_alpha )
			,static_cast< SDL_BlendFactor >( destination_alpha )
			,static_cast< SDL_BlendOperation >( alpha_operation )
		) );
	}
};


} } 


#endif



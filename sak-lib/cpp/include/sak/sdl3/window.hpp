//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_631680322
#define header_guard_631680322


#include <sak/sdl3/display.hpp>


namespace sak {
namespace sdl3 {


__using( ::std::, function, make_unique, shared_ptr, unique_ptr )
__using( ::sak::pattern::, bitmask, dispatcher, listener_registry )


#define __631680322_window_geometry( a_name, a_sdl, a_type, a_first, a_second )		\
auto a_name( ) const noexcept -> geometry::a_type									\
{																					\
	int window_##a_first = 0, window_##a_second = 0;								\
	SDL_GetWindow##a_sdl( id( ), &window_##a_first, &window_##a_second );			\
	return	{ window_##a_first, window_##a_second };								\
}																					\
auto a_name( const geometry::a_type& a_value ) -> void { SDL_SetWindow##a_sdl( id( ), a_first( a_value ), a_second( a_value ) ); }


class window
{
public:
	using	geometry	=	::sak::g2i;
	__using_static( geometry::, width, height, left, top )

	enum class flag : SDL_WindowFlags
	{
		//	window state that can be both requested and reported
		 fullscreen				=	SDL_WINDOW_FULLSCREEN
		,hidden					=	SDL_WINDOW_HIDDEN
		,minimized				=	SDL_WINDOW_MINIMIZED
		,maximized				=	SDL_WINDOW_MAXIMIZED
		,occluded				=	SDL_WINDOW_OCCLUDED
		,borderless				=	SDL_WINDOW_BORDERLESS
		,resizable				=	SDL_WINDOW_RESIZABLE
		,always_on_top			=	SDL_WINDOW_ALWAYS_ON_TOP
		,transparent			=	SDL_WINDOW_TRANSPARENT
		,fill_document			=	SDL_WINDOW_FILL_DOCUMENT

		//	focus and modality
		,input_focus			=	SDL_WINDOW_INPUT_FOCUS
		,mouse_focus			=	SDL_WINDOW_MOUSE_FOCUS
		,not_focusable			=	SDL_WINDOW_NOT_FOCUSABLE
		,modal					=	SDL_WINDOW_MODAL
		,external				=	SDL_WINDOW_EXTERNAL

		//	pointer and keyboard capture
		,mouse_grabbed			=	SDL_WINDOW_MOUSE_GRABBED
		,keyboard_grabbed		=	SDL_WINDOW_KEYBOARD_GRABBED
		,mouse_capture			=	SDL_WINDOW_MOUSE_CAPTURE
		,mouse_relative_mode	=	SDL_WINDOW_MOUSE_RELATIVE_MODE

		//	system window roles
		,utility				=	SDL_WINDOW_UTILITY
		,tooltip				=	SDL_WINDOW_TOOLTIP
		,popup_menu				=	SDL_WINDOW_POPUP_MENU

		//	graphics api selected at creation
		,opengl					=	SDL_WINDOW_OPENGL
		,vulkan					=	SDL_WINDOW_VULKAN
		,metal					=	SDL_WINDOW_METAL

		//	pixel density
		,high_pixel_density		=	SDL_WINDOW_HIGH_PIXEL_DENSITY
	};

	using	window_flags	=	bitmask< flag >;

	enum class flash_operation
	{
		 cancel				=	SDL_FLASH_CANCEL
		,briefly			=	SDL_FLASH_BRIEFLY
		,until_focused		=	SDL_FLASH_UNTIL_FOCUSED
	};
	using	enum	flash_operation;

	enum class progress_state
	{
		 invalid			=	SDL_PROGRESS_STATE_INVALID
		,none				=	SDL_PROGRESS_STATE_NONE
		,indeterminate		=	SDL_PROGRESS_STATE_INDETERMINATE
		,normal				=	SDL_PROGRESS_STATE_NORMAL
		,paused				=	SDL_PROGRESS_STATE_PAUSED
		,error				=	SDL_PROGRESS_STATE_ERROR
	};

	enum class hit_test_result
	{
		 normal				=	SDL_HITTEST_NORMAL
		,draggable			=	SDL_HITTEST_DRAGGABLE
		,resize_top_left	=	SDL_HITTEST_RESIZE_TOPLEFT
		,resize_top			=	SDL_HITTEST_RESIZE_TOP
		,resize_top_right	=	SDL_HITTEST_RESIZE_TOPRIGHT
		,resize_right		=	SDL_HITTEST_RESIZE_RIGHT
		,resize_bottom_right	=	SDL_HITTEST_RESIZE_BOTTOMRIGHT
		,resize_bottom		=	SDL_HITTEST_RESIZE_BOTTOM
		,resize_bottom_left	=	SDL_HITTEST_RESIZE_BOTTOMLEFT
		,resize_left		=	SDL_HITTEST_RESIZE_LEFT
	};

	static constexpr float	window_display_ratio	=	0.8f;

	window( const string& title, const window_flags flags = window_flags{ } )
		: window( title, ::sak::sdl3::display{ }.size( ) * window_display_ratio, flags )
	{ }

	window( const string& title, const geometry::size& size, const window_flags flags = window_flags{ } )
		:m_raii( make_unique< raii_destructor >( ) )
	{
		id( SDL_CreateWindow( title.c_str( ), width( size ), height( size ), flags ) );

		m_display = ::sak::sdl3::display( SDL_GetDisplayForWindow( id( ) ) );

		SDL_SetPointerProperty( SDL_GetWindowProperties( id( ) ), "sak.sdl3.window", this );
	}

	class listener
	{
	public:
		using	registry	=	listener_registry< listener >;

		virtual ~listener( ) = default;

		virtual void resize( const geometry::size& ) { }
		virtual void pixel_resize( const geometry::size& ) { }
		virtual void move( const geometry::position& ) { }

		virtual void show( ) { }
		virtual void hide( ) { }
		virtual void minimize( ) { }
		virtual void maximize( ) { }
		virtual void restore( ) { }
		virtual void close_requested( ) { }

		virtual void focus_gained( ) { }
		virtual void focus_lost( ) { }

		virtual void key_down( const SDL_KeyboardEvent& ) { }
		virtual void key_up( const SDL_KeyboardEvent& ) { }
	};

	auto listeners( ) noexcept -> listener::registry& { return m_dispatcher; }

	auto dispatch( const SDL_WindowEvent& event ) -> void
	{
		switch( event.type )
		{
			case	SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED:
				m_dispatcher.dispatch< ^^listener::pixel_resize >( geometry::size{ event.data1, event.data2 } );
				break;
			case	SDL_EVENT_WINDOW_RESIZED:
				m_dispatcher.dispatch< ^^listener::resize >( geometry::size{ event.data1, event.data2 } );
				break;
			case	SDL_EVENT_WINDOW_MOVED:
				m_dispatcher.dispatch< ^^listener::move >( geometry::position{ event.data1, event.data2 } );
				break;

			case	SDL_EVENT_WINDOW_SHOWN:				m_dispatcher.dispatch< ^^listener::show >( );				break;
			case	SDL_EVENT_WINDOW_HIDDEN:			m_dispatcher.dispatch< ^^listener::hide >( );				break;
			case	SDL_EVENT_WINDOW_MINIMIZED:			m_dispatcher.dispatch< ^^listener::minimize >( );			break;
			case	SDL_EVENT_WINDOW_MAXIMIZED:			m_dispatcher.dispatch< ^^listener::maximize >( );			break;
			case	SDL_EVENT_WINDOW_RESTORED:			m_dispatcher.dispatch< ^^listener::restore >( );			break;
			case	SDL_EVENT_WINDOW_CLOSE_REQUESTED:	m_dispatcher.dispatch< ^^listener::close_requested >( );	break;
			case	SDL_EVENT_WINDOW_FOCUS_GAINED:		m_dispatcher.dispatch< ^^listener::focus_gained >( );		break;
			case	SDL_EVENT_WINDOW_FOCUS_LOST:		m_dispatcher.dispatch< ^^listener::focus_lost >( );			break;

			default:	break;
		}
	}

	auto dispatch( const SDL_KeyboardEvent& event ) -> void
	{
		switch( event.type )
		{
			case	SDL_EVENT_KEY_DOWN:	m_dispatcher.dispatch< ^^listener::key_down >( event );	break;
			case	SDL_EVENT_KEY_UP:	m_dispatcher.dispatch< ^^listener::key_up >( event );	break;

			default:	break;
		}
	}

	auto id( ) const noexcept -> SDL_Window* { return m_raii->m_id; }
	auto display( ) const noexcept -> const ::sak::sdl3::display& { return m_display; }
	auto swap( ) const noexcept -> void { SDL_GL_SwapWindow( id( ) ); }
	auto title( ) const -> string { return SDL_GetWindowTitle( id( ) ); }
	auto title( const string& title ) -> void { SDL_SetWindowTitle( id( ), title.c_str( ) ); }

	auto pixel_size( ) const noexcept -> geometry::size
	{
		int window_width = 0, window_height = 0;
		SDL_GetWindowSizeInPixels( id( ), &window_width, &window_height );
		return	{ window_width, window_height };
	}

	__use_macro( __631680322_window_geometry
		,(	size			,Size			,size		,width	,height	)
		,(	minimum_size	,MinimumSize	,size		,width	,height	)
		,(	maximum_size	,MaximumSize	,size		,width	,height	)
		,(	position		,Position		,position	,left	,top	)
	)

	auto show( ) -> void { SDL_ShowWindow( id( ) ); }
	auto hide( ) -> void { SDL_HideWindow( id( ) ); }
	auto raise( ) -> void { SDL_RaiseWindow( id( ) ); }
	auto maximize( ) -> void { SDL_MaximizeWindow( id( ) ); }
	auto minimize( ) -> void { SDL_MinimizeWindow( id( ) ); }
	auto restore( ) -> void { SDL_RestoreWindow( id( ) ); }
	auto fullscreen( ) const noexcept -> bool { return ( SDL_GetWindowFlags( id( ) ) & SDL_WINDOW_FULLSCREEN ) not_eq 0; }
	auto fullscreen( const bool is_fullscreen ) -> void { SDL_SetWindowFullscreen( id( ), is_fullscreen ); }
	auto toggle_fullscreen( ) -> void { fullscreen( not fullscreen( ) ); }
	auto sync( ) -> void { SDL_SyncWindow( id( ) ); }
	auto flash( const flash_operation operation ) -> void { SDL_FlashWindow( id( ), static_cast< SDL_FlashOperation >( operation ) ); }

	auto progress( ) const noexcept -> progress_state
	{ return static_cast< progress_state >( SDL_GetWindowProgressState( id( ) ) ); }
	auto progress( const progress_state state ) -> void
	{ SDL_SetWindowProgressState( id( ), static_cast< SDL_ProgressState >( state ) ); }

	auto progress_value( ) const noexcept -> float { return SDL_GetWindowProgressValue( id( ) ); }
	auto progress_value( const float value ) -> void { SDL_SetWindowProgressValue( id( ), value ); }

	auto hit_test( const function< hit_test_result( const geometry::position& ) >& callback ) -> void
	{
		m_hit_test = callback;
		SDL_SetWindowHitTest( id( ), m_hit_test ? hit_test_callback : nullptr, this );
	}

private:
	static auto SDLCALL hit_test_callback( SDL_Window*, const SDL_Point* area, void* data ) -> SDL_HitTestResult
	{
		auto& instance = *static_cast< window* >( data );
		if( area == nullptr or not instance.m_hit_test )
			return	SDL_HITTEST_NORMAL;
		return	static_cast< SDL_HitTestResult >( instance.m_hit_test( geometry::position{ area->x, area->y } ) );
	}

	auto id( SDL_Window* value ) noexcept -> void { m_raii->m_id = value; }

	struct raii_destructor
	{
		~raii_destructor( ) noexcept { SDL_DestroyWindow( m_id ); }

		SDL_Window*	m_id{ nullptr };
	};

	unique_ptr< raii_destructor >	m_raii;
	::sak::sdl3::display	m_display;
	dispatcher< listener >	m_dispatcher;
	function< hit_test_result( const geometry::position& ) >	m_hit_test;
};


#undef __631680322_window_geometry


} } 


#endif



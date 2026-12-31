//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_631680322
#define header_guard_631680322


#include <sak/sdl3/events.hpp>
#include <sak/sdl3/surface.hpp>


namespace sak {
namespace sdl3 {


__using( ::sak::, byte )
__using( ::sak::pattern::, bitmask, dispatcher, listener_registry )
__using( ::std::
	,function
	,make_shared
	,make_unique
	,optional
	,shared_ptr
	,span
	,uint64_t
	,unique_ptr
	,vector
)


#define __631680322_window_geometry( a_name, a_sdl, a_type, a_first, a_second )		\
auto a_name( ) const noexcept -> geometry::a_type									\
{																					\
	int window_##a_first = 0, window_##a_second = 0;								\
	SDL_GetWindow##a_sdl( id( ), &window_##a_first, &window_##a_second );			\
	return	{ window_##a_first, window_##a_second };								\
}																					\
auto a_name( const geometry::a_type& a_value ) -> void								\
{ ensure( SDL_SetWindow##a_sdl( id( ), a_first( a_value ), a_second( a_value ) ), SDL_GetError( ) ); }


class core;
class renderer;


class window
{
public:
	using	geometry	=	::sak::g2i;
	__using_static( geometry::, width, height, left, top )

	enum class flag : uint64_t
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

	struct border_sizes
	{
		int	top{ 0 };
		int	left{ 0 };
		int	bottom{ 0 };
		int	right{ 0 };
	};

	struct aspect_ratio
	{
		float	minimum{ 0.0f };
		float	maximum{ 0.0f };
	};

	static constexpr float	window_display_ratio	=	0.8f;
	static constexpr int	position_undefined		=	SDL_WINDOWPOS_UNDEFINED;
	static constexpr int	position_centered		=	SDL_WINDOWPOS_CENTERED;
	static constexpr int	vsync_disabled			=	SDL_WINDOW_SURFACE_VSYNC_DISABLED;
	static constexpr int	vsync_adaptive			=	SDL_WINDOW_SURFACE_VSYNC_ADAPTIVE;

	static constexpr auto position_undefined_for( const ::sak::sdl3::display& target_display ) noexcept -> int
	{ return SDL_WINDOWPOS_UNDEFINED_DISPLAY( target_display.id( ) ); }

	static constexpr auto position_centered_for( const ::sak::sdl3::display& target_display ) noexcept -> int
	{ return SDL_WINDOWPOS_CENTERED_DISPLAY( target_display.id( ) ); }

	static constexpr auto is_position_undefined( const int value ) noexcept -> bool
	{ return SDL_WINDOWPOS_ISUNDEFINED( value ); }

	static constexpr auto is_position_centered( const int value ) noexcept -> bool
	{ return SDL_WINDOWPOS_ISCENTERED( value ); }

	window( const string& title, const window_flags flags = window_flags{ } )
		: window( title, ::sak::sdl3::display{ }.size( ) * window_display_ratio, flags )
	{ }

	window( const string& title, const geometry::size& size, const window_flags flags = window_flags{ } )
		:m_state( make_shared< dispatch_state >( ) )
		,m_raii( make_unique< raii_destructor >( ) )
	{
		const auto created = SDL_CreateWindow( title.c_str( ), width( size ), height( size ), flags );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		bind_owned( created );
	}

	explicit window( const ::sak::sdl3::properties& creation_properties )
		:m_state( make_shared< dispatch_state >( ) )
		,m_raii( make_unique< raii_destructor >( ) )
	{
		const auto created = SDL_CreateWindowWithProperties( creation_properties.id( ) );
		ensure( created not_eq nullptr, SDL_GetError( ) );
		bind_owned( created );
	}

	static auto create_popup(
		const window& parent_window
		,const geometry::position& offset
		,const geometry::size& size
		,const window_flags flags
	) -> window
	{
		auto instance = window{ uninitialized_tag{ } };
		const auto created = SDL_CreatePopupWindow(
			parent_window.id( )
			,left( offset )
			,top( offset )
			,width( size )
			,height( size )
			,flags
		);
		ensure( created not_eq nullptr, SDL_GetError( ) );
		instance.bind_owned( created );
		return	instance;
	}

	static auto all( ) -> vector< window >
	{
		int count = 0;
		auto** raw = SDL_GetWindows( &count );
		ensure( raw not_eq nullptr, SDL_GetError( ) );
		unique_ptr< SDL_Window*, decltype( &SDL_free ) > guard( raw, &SDL_free );
		vector< window > list;
		list.reserve( count );
		for( auto* entry : span< SDL_Window* const >{ raw, static_cast< size_t >( count ) } )
			if( entry not_eq nullptr )
				list.push_back( from_raw( entry, false ) );
		return	list;
	}

	static auto grabbed( ) noexcept -> optional< window >
	{
		auto* raw = SDL_GetGrabbedWindow( );
		return	raw not_eq nullptr ? optional< window >{ from_raw( raw, false ) } : optional< window >{ };
	}

	static auto from_event( const event& source ) noexcept -> optional< window >
	{
		auto* raw = SDL_GetWindowFromEvent( &source.raw( ) );
		return	raw not_eq nullptr ? optional< window >{ from_raw( raw, false ) } : optional< window >{ };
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
		virtual void exposed( bool ) { }
		virtual void metal_view_resized( ) { }
		virtual void minimize( ) { }
		virtual void maximize( ) { }
		virtual void restore( ) { }
		virtual void occluded( ) { }
		virtual void enter_fullscreen( ) { }
		virtual void leave_fullscreen( ) { }
		virtual void close_requested( ) { }
		virtual void mouse_enter( ) { }
		virtual void mouse_leave( ) { }
		virtual void focus_gained( ) { }
		virtual void focus_lost( ) { }
		virtual void hit_test_triggered( ) { }
		virtual void icc_profile_changed( ) { }
		virtual void display_changed( const ::sak::sdl3::display& ) { }
		virtual void display_scale_changed( ) { }
		virtual void safe_area_changed( ) { }
		virtual void destroyed( ) { }
		virtual void hdr_state_changed( ) { }

		virtual void drop_begin( const drop_event& ) { }
		virtual void drop_file( const drop_event& ) { }
		virtual void drop_text( const drop_event& ) { }
		virtual void drop_position( const drop_event& ) { }
		virtual void drop_complete( const drop_event& ) { }

		virtual void render_targets_reset( const render_event& ) { }
		virtual void render_device_reset( const render_event& ) { }
		virtual void render_device_lost( const render_event& ) { }

		virtual void key_down( const SDL_KeyboardEvent& ) { }
		virtual void key_up( const SDL_KeyboardEvent& ) { }
	};

private:
	static auto make_drop_event( const SDL_DropEvent& raw ) -> drop_event
	{ return drop_event::from_sdl( raw ); }

	static auto make_render_event( const SDL_RenderEvent& raw ) noexcept -> render_event
	{ return render_event::from_sdl( raw ); }

	struct dispatch_state
	{
		::sak::sdl3::display	m_display;
		dispatcher< listener >	m_dispatcher;
		function< hit_test_result( const geometry::position& ) >	m_hit_test;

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
				case	SDL_EVENT_WINDOW_EXPOSED:
					m_dispatcher.dispatch< ^^listener::exposed >( event.data1 not_eq 0 );
					break;
				case	SDL_EVENT_WINDOW_DISPLAY_CHANGED:
					m_display = display_from_id( static_cast< SDL_DisplayID >( event.data1 ) );
					m_dispatcher.dispatch< ^^listener::display_changed >( m_display );
					break;

				case	SDL_EVENT_WINDOW_SHOWN:					m_dispatcher.dispatch< ^^listener::show >( );					break;
				case	SDL_EVENT_WINDOW_HIDDEN:				m_dispatcher.dispatch< ^^listener::hide >( );					break;
				case	SDL_EVENT_WINDOW_METAL_VIEW_RESIZED:	m_dispatcher.dispatch< ^^listener::metal_view_resized >( );		break;
				case	SDL_EVENT_WINDOW_MINIMIZED:				m_dispatcher.dispatch< ^^listener::minimize >( );				break;
				case	SDL_EVENT_WINDOW_MAXIMIZED:				m_dispatcher.dispatch< ^^listener::maximize >( );				break;
				case	SDL_EVENT_WINDOW_RESTORED:				m_dispatcher.dispatch< ^^listener::restore >( );				break;
				case	SDL_EVENT_WINDOW_OCCLUDED:				m_dispatcher.dispatch< ^^listener::occluded >( );				break;
				case	SDL_EVENT_WINDOW_ENTER_FULLSCREEN:		m_dispatcher.dispatch< ^^listener::enter_fullscreen >( );		break;
				case	SDL_EVENT_WINDOW_LEAVE_FULLSCREEN:		m_dispatcher.dispatch< ^^listener::leave_fullscreen >( );		break;
				case	SDL_EVENT_WINDOW_CLOSE_REQUESTED:		m_dispatcher.dispatch< ^^listener::close_requested >( );		break;
				case	SDL_EVENT_WINDOW_MOUSE_ENTER:			m_dispatcher.dispatch< ^^listener::mouse_enter >( );			break;
				case	SDL_EVENT_WINDOW_MOUSE_LEAVE:			m_dispatcher.dispatch< ^^listener::mouse_leave >( );			break;
				case	SDL_EVENT_WINDOW_FOCUS_GAINED:			m_dispatcher.dispatch< ^^listener::focus_gained >( );			break;
				case	SDL_EVENT_WINDOW_FOCUS_LOST:			m_dispatcher.dispatch< ^^listener::focus_lost >( );				break;
				case	SDL_EVENT_WINDOW_HIT_TEST:				m_dispatcher.dispatch< ^^listener::hit_test_triggered >( );		break;
				case	SDL_EVENT_WINDOW_ICCPROF_CHANGED:		m_dispatcher.dispatch< ^^listener::icc_profile_changed >( );	break;
				case	SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED:	m_dispatcher.dispatch< ^^listener::display_scale_changed >( );	break;
				case	SDL_EVENT_WINDOW_SAFE_AREA_CHANGED:		m_dispatcher.dispatch< ^^listener::safe_area_changed >( );		break;
				case	SDL_EVENT_WINDOW_DESTROYED:				m_dispatcher.dispatch< ^^listener::destroyed >( );				break;
				case	SDL_EVENT_WINDOW_HDR_STATE_CHANGED:		m_dispatcher.dispatch< ^^listener::hdr_state_changed >( );		break;

				default:	break;
			}
		}

		auto dispatch( const SDL_DropEvent& event ) -> void
		{
			const auto payload = make_drop_event( event );
			switch( event.type )
			{
				case	SDL_EVENT_DROP_BEGIN:		m_dispatcher.dispatch< ^^listener::drop_begin >( payload );		break;
				case	SDL_EVENT_DROP_FILE:		m_dispatcher.dispatch< ^^listener::drop_file >( payload );		break;
				case	SDL_EVENT_DROP_TEXT:		m_dispatcher.dispatch< ^^listener::drop_text >( payload );		break;
				case	SDL_EVENT_DROP_POSITION:	m_dispatcher.dispatch< ^^listener::drop_position >( payload );	break;
				case	SDL_EVENT_DROP_COMPLETE:	m_dispatcher.dispatch< ^^listener::drop_complete >( payload );	break;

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

		auto dispatch( const SDL_RenderEvent& event ) -> void
		{
			const auto payload = make_render_event( event );
			switch( event.type )
			{
				case	SDL_EVENT_RENDER_TARGETS_RESET:	m_dispatcher.dispatch< ^^listener::render_targets_reset >( payload );	break;
				case	SDL_EVENT_RENDER_DEVICE_RESET:	m_dispatcher.dispatch< ^^listener::render_device_reset >( payload );	break;
				case	SDL_EVENT_RENDER_DEVICE_LOST:	m_dispatcher.dispatch< ^^listener::render_device_lost >( payload );		break;

				default:	break;
			}
		}
	};
public:

	auto listeners( ) noexcept -> listener::registry& { return m_state->m_dispatcher; }

	auto id( ) const noexcept -> SDL_Window* { return m_raii->m_id; }
	auto valid( ) const noexcept -> bool { return m_raii->m_id not_eq nullptr; }
	auto operator == ( const window& other ) const noexcept -> bool { return id( ) == other.id( ); }
	auto display( ) const noexcept -> const ::sak::sdl3::display& { return m_state->m_display; }
	auto swap( ) const noexcept -> void { SDL_GL_SwapWindow( id( ) ); }

	auto properties( ) const -> ::sak::sdl3::properties
	{
		const auto group_id = SDL_GetWindowProperties( id( ) );
		ensure( group_id not_eq 0, SDL_GetError( ) );
		return	::sak::sdl3::properties::from_id( group_id, false );
	}

	auto flags( ) const noexcept -> window_flags
	{ return window_flags{ static_cast< flag >( SDL_GetWindowFlags( id( ) ) ) }; }

	auto title( ) const -> string { return SDL_GetWindowTitle( id( ) ); }
	auto title( const string& value ) -> void { ensure( SDL_SetWindowTitle( id( ), value.c_str( ) ), SDL_GetError( ) ); }

	auto icon( const ::sak::sdl3::surface& value ) -> void
	{ ensure( SDL_SetWindowIcon( id( ), value.id( ) ), SDL_GetError( ) ); }

	auto shape( const ::sak::sdl3::surface& value ) -> void
	{ ensure( SDL_SetWindowShape( id( ), value.id( ) ), SDL_GetError( ) ); }

	auto clear_shape( ) -> void
	{ ensure( SDL_SetWindowShape( id( ), nullptr ), SDL_GetError( ) ); }

	auto opacity( ) const noexcept -> float { return SDL_GetWindowOpacity( id( ) ); }
	auto opacity( const float value ) -> void { ensure( SDL_SetWindowOpacity( id( ), value ), SDL_GetError( ) ); }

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

	auto borders_size( ) const -> border_sizes
	{
		border_sizes result;
		ensure( SDL_GetWindowBordersSize( id( ), &result.top, &result.left, &result.bottom, &result.right ), SDL_GetError( ) );
		return	result;
	}

	auto aspect( ) const -> aspect_ratio
	{
		aspect_ratio result;
		ensure( SDL_GetWindowAspectRatio( id( ), &result.minimum, &result.maximum ), SDL_GetError( ) );
		return	result;
	}

	auto aspect( const aspect_ratio value ) -> void
	{ ensure( SDL_SetWindowAspectRatio( id( ), value.minimum, value.maximum ), SDL_GetError( ) ); }

	auto safe_area( ) const -> geometry::rectangle
	{
		SDL_Rect value{ };
		ensure( SDL_GetWindowSafeArea( id( ), &value ), SDL_GetError( ) );
		return	::sak::sdl3::display::from_sdl_rect( value );
	}

	auto pixel_density( ) const noexcept -> float { return SDL_GetWindowPixelDensity( id( ) ); }
	auto display_scale( ) const noexcept -> float { return SDL_GetWindowDisplayScale( id( ) ); }

	auto pixel_format( ) const noexcept -> ::sak::sdl3::pixel_format
	{ return static_cast< ::sak::sdl3::pixel_format >( SDL_GetWindowPixelFormat( id( ) ) ); }

	auto icc_profile( ) const -> vector< byte >
	{
		size_t byte_count = 0;
		auto* raw = SDL_GetWindowICCProfile( id( ), &byte_count );
		ensure( raw not_eq nullptr, SDL_GetError( ) );
		unique_ptr< void, decltype( &SDL_free ) > guard( raw, &SDL_free );
		const auto* bytes = static_cast< const byte* >( raw );
		return	vector< byte >{ bytes, bytes + byte_count };
	}

	auto show( ) -> void { ensure( SDL_ShowWindow( id( ) ), SDL_GetError( ) ); }
	auto hide( ) -> void { ensure( SDL_HideWindow( id( ) ), SDL_GetError( ) ); }
	auto raise( ) -> void { ensure( SDL_RaiseWindow( id( ) ), SDL_GetError( ) ); }
	auto maximize( ) -> void { ensure( SDL_MaximizeWindow( id( ) ), SDL_GetError( ) ); }
	auto minimize( ) -> void { ensure( SDL_MinimizeWindow( id( ) ), SDL_GetError( ) ); }
	auto restore( ) -> void { ensure( SDL_RestoreWindow( id( ) ), SDL_GetError( ) ); }
	auto sync( ) -> void { ensure( SDL_SyncWindow( id( ) ), SDL_GetError( ) ); }

	auto fullscreen( ) const noexcept -> bool { return ( SDL_GetWindowFlags( id( ) ) & SDL_WINDOW_FULLSCREEN ) not_eq 0; }
	auto fullscreen( const bool is_fullscreen ) -> void { ensure( SDL_SetWindowFullscreen( id( ), is_fullscreen ), SDL_GetError( ) ); }
	auto toggle_fullscreen( ) -> void { fullscreen( not fullscreen( ) ); }

	auto fullscreen_mode( ) const noexcept -> optional< display::mode >
	{
		const auto* raw = SDL_GetWindowFullscreenMode( id( ) );
		return	raw not_eq nullptr ? optional< display::mode >{ display::mode::from_sdl( *raw ) } : optional< display::mode >{ };
	}

	auto fullscreen_mode( const optional< display::mode >& value ) -> void
	{ ensure( SDL_SetWindowFullscreenMode( id( ), value ? &value->m_raw : nullptr ), SDL_GetError( ) ); }

	auto flash( const flash_operation operation ) -> void
	{ ensure( SDL_FlashWindow( id( ), static_cast< SDL_FlashOperation >( operation ) ), SDL_GetError( ) ); }

	auto focusable( const bool is_focusable ) -> void
	{ ensure( SDL_SetWindowFocusable( id( ), is_focusable ), SDL_GetError( ) ); }

	auto parent( ) const noexcept -> optional< window >
	{
		auto* raw = SDL_GetWindowParent( id( ) );
		return	raw not_eq nullptr ? optional< window >{ from_raw( raw, false ) } : optional< window >{ };
	}

	auto parent( const window* parent_window ) -> void
	{ ensure( SDL_SetWindowParent( id( ), parent_window not_eq nullptr ? parent_window->id( ) : nullptr ), SDL_GetError( ) ); }

	auto modal( const bool is_modal ) -> void
	{ ensure( SDL_SetWindowModal( id( ), is_modal ), SDL_GetError( ) ); }

	auto bordered( const bool is_bordered ) -> void
	{ ensure( SDL_SetWindowBordered( id( ), is_bordered ), SDL_GetError( ) ); }

	auto resizable( const bool is_resizable ) -> void
	{ ensure( SDL_SetWindowResizable( id( ), is_resizable ), SDL_GetError( ) ); }

	auto always_on_top( const bool on_top ) -> void
	{ ensure( SDL_SetWindowAlwaysOnTop( id( ), on_top ), SDL_GetError( ) ); }

	auto fill_document( const bool fill ) -> void
	{ ensure( SDL_SetWindowFillDocument( id( ), fill ), SDL_GetError( ) ); }

	auto keyboard_grab( ) const noexcept -> bool { return SDL_GetWindowKeyboardGrab( id( ) ); }
	auto keyboard_grab( const bool grabbed_state ) -> void
	{ ensure( SDL_SetWindowKeyboardGrab( id( ), grabbed_state ), SDL_GetError( ) ); }

	auto mouse_grab( ) const noexcept -> bool { return SDL_GetWindowMouseGrab( id( ) ); }
	auto mouse_grab( const bool grabbed_state ) -> void
	{ ensure( SDL_SetWindowMouseGrab( id( ), grabbed_state ), SDL_GetError( ) ); }

	auto mouse_rect( ) const noexcept -> optional< geometry::rectangle >
	{
		const auto* value = SDL_GetWindowMouseRect( id( ) );
		return	value not_eq nullptr
			? optional< geometry::rectangle >{ ::sak::sdl3::display::from_sdl_rect( *value ) }
			: optional< geometry::rectangle >{ };
	}

	auto mouse_rect( const optional< geometry::rectangle >& area ) -> void
	{
		if( not area )
		{
			ensure( SDL_SetWindowMouseRect( id( ), nullptr ), SDL_GetError( ) );
			return;
		}
		const auto value = ::sak::sdl3::display::to_sdl_rect( *area );
		ensure( SDL_SetWindowMouseRect( id( ), &value ), SDL_GetError( ) );
	}

	auto show_system_menu( const geometry::position& location ) -> void
	{ ensure( SDL_ShowWindowSystemMenu( id( ), left( location ), top( location ) ), SDL_GetError( ) ); }

	auto has_surface( ) const noexcept -> bool { return SDL_WindowHasSurface( id( ) ); }

	auto surface( ) -> ::sak::sdl3::surface
	{
		auto* raw = SDL_GetWindowSurface( id( ) );
		ensure( raw not_eq nullptr, SDL_GetError( ) );
		return	::sak::sdl3::surface::from_raw( raw, false );
	}

	auto surface_vsync( ) const -> int
	{
		int value = 0;
		ensure( SDL_GetWindowSurfaceVSync( id( ), &value ), SDL_GetError( ) );
		return	value;
	}

	auto surface_vsync( const int value ) -> void
	{ ensure( SDL_SetWindowSurfaceVSync( id( ), value ), SDL_GetError( ) ); }

	auto update_surface( ) -> void
	{ ensure( SDL_UpdateWindowSurface( id( ) ), SDL_GetError( ) ); }

	auto update_surface_rects( const span< const geometry::rectangle > areas ) -> void
	{
		vector< SDL_Rect > native;
		native.reserve( areas.size( ) );
		for( const auto& area : areas )
			native.push_back( ::sak::sdl3::display::to_sdl_rect( area ) );
		ensure( SDL_UpdateWindowSurfaceRects( id( ), native.data( ), native.size( ) ), SDL_GetError( ) );
	}

	auto destroy_surface( ) -> void
	{ ensure( SDL_DestroyWindowSurface( id( ) ), SDL_GetError( ) ); }

	auto progress( ) const noexcept -> progress_state
	{ return static_cast< progress_state >( SDL_GetWindowProgressState( id( ) ) ); }
	auto progress( const progress_state state ) -> void
	{ ensure( SDL_SetWindowProgressState( id( ), static_cast< SDL_ProgressState >( state ) ), SDL_GetError( ) ); }

	auto progress_value( ) const noexcept -> float { return SDL_GetWindowProgressValue( id( ) ); }
	auto progress_value( const float value ) -> void
	{ ensure( SDL_SetWindowProgressValue( id( ), value ), SDL_GetError( ) ); }

	auto hit_test( const function< hit_test_result( const geometry::position& ) >& callback ) -> void
	{
		m_state->m_hit_test = callback;
		SDL_SetWindowHitTest( id( ), m_state->m_hit_test ? hit_test_callback : nullptr, m_state.get( ) );
	}

private:
	friend class core;
	friend class renderer;

	static constexpr const char*	owner_property_key	=	"sak.sdl3.window";

	static auto display_from_id( const SDL_DisplayID display_id ) noexcept -> ::sak::sdl3::display
	{ return ::sak::sdl3::display::from_id( display_id ); }

	struct uninitialized_tag { };

	explicit window( uninitialized_tag ) noexcept
		:m_state( make_shared< dispatch_state >( ) )
		,m_raii( make_unique< raii_destructor >( ) )
	{ }

	static auto from_raw( SDL_Window* raw, const bool owned = false ) noexcept -> window
	{
		auto instance = window{ uninitialized_tag{ } };
		if( owned and raw not_eq nullptr )
			instance.bind_owned( raw );
		else
		{
			instance.m_raii->m_id = raw;
			instance.m_raii->m_owned = owned;
			if( raw not_eq nullptr )
				instance.m_state->m_display = ::sak::sdl3::display::for_window( instance );
		}
		return	instance;
	}

	auto bind_owned( SDL_Window* raw ) noexcept -> void
	{
		m_raii->m_id = raw;
		m_raii->m_owned = true;
		m_state->m_display = ::sak::sdl3::display::for_window( *this );
		SDL_SetPointerProperty( SDL_GetWindowProperties( raw ), owner_property_key, m_state.get( ) );
	}

	static auto SDLCALL hit_test_callback( SDL_Window*, const SDL_Point* area, void* data ) -> SDL_HitTestResult
	{
		auto& state = *static_cast< dispatch_state* >( data );
		return	( area == nullptr or not state.m_hit_test )
			? SDL_HITTEST_NORMAL
			: static_cast< SDL_HitTestResult >( state.m_hit_test( geometry::position{ area->x, area->y } ) );
	}

	struct raii_destructor
	{
		~raii_destructor( ) noexcept
		{
			if( m_owned and m_id not_eq nullptr )
				SDL_DestroyWindow( m_id );
		}

		SDL_Window*	m_id{ nullptr };
		bool		m_owned{ false };
	};

	shared_ptr< dispatch_state >	m_state;
	unique_ptr< raii_destructor >	m_raii;
};


#undef __631680322_window_geometry


inline auto display::for_window( const window& target_window ) noexcept -> display
{ return display::from_id( SDL_GetDisplayForWindow( target_window.id( ) ) ); }


} } 


#endif



//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_644817369
#define header_guard_644817369


#include <sak/sdl3/display.hpp>


namespace sak {
namespace sdl3 {


__using( ::std::
	,function
	,int32_t
	,make_unique
	,optional
	,pair
	,span
	,uint32_t
	,uint64_t
	,unique_ptr
	,vector
)


enum class event_type : uint32_t
{
	 first							=	SDL_EVENT_FIRST

	,quit							=	SDL_EVENT_QUIT
	,terminating					=	SDL_EVENT_TERMINATING
	,low_memory						=	SDL_EVENT_LOW_MEMORY
	,will_enter_background			=	SDL_EVENT_WILL_ENTER_BACKGROUND
	,did_enter_background			=	SDL_EVENT_DID_ENTER_BACKGROUND
	,will_enter_foreground			=	SDL_EVENT_WILL_ENTER_FOREGROUND
	,did_enter_foreground			=	SDL_EVENT_DID_ENTER_FOREGROUND
	,locale_changed					=	SDL_EVENT_LOCALE_CHANGED
	,system_theme_changed			=	SDL_EVENT_SYSTEM_THEME_CHANGED

	,display_orientation			=	SDL_EVENT_DISPLAY_ORIENTATION
	,display_added					=	SDL_EVENT_DISPLAY_ADDED
	,display_removed				=	SDL_EVENT_DISPLAY_REMOVED
	,display_moved					=	SDL_EVENT_DISPLAY_MOVED
	,display_desktop_mode_changed	=	SDL_EVENT_DISPLAY_DESKTOP_MODE_CHANGED
	,display_current_mode_changed	=	SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED
	,display_content_scale_changed	=	SDL_EVENT_DISPLAY_CONTENT_SCALE_CHANGED
	,display_usable_bounds_changed	=	SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED
	,display_first					=	SDL_EVENT_DISPLAY_FIRST
	,display_last					=	SDL_EVENT_DISPLAY_LAST

	,window_shown					=	SDL_EVENT_WINDOW_SHOWN
	,window_hidden					=	SDL_EVENT_WINDOW_HIDDEN
	,window_exposed					=	SDL_EVENT_WINDOW_EXPOSED
	,window_moved					=	SDL_EVENT_WINDOW_MOVED
	,window_resized					=	SDL_EVENT_WINDOW_RESIZED
	,window_pixel_size_changed		=	SDL_EVENT_WINDOW_PIXEL_SIZE_CHANGED
	,window_metal_view_resized		=	SDL_EVENT_WINDOW_METAL_VIEW_RESIZED
	,window_minimized				=	SDL_EVENT_WINDOW_MINIMIZED
	,window_maximized				=	SDL_EVENT_WINDOW_MAXIMIZED
	,window_restored				=	SDL_EVENT_WINDOW_RESTORED
	,window_mouse_enter				=	SDL_EVENT_WINDOW_MOUSE_ENTER
	,window_mouse_leave				=	SDL_EVENT_WINDOW_MOUSE_LEAVE
	,window_focus_gained			=	SDL_EVENT_WINDOW_FOCUS_GAINED
	,window_focus_lost				=	SDL_EVENT_WINDOW_FOCUS_LOST
	,window_close_requested			=	SDL_EVENT_WINDOW_CLOSE_REQUESTED
	,window_hit_test				=	SDL_EVENT_WINDOW_HIT_TEST
	,window_iccprof_changed			=	SDL_EVENT_WINDOW_ICCPROF_CHANGED
	,window_display_changed			=	SDL_EVENT_WINDOW_DISPLAY_CHANGED
	,window_display_scale_changed	=	SDL_EVENT_WINDOW_DISPLAY_SCALE_CHANGED
	,window_safe_area_changed		=	SDL_EVENT_WINDOW_SAFE_AREA_CHANGED
	,window_occluded				=	SDL_EVENT_WINDOW_OCCLUDED
	,window_enter_fullscreen		=	SDL_EVENT_WINDOW_ENTER_FULLSCREEN
	,window_leave_fullscreen		=	SDL_EVENT_WINDOW_LEAVE_FULLSCREEN
	,window_destroyed				=	SDL_EVENT_WINDOW_DESTROYED
	,window_hdr_state_changed		=	SDL_EVENT_WINDOW_HDR_STATE_CHANGED
	,window_first					=	SDL_EVENT_WINDOW_FIRST
	,window_last					=	SDL_EVENT_WINDOW_LAST

	,key_down						=	SDL_EVENT_KEY_DOWN
	,key_up							=	SDL_EVENT_KEY_UP
	,text_editing					=	SDL_EVENT_TEXT_EDITING
	,text_input						=	SDL_EVENT_TEXT_INPUT
	,keymap_changed					=	SDL_EVENT_KEYMAP_CHANGED
	,keyboard_added					=	SDL_EVENT_KEYBOARD_ADDED
	,keyboard_removed				=	SDL_EVENT_KEYBOARD_REMOVED
	,text_editing_candidates		=	SDL_EVENT_TEXT_EDITING_CANDIDATES
	,screen_keyboard_shown			=	SDL_EVENT_SCREEN_KEYBOARD_SHOWN
	,screen_keyboard_hidden			=	SDL_EVENT_SCREEN_KEYBOARD_HIDDEN

	,mouse_motion					=	SDL_EVENT_MOUSE_MOTION
	,mouse_button_down				=	SDL_EVENT_MOUSE_BUTTON_DOWN
	,mouse_button_up				=	SDL_EVENT_MOUSE_BUTTON_UP
	,mouse_wheel					=	SDL_EVENT_MOUSE_WHEEL
	,mouse_added					=	SDL_EVENT_MOUSE_ADDED
	,mouse_removed					=	SDL_EVENT_MOUSE_REMOVED

	,joystick_axis_motion			=	SDL_EVENT_JOYSTICK_AXIS_MOTION
	,joystick_ball_motion			=	SDL_EVENT_JOYSTICK_BALL_MOTION
	,joystick_hat_motion			=	SDL_EVENT_JOYSTICK_HAT_MOTION
	,joystick_button_down			=	SDL_EVENT_JOYSTICK_BUTTON_DOWN
	,joystick_button_up				=	SDL_EVENT_JOYSTICK_BUTTON_UP
	,joystick_added					=	SDL_EVENT_JOYSTICK_ADDED
	,joystick_removed				=	SDL_EVENT_JOYSTICK_REMOVED
	,joystick_battery_updated		=	SDL_EVENT_JOYSTICK_BATTERY_UPDATED
	,joystick_update_complete		=	SDL_EVENT_JOYSTICK_UPDATE_COMPLETE

	,gamepad_axis_motion			=	SDL_EVENT_GAMEPAD_AXIS_MOTION
	,gamepad_button_down			=	SDL_EVENT_GAMEPAD_BUTTON_DOWN
	,gamepad_button_up				=	SDL_EVENT_GAMEPAD_BUTTON_UP
	,gamepad_added					=	SDL_EVENT_GAMEPAD_ADDED
	,gamepad_removed				=	SDL_EVENT_GAMEPAD_REMOVED
	,gamepad_remapped				=	SDL_EVENT_GAMEPAD_REMAPPED
	,gamepad_touchpad_down			=	SDL_EVENT_GAMEPAD_TOUCHPAD_DOWN
	,gamepad_touchpad_motion		=	SDL_EVENT_GAMEPAD_TOUCHPAD_MOTION
	,gamepad_touchpad_up			=	SDL_EVENT_GAMEPAD_TOUCHPAD_UP
	,gamepad_sensor_update			=	SDL_EVENT_GAMEPAD_SENSOR_UPDATE
	,gamepad_update_complete		=	SDL_EVENT_GAMEPAD_UPDATE_COMPLETE
	,gamepad_steam_handle_updated	=	SDL_EVENT_GAMEPAD_STEAM_HANDLE_UPDATED

	,finger_down					=	SDL_EVENT_FINGER_DOWN
	,finger_up						=	SDL_EVENT_FINGER_UP
	,finger_motion					=	SDL_EVENT_FINGER_MOTION
	,finger_canceled				=	SDL_EVENT_FINGER_CANCELED
	,pinch_begin					=	SDL_EVENT_PINCH_BEGIN
	,pinch_update					=	SDL_EVENT_PINCH_UPDATE
	,pinch_end						=	SDL_EVENT_PINCH_END

	,clipboard_update				=	SDL_EVENT_CLIPBOARD_UPDATE

	,drop_file						=	SDL_EVENT_DROP_FILE
	,drop_text						=	SDL_EVENT_DROP_TEXT
	,drop_begin						=	SDL_EVENT_DROP_BEGIN
	,drop_complete					=	SDL_EVENT_DROP_COMPLETE
	,drop_position					=	SDL_EVENT_DROP_POSITION

	,audio_device_added				=	SDL_EVENT_AUDIO_DEVICE_ADDED
	,audio_device_removed			=	SDL_EVENT_AUDIO_DEVICE_REMOVED
	,audio_device_format_changed	=	SDL_EVENT_AUDIO_DEVICE_FORMAT_CHANGED

	,sensor_update					=	SDL_EVENT_SENSOR_UPDATE

	,pen_proximity_in				=	SDL_EVENT_PEN_PROXIMITY_IN
	,pen_proximity_out				=	SDL_EVENT_PEN_PROXIMITY_OUT
	,pen_down						=	SDL_EVENT_PEN_DOWN
	,pen_up							=	SDL_EVENT_PEN_UP
	,pen_button_down				=	SDL_EVENT_PEN_BUTTON_DOWN
	,pen_button_up					=	SDL_EVENT_PEN_BUTTON_UP
	,pen_motion						=	SDL_EVENT_PEN_MOTION
	,pen_axis						=	SDL_EVENT_PEN_AXIS

	,camera_device_added			=	SDL_EVENT_CAMERA_DEVICE_ADDED
	,camera_device_removed			=	SDL_EVENT_CAMERA_DEVICE_REMOVED
	,camera_device_approved			=	SDL_EVENT_CAMERA_DEVICE_APPROVED
	,camera_device_denied			=	SDL_EVENT_CAMERA_DEVICE_DENIED

	,render_targets_reset			=	SDL_EVENT_RENDER_TARGETS_RESET
	,render_device_reset			=	SDL_EVENT_RENDER_DEVICE_RESET
	,render_device_lost				=	SDL_EVENT_RENDER_DEVICE_LOST

	,private0						=	SDL_EVENT_PRIVATE0
	,private1						=	SDL_EVENT_PRIVATE1
	,private2						=	SDL_EVENT_PRIVATE2
	,private3						=	SDL_EVENT_PRIVATE3

	,poll_sentinel					=	SDL_EVENT_POLL_SENTINEL
	,user							=	SDL_EVENT_USER
	,last							=	SDL_EVENT_LAST
};


enum class event_action
{
	 add	=	SDL_ADDEVENT
	,peek	=	SDL_PEEKEVENT
	,get	=	SDL_GETEVENT
};


struct common_event
{
	using	enum	event_type;

	event_type	type{ first };
	uint64_t	timestamp{ 0 };
};


struct display_event
{
	using	enum	event_type;

	event_type				type{ display_first };
	uint64_t				timestamp{ 0 };
	::sak::sdl3::display	target{ };
	int32_t					data1{ 0 };
	int32_t					data2{ 0 };

private:
	friend class core;

	static auto from_sdl( const SDL_DisplayEvent& source ) noexcept -> display_event
	{
		display_event result{ };
		result.type			=	static_cast< event_type >( source.type );
		result.timestamp	=	source.timestamp;
		result.target		=	::sak::sdl3::display::from_id( source.displayID );
		result.data1		=	source.data1;
		result.data2		=	source.data2;
		return	result;
	}
};


struct window_event
{
	using	enum	event_type;

	event_type	type{ window_first };
	uint64_t	timestamp{ 0 };
	int32_t		data1{ 0 };
	int32_t		data2{ 0 };

private:
	friend class core;

	static auto from_sdl( const SDL_WindowEvent& source ) noexcept -> window_event
	{
		window_event result{ };
		result.type			=	static_cast< event_type >( source.type );
		result.timestamp	=	source.timestamp;
		result.data1		=	source.data1;
		result.data2		=	source.data2;
		return	result;
	}
};


struct drop_event
{
	using	enum	event_type;
	using	geometry	=	::sak::g2f;

	event_type			type{ drop_begin };
	uint64_t			timestamp{ 0 };
	geometry::position	position{ };
	optional< string >	source;
	optional< string >	data;

private:
	friend class core;
	friend class window;

	static auto from_sdl( const SDL_DropEvent& source_event ) -> drop_event
	{
		return	{
			 .type		=	static_cast< event_type >( source_event.type )
			,.timestamp	=	source_event.timestamp
			,.position	=	{ source_event.x, source_event.y }
			,.source	=	source_event.source not_eq nullptr ? optional< string >{ source_event.source } : optional< string >{ }
			,.data		=	source_event.data not_eq nullptr ? optional< string >{ source_event.data } : optional< string >{ }
		};
	}
};


struct render_event
{
	using	enum	event_type;

	event_type	type{ render_targets_reset };
	uint64_t	timestamp{ 0 };

private:
	friend class core;
	friend class window;

	static auto from_sdl( const SDL_RenderEvent& source ) noexcept -> render_event
	{
		return	{
			 .type		=	static_cast< event_type >( source.type )
			,.timestamp	=	source.timestamp
		};
	}
};


class event
{
public:
	event( ) noexcept = default;

	auto type( ) const noexcept -> event_type { return static_cast< event_type >( m_raw.type ); }
	auto timestamp( ) const noexcept -> uint64_t { return m_raw.common.timestamp; }

private:
	friend class core;
	friend class events;
	friend class renderer;
	friend class window;

	static auto from_raw( const SDL_Event& raw_value ) noexcept -> event
	{
		event result{ };
		result.m_raw = raw_value;
		return	result;
	}

	auto raw( ) noexcept -> SDL_Event& { return m_raw; }
	auto raw( ) const noexcept -> const SDL_Event& { return m_raw; }

	SDL_Event	m_raw{ };
};


class events
{
public:
	using	filter	=	function< bool( event& ) >;

	class watch final
	{
	public:
		explicit watch( filter handler )
			:m_raii( make_unique< raii_destructor >( ) )
		{
			auto state = make_unique< filter >( ::std::move( handler ) );
			ensure( SDL_AddEventWatch( trampoline, state.get( ) ), SDL_GetError( ) );
			m_raii->m_state = state.release( );
		}

	private:
		static auto SDLCALL trampoline( void* userdata, SDL_Event* raw_event ) -> bool
		{
			const auto& callback = *static_cast< const filter* >( userdata );
			if( not callback or raw_event == nullptr )
				return	true;
			auto wrapped = events::wrap_event( *raw_event );
			const bool result = callback( wrapped );
			*raw_event = events::raw_of( wrapped );
			return	result;
		}

		struct raii_destructor
		{
			~raii_destructor( ) noexcept
			{
				if( m_state not_eq nullptr )
				{
					SDL_RemoveEventWatch( trampoline, m_state );
					delete m_state;
				}
			}

			filter*	m_state{ nullptr };
		};

		unique_ptr< raii_destructor >	m_raii;
	};

	static auto pump( ) noexcept -> void { SDL_PumpEvents( ); }

	static auto poll( event& value ) noexcept -> bool { return SDL_PollEvent( &value.raw( ) ); }

	static auto poll( ) noexcept -> optional< event >
	{
		event value{ };
		return	SDL_PollEvent( &value.raw( ) ) ? optional< event >{ value } : optional< event >{ };
	}

	static auto wait( ) -> event
	{
		event value{ };
		ensure( SDL_WaitEvent( &value.raw( ) ), SDL_GetError( ) );
		return	value;
	}

	static auto wait_timeout( const int32_t timeout_ms ) noexcept -> optional< event >
	{
		event value{ };
		return	SDL_WaitEventTimeout( &value.raw( ), timeout_ms ) ? optional< event >{ value } : optional< event >{ };
	}

	static auto push( event& value ) -> bool { return SDL_PushEvent( &value.raw( ) ); }

	static auto peep(
		const span< event > buffer
		,const event_action action
		,const uint32_t min_type = SDL_EVENT_FIRST
		,const uint32_t max_type = SDL_EVENT_LAST
	) -> int
	{
		vector< SDL_Event > native( buffer.size( ) );
		const auto count = SDL_PeepEvents(
			native.data( )
			,native.size( )
			,static_cast< SDL_EventAction >( action )
			,min_type
			,max_type
		);
		ensure( count >= 0, SDL_GetError( ) );
		for( size_t index = 0; index < static_cast< size_t >( count ); ++index )
			buffer[ index ] = event::from_raw( native[ index ] );
		return	count;
	}

	static auto peep(
		const span< event > buffer
		,const event_action action
		,const event_type min_type
		,const event_type max_type
	) -> int
	{ return peep( buffer, action, static_cast< uint32_t >( min_type ), static_cast< uint32_t >( max_type ) ); }

	static auto has( const event_type type ) noexcept -> bool { return SDL_HasEvent( static_cast< uint32_t >( type ) ); }

	static auto has_range( const event_type min_type, const event_type max_type ) noexcept -> bool
	{ return SDL_HasEvents( static_cast< uint32_t >( min_type ), static_cast< uint32_t >( max_type ) ); }

	static auto flush( const event_type type ) noexcept -> void { SDL_FlushEvent( static_cast< uint32_t >( type ) ); }

	static auto flush_range( const event_type min_type, const event_type max_type ) noexcept -> void
	{ SDL_FlushEvents( static_cast< uint32_t >( min_type ), static_cast< uint32_t >( max_type ) ); }

	static auto enabled( const event_type type ) noexcept -> bool
	{ return SDL_EventEnabled( static_cast< uint32_t >( type ) ); }

	static auto enabled( const event_type type, const bool is_enabled ) noexcept -> void
	{ SDL_SetEventEnabled( static_cast< uint32_t >( type ), is_enabled ); }

	static auto set_filter( filter handler ) -> void
	{
		s_filter = ::std::move( handler );
		SDL_SetEventFilter( s_filter ? global_filter_trampoline : nullptr, nullptr );
	}

	static auto clear_filter( ) noexcept -> void
	{
		s_filter = nullptr;
		SDL_SetEventFilter( nullptr, nullptr );
	}

	static auto current_filter( ) noexcept -> optional< filter >
	{ return s_filter ? optional< filter >{ s_filter } : optional< filter >{ }; }

	static auto filter_now( const filter& handler ) -> void
	{
		if( not handler )
			return;
		SDL_FilterEvents( local_filter_trampoline, const_cast< filter* >( &handler ) );
	}

	static auto watch_event( filter handler ) -> watch { return watch{ ::std::move( handler ) }; }

	static auto register_events( const int count ) -> uint32_t
	{
		const auto base = SDL_RegisterEvents( count );
		ensure( base not_eq static_cast< uint32_t >( -1 ), SDL_GetError( ) );
		return	base;
	}

	static auto description( const event& value ) -> string
	{
		const auto& raw_value = value.raw( );
		const auto needed = SDL_GetEventDescription( &raw_value, nullptr, 0 );
		if( needed <= 0 )
			return	{ };
		string text( static_cast< size_t >( needed ), '\0' );
		SDL_GetEventDescription( &raw_value, text.data( ), needed + 1 );
		return	text;
	}

private:
	static auto wrap_event( const SDL_Event& raw_value ) noexcept -> event
	{ return event::from_raw( raw_value ); }

	static auto raw_of( event& value ) noexcept -> SDL_Event&
	{ return value.raw( ); }

	static auto SDLCALL global_filter_trampoline( void*, SDL_Event* raw_event ) -> bool
	{
		if( not s_filter or raw_event == nullptr )
			return	true;
		auto wrapped = wrap_event( *raw_event );
		const bool result = s_filter( wrapped );
		*raw_event = raw_of( wrapped );
		return	result;
	}

	static auto SDLCALL local_filter_trampoline( void* userdata, SDL_Event* raw_event ) -> bool
	{
		const auto& handler = *static_cast< const filter* >( userdata );
		if( raw_event == nullptr )
			return	true;
		auto wrapped = wrap_event( *raw_event );
		const bool result = handler( wrapped );
		*raw_event = raw_of( wrapped );
		return	result;
	}

	static inline filter	s_filter;
};


} } 


#endif



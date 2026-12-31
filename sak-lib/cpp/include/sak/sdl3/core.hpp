//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_498437518
#define header_guard_498437518


#include <sak/sdl3/window.hpp>


namespace sak {
namespace sdl3 {


__using( ::sak::math::, between )
__using( ::sak::pattern::, bitmask, dispatcher, listener_registry )
__using( ::std::
	,function
	,initializer_list
	,make_shared
	,make_unique
	,optional
	,same_as
	,shared_ptr
	,uint32_t
	,unique_ptr
	,vector
	,weak_ptr
)


class core
{
public:
	enum class flag : SDL_InitFlags
	{
		 audio		=	SDL_INIT_AUDIO
		,video		=	SDL_INIT_VIDEO
		,joystick	=	SDL_INIT_JOYSTICK
		,haptic		=	SDL_INIT_HAPTIC
		,gamepad	=	SDL_INIT_GAMEPAD
		,events		=	SDL_INIT_EVENTS
		,sensor		=	SDL_INIT_SENSOR
		,camera		=	SDL_INIT_CAMERA
	};
	using	enum	flag;

	using	init_flags	=	bitmask< flag >;

	enum class app_result
	{
		 continue_app	=	SDL_APP_CONTINUE
		,success		=	SDL_APP_SUCCESS
		,failure		=	SDL_APP_FAILURE
	};

	struct version_info
	{
		int	major{ 0 };
		int	minor{ 0 };
		int	micro{ 0 };
	};

	using	event_router	=	function< void( const event& ) >;

	static constexpr const char*	metadata_name_key		=	SDL_PROP_APP_METADATA_NAME_STRING;
	static constexpr const char*	metadata_version_key	=	SDL_PROP_APP_METADATA_VERSION_STRING;
	static constexpr const char*	metadata_identifier_key	=	SDL_PROP_APP_METADATA_IDENTIFIER_STRING;
	static constexpr const char*	metadata_creator_key	=	SDL_PROP_APP_METADATA_CREATOR_STRING;
	static constexpr const char*	metadata_copyright_key	=	SDL_PROP_APP_METADATA_COPYRIGHT_STRING;
	static constexpr const char*	metadata_url_key		=	SDL_PROP_APP_METADATA_URL_STRING;
	static constexpr const char*	metadata_type_key		=	SDL_PROP_APP_METADATA_TYPE_STRING;

	class listener
	{
	public:
		using	registry	=	listener_registry< listener >;

		virtual ~listener( ) = default;

		virtual void quit( ) { }

		virtual void terminating( ) { }
		virtual void low_memory( ) { }
		virtual void will_enter_background( ) { }
		virtual void did_enter_background( ) { }
		virtual void will_enter_foreground( ) { }
		virtual void did_enter_foreground( ) { }

		virtual void locale_changed( ) { }
		virtual void system_theme_changed( ) { }

		virtual void display_orientation( const display_event& ) { }
		virtual void display_added( const display_event& ) { }
		virtual void display_removed( const display_event& ) { }
		virtual void display_moved( const display_event& ) { }
		virtual void display_desktop_mode_changed( const display_event& ) { }
		virtual void display_current_mode_changed( const display_event& ) { }
		virtual void display_content_scale_changed( const display_event& ) { }
		virtual void display_usable_bounds_changed( const display_event& ) { }

		virtual void drop( const drop_event& ) { }

		virtual void render_targets_reset( const render_event& ) { }
		virtual void render_device_reset( const render_event& ) { }
		virtual void render_device_lost( const render_event& ) { }
	};

	explicit core( const init_flags flags = init_flags{ video } )
		:m_raii( make_unique< raii_destructor >( ) )
		,m_flags( flags )
		,m_dispatcher( make_shared< dispatcher< listener > >( ) )
		,m_lifecycle_watch( make_lifecycle_watch( m_dispatcher ) )
	{
		ensure( SDL_Init( flags ), SDL_GetError( ) );
	}

	explicit core( const initializer_list< flag > flags )
		: core( init_flags{ flags } )
	{ }

	template< same_as< flag >... t_flags >
		requires ( sizeof...( t_flags ) > 0 )
	explicit core( const t_flags... flags )
		: core( init_flags{ flags... } )
	{ }

	auto flags( ) const noexcept -> const init_flags& { return m_flags; }

	auto init_subsystem( const init_flags subsystem_flags ) -> void
	{
		ensure( SDL_InitSubSystem( subsystem_flags ), SDL_GetError( ) );
		m_flags = was_init( );
	}

	auto quit_subsystem( const init_flags subsystem_flags ) noexcept -> void
	{
		SDL_QuitSubSystem( subsystem_flags );
		m_flags = was_init( );
	}

	static auto was_init( const init_flags query_flags = init_flags{ } ) noexcept -> init_flags
	{ return init_flags{ static_cast< flag >( SDL_WasInit( query_flags ) ) }; }

	static auto was_init( const flag query_flag ) noexcept -> bool
	{ return SDL_WasInit( static_cast< SDL_InitFlags >( query_flag ) ) not_eq 0; }

	static auto is_main_thread( ) noexcept -> bool { return SDL_IsMainThread( ); }

	static auto run_on_main_thread( function< void( ) > action, const bool wait_complete = true ) -> void
	{
		auto state = make_unique< function< void( ) > >( ::std::move( action ) );
		auto* raw = state.release( );
		if( not SDL_RunOnMainThread( main_thread_trampoline, raw, wait_complete ) )
		{
			unique_ptr< function< void( ) > > reclaim( raw );
			ensure( false, SDL_GetError( ) );
		}
	}

	static auto app_metadata( const string& name, const string& version_text, const string& identifier ) -> void
	{ ensure( SDL_SetAppMetadata( name.c_str( ), version_text.c_str( ), identifier.c_str( ) ), SDL_GetError( ) ); }

	static auto app_metadata_property( const string& name ) -> optional< string >
	{
		const auto* value = SDL_GetAppMetadataProperty( name.c_str( ) );
		return	value not_eq nullptr ? optional< string >{ value } : optional< string >{ };
	}

	static auto app_metadata_property( const string& name, const string& value ) -> void
	{ ensure( SDL_SetAppMetadataProperty( name.c_str( ), value.c_str( ) ), SDL_GetError( ) ); }

	static auto version( ) noexcept -> version_info
	{
		const auto packed = SDL_GetVersion( );
		return	{
			 .major	=	SDL_VERSIONNUM_MAJOR( packed )
			,.minor	=	SDL_VERSIONNUM_MINOR( packed )
			,.micro	=	SDL_VERSIONNUM_MICRO( packed )
		};
	}

	static auto revision( ) -> string
	{
		const auto* value = SDL_GetRevision( );
		return	value not_eq nullptr ? string{ value } : string{ };
	}

	auto listeners( ) noexcept -> listener::registry& { return *m_dispatcher; }

	auto add_router( const event_type min_type, const event_type max_type, event_router router ) -> void
	{
		m_routers.push_back( {
			 static_cast< uint32_t >( min_type )
			,static_cast< uint32_t >( max_type )
			,::std::move( router )
		} );
	}

	auto poll( ) -> bool
	{
		SDL_Event raw_event;
		while( SDL_PollEvent( &raw_event ) )
		{
			if( raw_event.type == SDL_EVENT_QUIT )
			{
				m_dispatcher->dispatch< ^^listener::quit >( );
				m_is_running = false;
				continue;
			}
			if( raw_event.type == SDL_EVENT_LOCALE_CHANGED )
			{
				m_dispatcher->dispatch< ^^listener::locale_changed >( );
				continue;
			}
			if( raw_event.type == SDL_EVENT_SYSTEM_THEME_CHANGED )
			{
				m_dispatcher->dispatch< ^^listener::system_theme_changed >( );
				continue;
			}
			if( between( raw_event.type, SDL_EVENT_DISPLAY_FIRST, SDL_EVENT_DISPLAY_LAST ) )
			{
				dispatch_display( raw_event.display );
				continue;
			}

			const bool is_window_event	=	between( raw_event.type, SDL_EVENT_WINDOW_FIRST, SDL_EVENT_WINDOW_LAST );
			const bool is_key_event		=	between( raw_event.type, SDL_EVENT_KEY_DOWN, SDL_EVENT_KEY_UP );
			const bool is_drop_event	=	between( raw_event.type, SDL_EVENT_DROP_FILE, SDL_EVENT_DROP_POSITION );
			const bool is_render_event	=	between( raw_event.type, SDL_EVENT_RENDER_TARGETS_RESET, SDL_EVENT_RENDER_DEVICE_LOST );

			if( is_window_event or is_key_event or is_drop_event or is_render_event )
			{
				bool handled = false;
				if( auto* raw_window = SDL_GetWindowFromEvent( &raw_event ) )
					if( auto* raw_state = static_cast< window::dispatch_state* >( SDL_GetPointerProperty( SDL_GetWindowProperties( raw_window ), window::owner_property_key, nullptr ) ) )
					{
						//	reference alias keeps the dispatch body free of pointer noise
						auto& window_state	=	*raw_state;
						if( is_window_event )
							window_state.dispatch( raw_event.window );
						else if( is_key_event )
							window_state.dispatch( raw_event.key );
						else if( is_drop_event )
							window_state.dispatch( raw_event.drop );
						else
							window_state.dispatch( raw_event.render );
						handled = true;
					}
				if( not handled and is_drop_event )
					m_dispatcher->dispatch< ^^listener::drop >( drop_event::from_sdl( raw_event.drop ) );
				else if( not handled and is_render_event )
					dispatch_render( raw_event.render );
				continue;
			}

			for( const auto& entry : m_routers )
				if( between( raw_event.type, entry.m_min_type, entry.m_max_type ) and entry.m_handler )
					entry.m_handler( ::sak::sdl3::event::from_raw( raw_event ) );
		}

		return	m_is_running;
	}

	auto run( const function< void( ) >& frame_action ) -> void
	{
		while( poll( ) )
			frame_action( );
	}

	auto quit( ) noexcept -> void { m_is_running = false; }

private:
	struct router_entry
	{
		uint32_t		m_min_type{ 0 };
		uint32_t		m_max_type{ 0 };
		event_router	m_handler;
	};

	static auto make_lifecycle_watch( const shared_ptr< dispatcher< listener > >& target ) -> events::watch
	{
		weak_ptr< dispatcher< listener > > weak_target = target;
		return	events::watch{ [ weak_target ]( event& wrapped_event ) -> bool
		{
			const auto locked = weak_target.lock( );
			if( not locked )
				return	true;
			switch( wrapped_event.type( ) )
			{
				case	event_type::terminating:			locked->dispatch< ^^listener::terminating >( );				break;
				case	event_type::low_memory:			locked->dispatch< ^^listener::low_memory >( );				break;
				case	event_type::will_enter_background:	locked->dispatch< ^^listener::will_enter_background >( );	break;
				case	event_type::did_enter_background:	locked->dispatch< ^^listener::did_enter_background >( );	break;
				case	event_type::will_enter_foreground:	locked->dispatch< ^^listener::will_enter_foreground >( );	break;
				case	event_type::did_enter_foreground:	locked->dispatch< ^^listener::did_enter_foreground >( );	break;
				default:	break;
			}
			return	true;
		} };
	}

	auto dispatch_display( const SDL_DisplayEvent& event ) -> void
	{
		const auto payload = display_event::from_sdl( event );
		switch( event.type )
		{
			case	SDL_EVENT_DISPLAY_ORIENTATION:				m_dispatcher->dispatch< ^^listener::display_orientation >( payload );			break;
			case	SDL_EVENT_DISPLAY_ADDED:					m_dispatcher->dispatch< ^^listener::display_added >( payload );					break;
			case	SDL_EVENT_DISPLAY_REMOVED:					m_dispatcher->dispatch< ^^listener::display_removed >( payload );				break;
			case	SDL_EVENT_DISPLAY_MOVED:					m_dispatcher->dispatch< ^^listener::display_moved >( payload );					break;
			case	SDL_EVENT_DISPLAY_DESKTOP_MODE_CHANGED:		m_dispatcher->dispatch< ^^listener::display_desktop_mode_changed >( payload );	break;
			case	SDL_EVENT_DISPLAY_CURRENT_MODE_CHANGED:		m_dispatcher->dispatch< ^^listener::display_current_mode_changed >( payload );	break;
			case	SDL_EVENT_DISPLAY_CONTENT_SCALE_CHANGED:	m_dispatcher->dispatch< ^^listener::display_content_scale_changed >( payload );	break;
			case	SDL_EVENT_DISPLAY_USABLE_BOUNDS_CHANGED:	m_dispatcher->dispatch< ^^listener::display_usable_bounds_changed >( payload );	break;
			default:	break;
		}
	}

	auto dispatch_render( const SDL_RenderEvent& event ) -> void
	{
		const auto payload = render_event::from_sdl( event );
		switch( event.type )
		{
			case	SDL_EVENT_RENDER_TARGETS_RESET:	m_dispatcher->dispatch< ^^listener::render_targets_reset >( payload );	break;
			case	SDL_EVENT_RENDER_DEVICE_RESET:	m_dispatcher->dispatch< ^^listener::render_device_reset >( payload );	break;
			case	SDL_EVENT_RENDER_DEVICE_LOST:	m_dispatcher->dispatch< ^^listener::render_device_lost >( payload );	break;
			default:	break;
		}
	}

	static auto SDLCALL main_thread_trampoline( void* userdata ) -> void
	{
		unique_ptr< function< void( ) > > action( static_cast< function< void( ) >* >( userdata ) );
		if( action and *action )
			( *action )( );
	}

	struct raii_destructor { ~raii_destructor( ) noexcept { SDL_Quit( ); } };

	unique_ptr< raii_destructor >		m_raii;
	init_flags							m_flags;
	shared_ptr< dispatcher< listener > >	m_dispatcher;
	events::watch						m_lifecycle_watch;
	vector< router_entry >				m_routers;
	bool								m_is_running{ true };
};


} } 


#endif



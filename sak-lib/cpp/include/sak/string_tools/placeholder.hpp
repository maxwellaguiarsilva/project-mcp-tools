//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_212464463
#define header_guard_212464463


#include <sak/math/math.hpp>
#include <map>
#include <string_view>
#include <utility>


namespace sak {
namespace string_tools {


//	--------------------------------------------------
__using( ::std::
	,map
	,pair
	,size_t
	,string
	,string_view
)
__using( ::std::ranges::, all_of )
__using( ::sak::, ensure )
__using( ::sak::math::, between )
//	--------------------------------------------------


//	expands limiter delimited names against a value table
class placeholder final
{
public:
	explicit placeholder( const string& source_text, const pair< string, string >& limiters = { "{{", "}}" } )
		:m_source_text( source_text )
		,m_limiters( limiters )
	{ }

	auto apply( const map< string, string >& value_by_name, const bool recursive = false ) const -> string
	{
		for( const auto& entry : value_by_name )
			ensure( is_valid_name( entry.first ), "invalid placeholder name: " + entry.first );

		auto	text		=	m_source_text;
		auto	next		=	substitute( text, value_by_name );
		auto	pass_count	=	size_t{ };

		while( recursive and next not_eq text )
		{
			ensure( pass_count < maximum_recursion_depth, "placeholder recursion limit reached" );
			++pass_count;
			text	=	::std::move( next );
			next	=	substitute( text, value_by_name );
		}
		return	next;
	}

	auto marker( const string_view name ) const -> string { return m_limiters.first + name + m_limiters.second; }

private:
	static constexpr size_t maximum_recursion_depth = 64;

	//	names are lowercase ascii letters, digits and hyphen
	static auto is_valid_name( const string_view name ) noexcept -> bool
	{
		const auto is_name_character	=	[ ]( const char character )
			{ return between( character, 'a', 'z' ) or between( character, '0', '9' ) or character == '-'; };
		return	not name.empty( ) and all_of( name, is_name_character );
	}

	//	every marker occurrence is replaced, the scan resumes after each inserted value
	static auto replace_all( string& text, const string_view marker, const string_view value ) -> void
	{
		auto cursor = size_t{ };
		while( true )
		{
			const auto position = text.find( marker, cursor );
			if( position == string::npos )
				break;

			text.replace( position, marker.size( ), value );
			cursor = position + value.size( );
		}
	}

	auto substitute( const string& source_text, const map< string, string >& value_by_name ) const -> string
	{
		auto text = source_text;
		for( const auto& [ name, value ] : value_by_name )
			replace_all( text, marker( name ), value );
		return	text;
	}

	string			m_source_text;
	pair< string, string >	m_limiters;
};


} } 


#endif



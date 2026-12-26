//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_888069613
#define header_guard_888069613


#include <sak/sak.hpp>


namespace sak {


__using( ::std::
	,println
	,string
	,vector
)
__using( ::sak::ranges::, contains )


class application
{
public:
	struct help_requested { };

	application(
		 const int argument_count = 0
		,const char* argument_values[ ] = nullptr
		,const string& help_text = { }
	)
	{
		if( argument_count > 0 )
			arguments.assign( argument_values, argument_values + argument_count );
		if( contains( arguments, { "-h", "--help" } ) )
		{
			println( "{}", help_text );
			throw	help_requested{ };
		}
	}

	virtual ~application( ) = default;

	virtual auto run( ) -> void = 0;

protected:
	vector< string > arguments;
};


} 


#endif



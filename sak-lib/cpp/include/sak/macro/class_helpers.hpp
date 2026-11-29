//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_065083550
#define header_guard_065083550


#include <type_traits>
#include <sak/using.hpp>


__using( ::std::
	,conditional_t
	,is_arithmetic_v
	,is_enum_v
	,is_pointer_v
	,remove_cv_t
)


namespace sak {


//	the given type with its cv-qualifiers removed
template< typename t_type >
using plain = remove_cv_t< t_type >;

//	true for member types that are cheap to copy: arithmetic, enum and pointer
template< typename t_type >
inline constexpr bool is_cheap_value = is_arithmetic_v< plain< t_type > >
	or is_enum_v< plain< t_type > >
	or is_pointer_v< plain< t_type > >;

//	getter result: cheap values by value, every other type by constant reference
template< typename t_type >
using getter_result = conditional_t< is_cheap_value< t_type >, plain< t_type >, const plain< t_type >& >;

//	setter parameter: cheap values by value, every other type by constant reference
template< typename t_type >
using setter_parameter = conditional_t< is_cheap_value< t_type >, const plain< t_type >, const plain< t_type >& >;


}


#define use_default_copy_ctc( class_name ) \
	class_name( const class_name& ) = default; \
	class_name& operator=( const class_name& ) = default;
#define use_default_move_ctc( class_name ) \
	class_name( class_name&& ) = default; \
	class_name& operator=( class_name&& ) = default;
#define use_default_copy_move_ctc( class_name ) \
	use_default_copy_ctc( class_name ); \
	use_default_move_ctc( class_name );

#define use_non_default_copy_ctc( class_name ) \
	class_name( const class_name& ); \
	class_name& operator=( const class_name& );
#define use_non_default_move_ctc( class_name ) \
	class_name( class_name&& ); \
	class_name& operator=( class_name&& );
#define use_non_default_copy_move_ctc( class_name ) \
	use_non_default_copy_ctc( class_name ); \
	use_non_default_move_ctc( class_name );

#define delete_copy_ctc( class_name ) \
	class_name( const class_name& ) = delete; \
	class_name& operator=( const class_name& ) = delete;
#define delete_move_ctc( class_name ) \
	class_name( class_name&& ) = delete; \
	class_name& operator=( class_name&& ) = delete;
#define delete_copy_move_ctc( class_name ) \
	delete_copy_ctc( class_name ); \
	delete_move_ctc( class_name );

#define use_default_dtc( class_name ) \
	virtual ~class_name( ) = default;
#define use_non_default_dtc( class_name ) \
	virtual ~class_name( );


//	the accessor macros type themselves from decltype( m_<name> ), so each one goes after the member declaration
#define __getter( a_name ) \
	auto a_name( ) const noexcept -> ::sak::getter_result< decltype( m_##a_name ) > { return m_##a_name; }
#define __setter( a_name ) \
	auto a_name( ::sak::setter_parameter< decltype( m_##a_name ) > a_value ) noexcept( noexcept( m_##a_name = a_value ) ) -> void { m_##a_name = a_value; }
#define __getter_setter( a_name ) \
	__getter( a_name ) \
	__setter( a_name )


#endif



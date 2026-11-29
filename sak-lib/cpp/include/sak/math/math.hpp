//	
//	SPDX-FileCopyrightText: 2026 Maxwell Aguiar Silva <maxwellaguiarsilva@gmail.com>
//	SPDX-License-Identifier: GPL-3.0-or-later
//	


#pragma once
#ifndef header_guard_935812590
#define header_guard_935812590


#include <cmath>
#include <numbers>
#include <sak/math/error.hpp>
#include <sak/ranges/transform.hpp>


//	correct:
//	-	niebloids struct with operator( ) as constexpr
//	-	inline constexpr variables that define aliases for consuming these objects
//	incorrect: constexpr of functions, lambdas or repeated code instead macros


namespace sak {
namespace math {


__using( ::sak::ranges::, lazy_transform )
__using( ::std::, bind_back )
__using( ::std::ranges::
	,range_adaptor_closure
	,input_range
	,viewable_range
	,fold_left
)


//	--------------------------------------------------
//	macros generating niebloids: scalar overload plus range overload (element-wise transform)
//	each niebloid is exposed as sak_<name> plus a descriptive alias
#define __935812590_inline_constexpr_std( a_name ) inline constexpr auto a_name = ::std::a_name{ };


//	unary niebloid closures: scalar overload plus range overload (element-wise transform)
//	range | niebloid routes natively via range_adaptor_closure
//	a_constraint narrows the scalar element type ( is_value keeps ranges on the range overload )
#define __935812590_unary_custom( a_name, a_alias, a_expr, a_constraint ) \
struct __sak_##a_name : range_adaptor_closure< __sak_##a_name > \
{ \
	template< a_constraint t_value > \
	constexpr auto operator ( ) ( t_value a_value ) const noexcept { return a_expr; } \
	template< input_range t_range > \
	constexpr auto operator ( ) ( t_range&& range ) const \
	{ return lazy_transform( ::std::forward< t_range >( range ), *this ); } \
}; \
inline constexpr auto sak_##a_name = __sak_##a_name{ }; \
inline constexpr auto a_alias = __sak_##a_name{ };


#define __935812590_unary_std( a_name, a_alias ) __935812590_unary_custom( a_name, a_alias, ::std::a_name( a_value ), is_arithmetic )


//	n-ary niebloid closures: chunk pattern (adaptor object plus nested closure)
//	range | name( bound... ) routes natively via the nested range_adaptor_closure
//	the a_scalar_overload chunk carries the scalar call: expression first, parameters after
//	each parameter is a constrained placeholder ( is_value keeps ranges on the range overload )
//	a_arity is the scalar parameter count; the range overload binds a_arity - 1 trailing values
#define __935812590_scalar_overload( a_expression, ... ) constexpr auto operator ( ) ( __VA_ARGS__ ) const noexcept \
{ return a_expression; }


#define __935812590_nary_custom( a_name, a_alias, a_arity, a_scalar_overload ) \
struct __sak_##a_name \
{ \
	struct __sak_bind_back_factory \
	{ \
		template< typename... t_bound > \
		constexpr auto operator ( ) ( t_bound&&... bound ) const \
		{ return bind_back( __sak_##a_name{ }, ::std::forward< t_bound >( bound )... ); } \
	}; \
	template< typename... t_bound > \
	struct closure : range_adaptor_closure< closure< t_bound... > > \
	{ \
		::std::tuple< t_bound... > m_bound; \
		constexpr explicit closure( t_bound... bound ) : m_bound( bound... ) { } \
		template< viewable_range t_range > \
		constexpr auto operator ( ) ( t_range&& range ) const \
		{ return lazy_transform( ::std::forward< t_range >( range ), ::std::apply( __sak_bind_back_factory{ }, m_bound ) ); } \
	}; \
	__935812590_scalar_overload a_scalar_overload; \
	template< viewable_range t_range, typename... t_bound > \
		requires ( sizeof...( t_bound ) == a_arity - 1 ) \
	constexpr auto operator ( ) ( t_range&& range, t_bound... bound ) const \
	{ return lazy_transform( ::std::forward< t_range >( range ), bind_back( __sak_##a_name{ }, bound... ) ); } \
	template< typename... t_bound > \
		requires ( sizeof...( t_bound ) == a_arity - 1 ) \
	constexpr auto operator ( ) ( t_bound... bound ) const \
	{ return closure< t_bound... >{ bound... }; } \
}; \
inline constexpr auto sak_##a_name = __sak_##a_name{ }; \
inline constexpr auto a_alias = __sak_##a_name{ };


#define __935812590_binary_std( a_name, a_alias ) \
	__935812590_nary_custom( a_name, a_alias, 2, \
		( ( ::std::a_name( first, second ) ), is_arithmetic auto first, is_arithmetic auto second ) )


//	binary_range_scalar: binary overload plus range overload routed to ::std::ranges
#define __935812590_binary_range_scalar( a_name, a_alias, a_expr ) \
struct __sak_##a_name \
{ \
	constexpr auto operator ( ) ( auto first, auto second ) const noexcept { return a_expr; } \
	constexpr auto operator ( ) ( const auto& range ) const noexcept \
	{ return ::std::ranges::a_name( range ); } \
}; \
inline constexpr auto sak_##a_name = __sak_##a_name{ }; \
inline constexpr auto a_alias = __sak_##a_name{ };


//	--------------------------------------------------
//	basic arithmetic and comparison operators re-exported from std
__use_macro( __935812590_inline_constexpr_std
	,(	plus			)
	,(	minus			)
	,(	multiplies		)
	,(	divides			)
	,(	modulus			)
	,(	bit_and			)
	,(	bit_or			)
	,(	bit_xor			)
	,(	bit_not			)
	,(	equal_to		)
	,(	not_equal_to	)
	,(	less			)
	,(	less_equal		)
	,(	greater			)
	,(	greater_equal	)
)


//	--------------------------------------------------
//	binary functions: two scalar operands, or a range transformed element-wise
__use_macro( __935812590_binary_std
	,(	atan2	,arctangent2	)
)
__use_macro( __935812590_nary_custom
	,(	is_multiple	,is_multiple	,2	,( ( modulus( first, second ) == 0 ), is_integral auto first, is_integral auto second )		)
	,(	logical_and	,logical_and	,2	,( ( first and second ), is_value auto first, is_value auto second )						)
	,(	logical_or	,logical_or		,2	,( ( first or second ), is_value auto first, is_value auto second )							)
	,(	pow			,power			,2	,( ( ::std::pow( first, second ) ), is_arithmetic auto first, is_arithmetic auto second )	)
	,(	shift_left	,shift_left		,2	,( ( first << second ), is_integral auto first, is_integral auto second )					)
	,(	shift_right	,shift_right	,2	,( ( first >> second ), is_integral auto first, is_integral auto second )					)
	,(	bit_of		,bit_of			,2	,( ( ( first >> second ) & 1 ), is_integral auto first, is_integral auto second )			)
)


//	--------------------------------------------------
//	unary functions: one scalar operand, or a range transformed element-wise
//	unary predicates depend on is_multiple, so the binary block sits above
__use_macro( __935812590_unary_custom
	,(	abs			,absolute		,a_value < 0 ? -a_value : a_value	,is_value			)
	,(	negate		,negate			,-a_value							,is_value			)
	,(	square		,square			,a_value * a_value					,is_value			)
	,(	is_even		,is_even		,is_multiple( a_value, 2 )			,is_integral		)
	,(	is_odd		,is_odd			,not is_even( a_value )				,is_integral		)
	,(	sign		,sign			,( a_value > 0 ) - ( a_value < 0 )	,is_arithmetic		)
	,(	decrement	,decrement		,--a_value							,is_arithmetic		)
	,(	identity	,identity		,a_value							,is_value			)
	,(	increment	,increment		,++a_value							,is_arithmetic		)
	,(	logical_not	,logical_not	,not a_value						,is_value			)
)


__use_macro( __935812590_unary_std
	,(	acos	,arccosine			)
	,(	asin	,arcsine			)
	,(	atan	,arctangent			)
	,(	ceil	,ceiling			)
	,(	cos		,cosine				)
	,(	exp		,exponential		)
	,(	floor	,round_down			)
	,(	log		,natural_logarithm	)
	,(	log2	,logarithm_base_two	)
	,(	round	,round_to_nearest	)
	,(	sin		,sine				)
	,(	sqrt	,square_root		)
	,(	tan		,tangent			)
	,(	tanh	,hyperbolic_tangent	)
	,(	trunc	,truncate			)
)


//	--------------------------------------------------
//	range reductions: fold a range into a single scalar
//	min and max also sit here: their range overload reduces via ::std::ranges
struct __sak_sum
{
	constexpr auto operator ( ) ( const auto& list ) const noexcept
	{ return fold_left( list, 0, plus ); }
};
inline constexpr auto sum = __sak_sum{ };


//	range product: fold a range into a single scalar by multiplication
struct __product
{
	constexpr auto operator ( ) ( const auto& list ) const noexcept
	{ return fold_left( list, 1, multiplies ); }
};
inline constexpr auto product = __product{ };


__use_macro( __935812590_binary_range_scalar
	,(	min	,min	,first < second ? first : second	)
	,(	max	,max	,first > second ? first : second	)
)


//	--------------------------------------------------
//	ternary functions: three operands, or a range transformed element-wise
//	closures capture the extra operands and let a range pipe through them
__use_macro( __935812590_nary_custom
	,(	between	,between	,3	,( ( value >= first and value <= second ), is_value auto value, auto first, auto second )	)
	,(	clamp	,clamp		,3	,( ( min( max( value, first ), second ) ), is_value auto value, auto first, auto second )	)
)


//	--------------------------------------------------
//	approximate equality: true when the two values differ by less than epsilon
//	the gap is folded through absolute so the caller needs no ordering assumption
//	--------------------------------------------------
struct __close
{
	template< typename t_value >
	constexpr auto operator ( ) ( const t_value first, const t_value second, const t_value epsilon ) const noexcept -> bool
	{ return absolute( first - second ) < epsilon; }
};
inline constexpr auto close = __close{ };


#undef __935812590_scalar_overload
#undef __935812590_nary_custom
#undef __935812590_binary_std
#undef __935812590_binary_range_scalar
#undef __935812590_inline_constexpr_std
#undef __935812590_unary_custom
#undef __935812590_unary_std


} }


__using( ::sak::math::, between )


#endif



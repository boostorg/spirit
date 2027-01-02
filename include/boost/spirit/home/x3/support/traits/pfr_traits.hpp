/*=============================================================================
    Copyright (c) 2026 Boost.Spirit Contributors

    Distributed under the Boost Software License, Version 1.0. (See accompanying
    file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
=============================================================================*/
#if !defined(BOOST_SPIRIT_X3_PFR_TRAITS_HPP)
#define BOOST_SPIRIT_X3_PFR_TRAITS_HPP

#if defined(__cpp_concepts) && (__cpp_concepts >= 201907L) && defined(__has_include)
#if __has_include(<concepts>) && __has_include(<boost/pfr/core.hpp>)
#include <concepts>
#include <type_traits>
#if defined(__cpp_lib_concepts) && (__cpp_lib_concepts >= 202002L)
#if !defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
#define BOOST_SPIRIT_X3_HAS_CONCEPTS 1
#endif
#define BOOST_SPIRIT_X3_HAS_PFR 1
#endif
#endif
#endif

#if defined(BOOST_SPIRIT_X3_HAS_PFR)

#include <boost/fusion/adapted/std_pair.hpp>
#include <boost/fusion/adapted/std_tuple.hpp>
#include <boost/fusion/support/tag_of.hpp>
#include <boost/fusion/iterator/iterator_facade.hpp>
#include <boost/fusion/support/detail/access.hpp>
#include <boost/mpl/int.hpp>
#include <boost/mpl/if.hpp>
#include <boost/mpl/bool.hpp>
#include <boost/mpl/identity.hpp>
#include <boost/mpl/sequence_tag.hpp>
#include <boost/pfr/core.hpp>
#include <boost/spirit/home/x3/support/traits/is_variant.hpp>
#include <boost/spirit/home/x3/support/traits/is_range.hpp>
#include <boost/spirit/home/x3/support/traits/container_traits.hpp>
#include <boost/spirit/home/x3/support/traits/optional_traits.hpp>
#include <array>
#include <tuple>
#include <utility>

namespace boost { namespace spirit { namespace x3
{
    struct parser_base;
    struct unused_type;
    struct position_tagged;
}}}

namespace boost { namespace spirit { namespace x3 { namespace traits
{
    namespace detail
    {
        template <typename T>
        struct is_std_tuple_like : std::false_type {};

        template <typename T1, typename T2>
        struct is_std_tuple_like<std::pair<T1, T2>> : std::true_type {};

        template <typename... Ts>
        struct is_std_tuple_like<std::tuple<Ts...>> : std::true_type {};

        template <typename T, std::size_t N>
        struct is_std_tuple_like<std::array<T, N>> : std::true_type {};
    }

    template <typename T, typename U = std::remove_cv_t<T>>
    concept PfrAdaptableAggregate =
        std::is_class_v<U> &&
        std::is_aggregate_v<U> &&
        !std::is_empty_v<U> &&
        !std::is_base_of_v<boost::spirit::x3::parser_base, U> &&
        !std::is_base_of_v<boost::spirit::x3::position_tagged, U> &&
        !std::same_as<U, boost::spirit::x3::unused_type> &&
        !detail::is_std_tuple_like<U>::value &&
        !traits::is_container<U>::value &&
        !traits::is_range<U>::value &&
        !traits::is_variant<U>::value &&
        !traits::is_optional<U>::value &&
        !boost::fusion::detail::has_fusion_tag<U>::value &&
        !boost::mpl::aux::has_tag<U>::value &&
        !boost::mpl::aux::has_begin<U>::value &&
        (boost::pfr::tuple_size_v<U> > 0);
}}}}

namespace boost { namespace fusion
{
    struct pfr_tuple_tag;
    struct fusion_sequence_tag;
    struct random_access_traversal_tag;

    namespace traits
    {
        template <typename Sequence>
        struct tag_of<
            Sequence,
            std::enable_if_t<boost::spirit::x3::traits::PfrAdaptableAggregate<Sequence>>>
        {
            typedef pfr_tuple_tag type;
        };
    }

    template <typename Struct, int Index>
    struct pfr_tuple_iterator_identity;

    template <typename Struct, int Index>
    struct pfr_tuple_iterator
        : iterator_facade<
              pfr_tuple_iterator<Struct, Index>
            , random_access_traversal_tag>
    {
        typedef Struct struct_type;
        static int const index = Index;
        typedef pfr_tuple_iterator_identity<
            typename add_const<Struct>::type, Index>
        identity;

        constexpr explicit pfr_tuple_iterator(Struct& s)
          : s(s) {}

        Struct& s;

        template <typename Iterator>
        struct value_of
          : boost::pfr::tuple_element<
                Iterator::index,
                typename remove_const<typename Iterator::struct_type>::type> {};

        template <typename Iterator>
        struct deref
        {
            typedef typename value_of<Iterator>::type element;
            typedef typename
                mpl::if_<
                    is_const<typename Iterator::struct_type>
                  , typename fusion::detail::cref_result<element>::type
                  , typename fusion::detail::ref_result<element>::type
                >::type
            type;

            constexpr static type
            call(Iterator const& iter)
            {
                return boost::pfr::get<Index>(iter.s);
            }
        };

        template <typename Iterator, typename N>
        struct advance
        {
            static int const index = Iterator::index;
            typedef typename Iterator::struct_type struct_type;
            typedef pfr_tuple_iterator<struct_type, index + N::value> type;

            constexpr static type
            call(Iterator const& i)
            {
                return type(i.s);
            }
        };

        template <typename Iterator>
        struct next : advance<Iterator, mpl::int_<1>> {};

        template <typename Iterator>
        struct prior : advance<Iterator, mpl::int_<-1>> {};

        template <typename I1, typename I2>
        struct equal_to
            : is_same<typename I1::identity, typename I2::identity> {};

        template <typename First, typename Last>
        struct distance
        {
            typedef mpl::int_<Last::index - First::index> type;

            constexpr static type
            call(First const&, Last const&)
            {
                return type();
            }
        };
    };

    namespace extension
    {
        template <typename Tag>
        struct is_sequence_impl;

        template <>
        struct is_sequence_impl<pfr_tuple_tag>
        {
            template <typename Sequence>
            struct apply : mpl::true_ {};
        };

        template <typename Tag>
        struct is_view_impl;

        template <>
        struct is_view_impl<pfr_tuple_tag>
        {
            template <typename T>
            struct apply : mpl::false_ {};
        };

        template <typename Tag>
        struct category_of_impl;

        template <>
        struct category_of_impl<pfr_tuple_tag>
        {
            template <typename T>
            struct apply
            {
                typedef random_access_traversal_tag type;
            };
        };

        template <typename Tag>
        struct size_impl;

        template <>
        struct size_impl<pfr_tuple_tag>
        {
            template <typename Sequence>
            struct apply
              : mpl::int_<static_cast<int>(
                    boost::pfr::tuple_size_v<typename remove_const<Sequence>::type>)>
            {};
        };

        template <typename Tag>
        struct value_at_impl;

        template <>
        struct value_at_impl<pfr_tuple_tag>
        {
            template <typename Sequence, typename N>
            struct apply
              : boost::pfr::tuple_element<
                    N::value,
                    typename remove_const<Sequence>::type>
            {};
        };

        template <typename Tag>
        struct at_impl;

        template <>
        struct at_impl<pfr_tuple_tag>
        {
            template <typename Sequence, typename N>
            struct apply
            {
                typedef typename remove_const<Sequence>::type seq_type;
                typedef typename boost::pfr::tuple_element<N::value, seq_type>::type element;

                typedef typename
                    mpl::if_<
                        is_const<Sequence>
                      , typename fusion::detail::cref_result<element>::type
                      , typename fusion::detail::ref_result<element>::type
                    >::type
                type;

                constexpr static type
                call(Sequence& seq)
                {
                    return boost::pfr::get<N::value>(seq);
                }
            };
        };

        template <typename Tag>
        struct begin_impl;

        template <>
        struct begin_impl<pfr_tuple_tag>
        {
            template <typename Sequence>
            struct apply
            {
                typedef pfr_tuple_iterator<Sequence, 0> type;

                constexpr static type
                call(Sequence& v)
                {
                    return type(v);
                }
            };
        };

        template <typename Tag>
        struct end_impl;

        template <>
        struct end_impl<pfr_tuple_tag>
        {
            template <typename Sequence>
            struct apply
            {
                typedef typename remove_const<Sequence>::type seq_type;
                static int const size = static_cast<int>(boost::pfr::tuple_size_v<seq_type>);
                typedef pfr_tuple_iterator<Sequence, size> type;

                constexpr static type
                call(Sequence& v)
                {
                    return type(v);
                }
            };
        };

        template <typename Tag>
        struct clear_impl;

        template <>
        struct clear_impl<pfr_tuple_tag>
        {
            template <typename Sequence>
            struct apply
            {
                typedef std::tuple<> type;
            };
        };
    }
}}

namespace boost { namespace mpl
{
    template <typename Sequence>
        requires boost::spirit::x3::traits::PfrAdaptableAggregate<Sequence>
    struct sequence_tag<Sequence>
    {
        typedef fusion::fusion_sequence_tag type;
    };
}}

#endif

#endif

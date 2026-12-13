/*=============================================================================
    Copyright (c) 2001-2014 Joel de Guzman
    Copyright (c) 2013 Agustin Berge
    http://spirit.sourceforge.net/

    Distributed under the Boost Software License, Version 1.0. (See accompanying
    file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
=============================================================================*/
#if !defined(BOOST_SPIRIT_X3_MOVE_TO_JAN_17_2013_0859PM)
#define BOOST_SPIRIT_X3_MOVE_TO_JAN_17_2013_0859PM

#include <boost/spirit/home/x3/core/parser.hpp>
#include <boost/spirit/home/x3/support/traits/attribute_category.hpp>
#include <boost/spirit/home/x3/support/traits/attribute_of.hpp>
#include <boost/spirit/home/x3/support/traits/handles_container.hpp>
#include <boost/spirit/home/x3/support/traits/has_attribute.hpp>
#include <boost/spirit/home/x3/support/traits/tuple_traits.hpp>
#include <boost/spirit/home/x3/support/traits/variant_has_substitute.hpp>

#include <boost/assert.hpp>
#include <boost/fusion/include/is_sequence.hpp>
#include <boost/fusion/include/front.hpp>
#include <boost/fusion/include/value_at.hpp>
#include <boost/fusion/include/move.hpp>
#include <utility>

#if defined(__cpp_concepts) && (__cpp_concepts >= 201907L) && defined(__has_include)
#if __has_include(<concepts>)
#include <concepts>
#include <type_traits>
#if defined(__cpp_lib_concepts) && (__cpp_lib_concepts >= 202002L) && !defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
#define BOOST_SPIRIT_X3_HAS_CONCEPTS 1
#endif
#endif
#endif

namespace boost { namespace spirit { namespace x3 { namespace traits
{
#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
    template <typename T>
    concept UnusedAttribute = std::same_as<std::remove_cvref_t<T>, unused_type>;

    template <typename Source, typename Dest>
    concept MovableTuple =
        fusion::traits::is_sequence<std::remove_cvref_t<Dest>>::value &&
        (is_same_size_sequence<Dest, std::remove_cvref_t<Source>>::value ||
         is_size_one_sequence<Dest>::value);

    template <typename Source, typename Dest>
    concept MovableContainer =
        is_container<std::remove_cvref_t<Source>>::value &&
        is_container<std::remove_cvref_t<Dest>>::value &&
        (requires(std::remove_cvref_t<Source>& s) {
             std::remove_cvref_t<Dest>(s.begin(), s.end());
         } ||
         is_substitute<
            typename container_value<std::remove_cvref_t<Source>>::type,
            typename container_value<std::remove_cvref_t<Dest>>::type>::type::value ||
         std::is_constructible_v<
            typename container_value<std::remove_cvref_t<Dest>>::type,
            typename container_value<std::remove_cvref_t<Source>>::type> ||
         std::is_assignable_v<
            typename container_value<std::remove_cvref_t<Dest>>::type&,
            typename container_value<std::remove_cvref_t<Source>>::type> ||
         is_variant<
            typename container_value<std::remove_cvref_t<Source>>::type>::value ||
         std::same_as<
            typename attribute_category<typename container_value<std::remove_cvref_t<Dest>>::type>::type,
            variant_attribute> ||
         (std::same_as<
            typename attribute_category<typename container_value<std::remove_cvref_t<Dest>>::type>::type,
            tuple_attribute> &&
          MovableTuple<
            typename container_value<std::remove_cvref_t<Source>>::type,
            typename container_value<std::remove_cvref_t<Dest>>::type>) ||
         (is_container<typename container_value<std::remove_cvref_t<Source>>::type>::value &&
          requires(typename container_value<std::remove_cvref_t<Source>>::type& elem) {
              std::remove_cvref_t<Dest>(elem.begin(), elem.end());
          }));

    template <typename Source, typename Dest>
    concept MovableAttribute =
        std::same_as<std::remove_cvref_t<Source>, std::remove_cvref_t<Dest>> ||
        std::same_as<typename attribute_category<Dest>::type, unused_attribute> ||
        std::same_as<typename attribute_category<Source>::type, unused_attribute> ||
        (std::same_as<typename attribute_category<Dest>::type, plain_attribute> &&
            (std::is_assignable_v<Dest&, Source> ||
             (fusion::traits::is_sequence<std::remove_cvref_t<Source>>::value &&
              is_size_one_sequence<std::remove_cvref_t<Source>>::value))) ||
        (std::same_as<typename attribute_category<Dest>::type, container_attribute> &&
            MovableContainer<Source, Dest>) ||
        (std::same_as<typename attribute_category<Dest>::type, tuple_attribute> &&
            MovableTuple<Source, Dest>) ||
        std::same_as<typename attribute_category<Dest>::type, variant_attribute> ||
        std::same_as<typename attribute_category<Dest>::type, optional_attribute>;

    template <typename Source, typename Dest>
        requires (!UnusedAttribute<Source> && !UnusedAttribute<Dest> && MovableAttribute<Source, Dest>)
    inline void move_to(Source&& src, Dest& dest);

    template <typename T>
    inline void move_to(T& src, T& dest);

    template <typename T>
    inline void move_to(T const& src, T& dest);

    template <typename T>
    inline void move_to(T&& src, T& dest);

    template <typename Iterator, typename Dest>
        requires (!UnusedAttribute<Dest>)
    inline void move_to(Iterator first, Iterator last, Dest& dest);

    template <UnusedAttribute Source, typename Dest>
        requires (!UnusedAttribute<Dest>)
    inline void move_to(Source, Dest&) {}

    template <typename Source, UnusedAttribute Dest>
        requires (!UnusedAttribute<Source>)
    inline void move_to(Source&&, Dest) {}

    template <UnusedAttribute Source, UnusedAttribute Dest>
    inline void move_to(Source, Dest) {}

    template <typename Iterator, UnusedAttribute Dest>
    inline void
    move_to(Iterator, Iterator, Dest) {}
#else
    template <typename Source, typename Dest>
    inline void move_to(Source&& src, Dest& dest);

    template <typename T>
    inline void move_to(T& src, T& dest);

    template <typename T>
    inline void move_to(T const& src, T& dest);

    template <typename T>
    inline void move_to(T&& src, T& dest);

    template <typename Iterator, typename Dest>
    inline void move_to(Iterator first, Iterator last, Dest& dest);

    template <typename Dest>
    inline void move_to(unused_type, Dest&) {}

    template <typename Source>
    inline void move_to(Source&, unused_type) {}

    inline void move_to(unused_type, unused_type) {}

    template <typename Iterator>
    inline void
    move_to(Iterator, Iterator, unused_type) {}
#endif

    namespace detail
    {
        template <typename Source, typename Dest>
        inline void
        move_to(Source&, Dest&, unused_attribute) {}
        
        template <typename Source, typename Dest>
        inline void
        move_to_plain(Source& src, Dest& dest, mpl::false_) // src is not a single-element tuple
        {
            dest = std::move(src);
        }
        
        template <typename Source, typename Dest>
        inline void
        move_to_plain(Source& src, Dest& dest, mpl::true_) // src is a single-element tuple
        {
            dest = std::move(fusion::front(src));
        }

        template <typename Source, typename Dest>
        inline void
        move_to(Source& src, Dest& dest, plain_attribute)
        {
            typename mpl::and_<
                fusion::traits::is_sequence<Source>,
                is_size_one_sequence<Source> >
            is_single_element_sequence;
        
            move_to_plain(src, dest, is_single_element_sequence);
        }

#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
        template <typename Source, typename Dest>
            requires is_container<Source>::value
        inline void
        move_to(Source& src, Dest& dest, container_attribute)
        {
            traits::move_to(src.begin(), src.end(), dest);
        }

        template <typename Source, typename Dest>
            requires (is_same_size_sequence<Dest, Source>::value &&
                      !is_size_one_sequence<Dest>::value)
        inline void
        move_to(Source& src, Dest& dest, tuple_attribute)
        {
            fusion::move(std::move(src), dest);
        }

        template <typename Source, typename Dest>
            requires is_size_one_sequence<Dest>::value
        inline void
        move_to(Source& src, Dest& dest, tuple_attribute)
        {
            traits::move_to(src, fusion::front(dest));
        }
#else
        template <typename Source, typename Dest>
        inline typename enable_if<is_container<Source>>::type
        move_to(Source& src, Dest& dest, container_attribute)
        {
            traits::move_to(src.begin(), src.end(), dest);
        }

        template <typename Source, typename Dest>
        inline typename enable_if<
            mpl::and_<
                is_same_size_sequence<Dest, Source>,
                mpl::not_<is_size_one_sequence<Dest> > >
        >::type
        move_to(Source& src, Dest& dest, tuple_attribute)
        {
            fusion::move(std::move(src), dest);
        }

        template <typename Source, typename Dest>
        inline typename enable_if<
            is_size_one_sequence<Dest>
        >::type
        move_to(Source& src, Dest& dest, tuple_attribute)
        {
            traits::move_to(src, fusion::front(dest));
        }
#endif

        template <typename Source, typename Dest>
        inline void
        move_to(Source& src, Dest& dest, variant_attribute, mpl::false_)
        {
            dest = std::move(src);
        }
        
        template <typename Source, typename Dest>
        inline void
        move_to_variant_from_single_element_sequence(Source& src, Dest& dest, mpl::false_)
        {
            // dest is a variant, src is a single element fusion sequence that the variant
            // cannot directly hold. We'll try to unwrap the single element fusion sequence.
            
            // Make sure that the Dest variant can really hold Source
            static_assert(variant_has_substitute<Dest, typename fusion::result_of::front<Source>::type>::value,
                "Error! The destination variant (Dest) cannot hold the source type (Source)");
            
            dest = std::move(fusion::front(src));
        }
        
        template <typename Source, typename Dest>
        inline void
        move_to_variant_from_single_element_sequence(Source& src, Dest& dest, mpl::true_)
        {
            // dest is a variant, src is a single element fusion sequence that the variant
            // *can* directly hold.
            dest = std::move(src);
        }

        template <typename Source, typename Dest>
        inline void
        move_to(Source& src, Dest& dest, variant_attribute, mpl::true_)
        {
            move_to_variant_from_single_element_sequence(src, dest, variant_has_substitute<Dest, Source>());
        }

        template <typename Source, typename Dest>
        inline void
        move_to(Source& src, Dest& dest, variant_attribute tag)
        {
            move_to(src, dest, tag, is_size_one_sequence<Source>());
        }

        template <typename Source, typename Dest>
        inline void
        move_to(Source& src, Dest& dest, optional_attribute)
        {
            dest = std::move(src);
        }

        template <typename Iterator>
        inline void
        move_to(Iterator, Iterator, unused_type, unused_attribute) {}

        template <typename Iterator, typename Dest>
        inline void
        move_to(Iterator first, Iterator last, Dest& dest, container_attribute)
        {
            if (is_empty(dest))
                dest = Dest(first, last);
            else
                append(dest, first, last);
        }

#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
        template <typename Iterator, typename Dest>
            requires is_size_one_sequence<Dest>::value
        inline void
        move_to(Iterator first, Iterator last, Dest& dest, tuple_attribute)
        {
            traits::move_to(first, last, fusion::front(dest));
        }
#else
        template <typename Iterator, typename Dest>
        inline typename enable_if<
            is_size_one_sequence<Dest>
        >::type
        move_to(Iterator first, Iterator last, Dest& dest, tuple_attribute)
        {
            traits::move_to(first, last, fusion::front(dest));
        }
#endif
        
        template <typename Iterator>
        inline void
        move_to(Iterator first, Iterator last, boost::iterator_range<Iterator>& rng, range_attribute)
        {
            rng = {first, last};
        }
    }

#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
    template <typename Source, typename Dest>
        requires (!UnusedAttribute<Source> && !UnusedAttribute<Dest> && MovableAttribute<Source, Dest>)
#else
    template <typename Source, typename Dest>
#endif
    inline void move_to(Source&& src, Dest& dest)
    {
        detail::move_to(src, dest, typename attribute_category<Dest>::type());
    }

    template <typename T>
    inline void move_to(T& src, T& dest)
    {
        BOOST_ASSERT(boost::addressof(src) != boost::addressof(dest));
        dest = std::move(src);
    }

    template <typename T>
    inline void move_to(T const& src, T& dest)
    {
        BOOST_ASSERT(boost::addressof(src) != boost::addressof(dest));
        dest = src;
    }

    template <typename T>
    inline void move_to(T&& src, T& dest)
    {
        BOOST_ASSERT(boost::addressof(src) != boost::addressof(dest));
        dest = std::move(src);
    }

#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
    template <typename Iterator, typename Dest>
        requires (!UnusedAttribute<Dest>)
#else
    template <typename Iterator, typename Dest>
#endif
    inline void move_to(Iterator first, Iterator last, Dest& dest)
    {
        // $$$ Use std::move_iterator when iterator is not a const-iterator $$$
        detail::move_to(first, last, dest, typename attribute_category<Dest>::type());
    }
}}}}

#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
namespace boost { namespace spirit { namespace x3
{
    struct raw_attribute_type;
    struct position_tagged;
    template <typename Left, typename Right>
    struct sequence;
    template <typename Left, typename Right>
    struct alternative;
    template <typename Subject>
    struct optional;
    template <typename ID, typename RHS, typename Attribute, bool force_attribute_, bool skip_definition_injection>
    struct rule_definition;

    template <typename T>
    using parser_type_t =
        typename extension::as_parser<std::remove_cvref_t<T>>::value_type;

    template <typename Parser, typename Context = unused_type>
    using parser_attribute_t =
        typename traits::attribute_of<parser_type_t<Parser>, Context>::type;

    template <typename ParserAttr, typename ContainerAttr>
    concept FlattenableIntoContainer =
        traits::is_container<ContainerAttr>::value &&
        ((fusion::traits::is_sequence<ParserAttr>::value &&
          (std::same_as<
               std::remove_cvref_t<typename fusion::result_of::front<ParserAttr>::type>,
               raw_attribute_type> ||
           traits::MovableAttribute<
               std::remove_cvref_t<typename fusion::result_of::front<ParserAttr>::type>,
               typename traits::container_value<ContainerAttr>::type> ||
           traits::MovableAttribute<
               std::remove_cvref_t<typename fusion::result_of::front<ParserAttr>::type>,
               ContainerAttr>)) ||
         (traits::is_optional<ParserAttr>::value &&
          traits::MovableAttribute<
               typename traits::optional_value<ParserAttr>::type,
               typename traits::container_value<ContainerAttr>::type>) ||
         traits::is_variant<ParserAttr>::value);

    template <typename ParserType, typename ParserAttr, typename Attr, typename Context>
    concept SingleElementIntoContainer =
        traits::is_container<Attr>::value &&
        traits::handles_container<ParserType, Context>::value &&
        !traits::is_container<ParserAttr>::value &&
        (traits::MovableAttribute<
             ParserAttr,
             typename traits::container_value<Attr>::type> ||
         (std::is_array_v<ParserAttr> &&
          traits::MovableAttribute<
              std::remove_extent_t<ParserAttr>,
              typename traits::container_value<Attr>::type>));

    template <typename PElem, typename AElem>
    concept CompatibleTupleElement =
        std::same_as<AElem, unused_type> ||
        std::same_as<PElem, unused_type> ||
        std::same_as<PElem, raw_attribute_type> ||
        traits::is_variant<AElem>::value ||
        traits::is_substitute<PElem, AElem>::type::value ||
        traits::MovableAttribute<PElem, AElem> ||
        FlattenableIntoContainer<PElem, AElem>;

    template <typename T>
    concept HasContainerValue =
        std::is_class_v<T> &&
        requires { typename traits::container_value<T>::type; };

    namespace detail
    {
        template <typename T>
        struct is_sequence_parser : std::false_type {};

        template <typename L, typename R>
        struct is_sequence_parser<sequence<L, R>> : std::true_type {};

        template <typename T>
        struct is_alternative_parser : std::false_type {};

        template <typename L, typename R>
        struct is_alternative_parser<alternative<L, R>> : std::true_type {};

        template <typename T>
        struct is_optional_parser : std::false_type {};

        template <typename Subject>
        struct is_optional_parser<optional<Subject>> : std::true_type {};

        template <typename T>
        struct is_rule_definition_parser : std::false_type {};

        template <typename ID, typename RHS, typename Attribute, bool F, bool S>
        struct is_rule_definition_parser<rule_definition<ID, RHS, Attribute, F, S>> : std::true_type {};

        template <typename P, typename Context>
        consteval std::size_t parser_sequence_size()
        {
            if constexpr (is_sequence_parser<P>::value)
            {
                return parser_sequence_size<typename P::left_type, Context>() +
                       parser_sequence_size<typename P::right_type, Context>();
            }
            else if constexpr (P::is_pass_through_unary)
            {
                return parser_sequence_size<typename P::subject_type, Context>();
            }
            else
            {
                return traits::has_attribute<P, Context>::value ? 1 : 0;
            }
        }

        template <typename ParserType, typename Attr, typename Context>
        consteval bool check_compatible_parser_attribute()
        {
            using CleanAttr = std::remove_cvref_t<Attr>;
            using ParserAttr = typename traits::attribute_of<ParserType, Context>::type;

            if constexpr (std::same_as<CleanAttr, unused_type> ||
                          !traits::has_attribute<ParserType, Context>::value ||
                          ParserType::has_action ||
                          std::same_as<ParserAttr, raw_attribute_type> ||
                          std::same_as<typename traits::attribute_category<CleanAttr>::type,
                                       traits::associative_attribute>)
            {
                return true;
            }
            else if constexpr (traits::is_substitute<ParserAttr, CleanAttr>::type::value ||
                               traits::MovableAttribute<ParserAttr, CleanAttr> ||
                               FlattenableIntoContainer<ParserAttr, CleanAttr> ||
                               SingleElementIntoContainer<ParserType, ParserAttr, CleanAttr, Context>)
            {
                return true;
            }
            else if constexpr (is_rule_definition_parser<ParserType>::value)
            {
                using RuleAttr = std::remove_cvref_t<typename ParserType::attribute_type>;
                return check_compatible_parser_attribute<typename ParserType::rhs_type, RuleAttr, Context>() &&
                       (traits::is_substitute<RuleAttr, CleanAttr>::type::value ||
                        traits::MovableAttribute<RuleAttr, CleanAttr>);
            }
            else if constexpr (is_optional_parser<ParserType>::value)
            {
                if constexpr (traits::is_optional<CleanAttr>::value)
                {
                    return check_compatible_parser_attribute<
                        typename ParserType::subject_type,
                        typename traits::optional_value<CleanAttr>::type,
                        Context>();
                }
                else
                {
                    return check_compatible_parser_attribute<
                        typename ParserType::subject_type,
                        CleanAttr,
                        Context>();
                }
            }
            else if constexpr (is_alternative_parser<ParserType>::value)
            {
                return check_compatible_parser_attribute<typename ParserType::left_type, CleanAttr, Context>() &&
                       check_compatible_parser_attribute<typename ParserType::right_type, CleanAttr, Context>();
            }
            else if constexpr (ParserType::is_pass_through_unary)
            {
                return check_compatible_parser_attribute<
                    typename ParserType::subject_type,
                    CleanAttr,
                    Context>();
            }
            else if constexpr (is_sequence_parser<ParserType>::value &&
                               fusion::traits::is_sequence<CleanAttr>::value)
            {
                return parser_sequence_size<ParserType, Context>() ==
                       static_cast<std::size_t>(fusion::result_of::size<CleanAttr>::value);
            }
            else if constexpr (is_sequence_parser<ParserType>::value &&
                               traits::is_container<CleanAttr>::value)
            {
                using Elem = typename traits::container_value<CleanAttr>::type;
                return (check_compatible_parser_attribute<typename ParserType::left_type, CleanAttr, Context>() ||
                        check_compatible_parser_attribute<typename ParserType::left_type, Elem, Context>()) &&
                       (check_compatible_parser_attribute<typename ParserType::right_type, CleanAttr, Context>() ||
                        check_compatible_parser_attribute<typename ParserType::right_type, Elem, Context>());
            }
            else if constexpr (traits::handles_container<ParserType, Context>::value &&
                               HasContainerValue<CleanAttr> &&
                               requires { typename ParserType::subject_type; })
            {
                return check_compatible_parser_attribute<
                    typename ParserType::subject_type,
                    typename traits::container_value<CleanAttr>::type,
                    Context>() ||
                    check_compatible_parser_attribute<
                        typename ParserType::subject_type,
                        CleanAttr,
                        Context>();
            }
            else if constexpr (traits::handles_container<ParserType, Context>::value &&
                               HasContainerValue<CleanAttr> &&
                               requires { typename ParserType::left_type; })
            {
                return check_compatible_parser_attribute<
                    typename ParserType::left_type,
                    typename traits::container_value<CleanAttr>::type,
                    Context>() ||
                    check_compatible_parser_attribute<
                        typename ParserType::left_type,
                        CleanAttr,
                        Context>();
            }
            else
            {
                return false;
            }
        }

        template <typename Parser, typename Attribute, typename Context>
        struct target_tuple
        {
            using ParserType = parser_type_t<Parser>;
            using ParserAttr = parser_attribute_t<Parser, Context>;
            using Attr = std::remove_cvref_t<Attribute>;

            static constexpr auto compute()
            {
                if constexpr (std::same_as<Attr, unused_type> ||
                              !traits::has_attribute<ParserType, Context>::value ||
                              ParserType::has_action ||
                              std::same_as<ParserAttr, raw_attribute_type> ||
                              std::same_as<typename traits::attribute_category<Attr>::type,
                                           traits::associative_attribute>)
                {
                    return std::type_identity<fusion::deque<>>{};
                }
                else if constexpr (fusion::traits::is_sequence<ParserAttr>::value &&
                                   !traits::is_size_one_sequence<ParserAttr>::value &&
                                   !traits::is_variant<Attr>::value &&
                                   !traits::is_container<Attr>::value &&
                                   !FlattenableIntoContainer<ParserAttr, Attr>)
                {
                    return std::type_identity<Attr>{};
                }
                else if constexpr (traits::is_container<ParserAttr>::value &&
                                   traits::is_container<Attr>::value)
                {
                    using PElem = typename traits::container_value<ParserAttr>::type;
                    using AElem = typename traits::container_value<Attr>::type;
                    if constexpr (fusion::traits::is_sequence<PElem>::value &&
                                  !traits::is_size_one_sequence<PElem>::value &&
                                  !traits::is_variant<AElem>::value &&
                                  !traits::is_container<AElem>::value &&
                                  !FlattenableIntoContainer<PElem, Attr>)
                    {
                        return std::type_identity<AElem>{};
                    }
                    else
                    {
                        return std::type_identity<fusion::deque<>>{};
                    }
                }
                else
                {
                    return std::type_identity<fusion::deque<>>{};
                }
            }

            using type = typename decltype(compute())::type;
        };

        template <typename Parser, typename Attribute, typename Context>
        consteval std::size_t expected_tuple_size()
        {
            using ParserType = parser_type_t<Parser>;
            using ParserAttr = parser_attribute_t<Parser, Context>;
            using Attr = std::remove_cvref_t<Attribute>;
            if constexpr (std::same_as<Attr, unused_type> ||
                          !traits::has_attribute<ParserType, Context>::value ||
                          ParserType::has_action ||
                          std::same_as<ParserAttr, raw_attribute_type>)
            {
                return 0;
            }
            else if constexpr (fusion::traits::is_sequence<ParserAttr>::value &&
                               fusion::traits::is_sequence<Attr>::value)
            {
                if constexpr (!fusion::traits::is_associative<Attr>::value &&
                              !traits::is_size_one_sequence<Attr>::value)
                {
                    constexpr std::size_t attr_sz = fusion::result_of::size<ParserAttr>::value;
                    constexpr std::size_t seq_sz = parser_sequence_size<ParserType, Context>();
                    return seq_sz > attr_sz ? seq_sz : attr_sz;
                }
                else
                {
                    return 0;
                }
            }
            else if constexpr (traits::is_container<ParserAttr>::value &&
                               traits::is_container<Attr>::value)
            {
                using PElem = typename traits::container_value<ParserAttr>::type;
                using AElem = typename traits::container_value<Attr>::type;
                if constexpr (fusion::traits::is_sequence<PElem>::value &&
                              fusion::traits::is_sequence<AElem>::value)
                {
                    if constexpr (!fusion::traits::is_associative<AElem>::value &&
                                  !traits::is_size_one_sequence<AElem>::value)
                    {
                        return fusion::result_of::size<PElem>::value;
                    }
                }
                return 0;
            }
            else
            {
                return 0;
            }
        }

        template <typename Parser, typename Attribute, typename Context>
        consteval std::size_t actual_tuple_size()
        {
            using ParserType = parser_type_t<Parser>;
            using ParserAttr = parser_attribute_t<Parser, Context>;
            using Attr = std::remove_cvref_t<Attribute>;
            if constexpr (std::same_as<Attr, unused_type> ||
                          !traits::has_attribute<ParserType, Context>::value ||
                          ParserType::has_action ||
                          std::same_as<ParserAttr, raw_attribute_type>)
            {
                return 0;
            }
            else if constexpr (fusion::traits::is_sequence<ParserAttr>::value &&
                               fusion::traits::is_sequence<Attr>::value)
            {
                if constexpr (!fusion::traits::is_associative<Attr>::value &&
                              !traits::is_size_one_sequence<Attr>::value)
                {
                    return fusion::result_of::size<Attr>::value;
                }
                else
                {
                    return 0;
                }
            }
            else if constexpr (traits::is_container<ParserAttr>::value &&
                               traits::is_container<Attr>::value)
            {
                using PElem = typename traits::container_value<ParserAttr>::type;
                using AElem = typename traits::container_value<Attr>::type;
                if constexpr (fusion::traits::is_sequence<PElem>::value &&
                              fusion::traits::is_sequence<AElem>::value)
                {
                    if constexpr (!fusion::traits::is_associative<AElem>::value &&
                                  !traits::is_size_one_sequence<AElem>::value)
                    {
                        return fusion::result_of::size<AElem>::value;
                    }
                }
                return 0;
            }
            else
            {
                return 0;
            }
        }

        template <typename PSeq, typename ASeq>
        consteval int check_seq_elements()
        {
            if constexpr (fusion::traits::is_sequence<PSeq>::value &&
                          fusion::traits::is_sequence<ASeq>::value)
            {
                if constexpr (!fusion::traits::is_associative<ASeq>::value &&
                              !traits::is_size_one_sequence<ASeq>::value &&
                              fusion::result_of::size<PSeq>::value ==
                                  fusion::result_of::size<ASeq>::value)
                {
                    constexpr std::size_t N = fusion::result_of::size<PSeq>::value;
                    int mismatch = -1;
                    [&]<std::size_t... Is>(std::index_sequence<Is...>) {
                        (([&] {
                            if (mismatch != -1)
                                return;
                            using PElem = std::remove_cvref_t<
                                typename fusion::result_of::value_at_c<PSeq, Is>::type>;
                            using AElem = std::remove_cvref_t<
                                typename fusion::result_of::value_at_c<ASeq, Is>::type>;
                            if (!CompatibleTupleElement<PElem, AElem>)
                                mismatch = static_cast<int>(Is);
                        }()), ...);
                    }(std::make_index_sequence<N>{});
                    return mismatch;
                }
            }
            return -1;
        }

        template <typename Parser, typename Attribute, typename Context>
        consteval int first_mismatched_tuple_element()
        {
            using ParserType = parser_type_t<Parser>;
            using ParserAttr = parser_attribute_t<Parser, Context>;
            using Attr = std::remove_cvref_t<Attribute>;
            if constexpr (std::same_as<Attr, unused_type> ||
                          !traits::has_attribute<ParserType, Context>::value ||
                          ParserType::has_action ||
                          std::same_as<ParserAttr, raw_attribute_type>)
            {
                return -1;
            }
            else
            {
                constexpr int direct = check_seq_elements<ParserAttr, Attr>();
                if constexpr (direct != -1)
                    return direct;
                else if constexpr (traits::is_container<ParserAttr>::value &&
                                   traits::is_container<Attr>::value)
                {
                    return check_seq_elements<
                        typename traits::container_value<ParserAttr>::type,
                        typename traits::container_value<Attr>::type>();
                }
                else
                {
                    return -1;
                }
            }
        }

        template <typename TargetTuple>
        consteval bool is_position_tagged_without_fusion_adapt()
        {
            return std::is_base_of_v<x3::position_tagged, TargetTuple> &&
                   !fusion::traits::is_sequence<TargetTuple>::value;
        }

        template <typename TargetTuple>
        consteval bool is_non_aggregate_without_fusion_adapt()
        {
            return !std::is_aggregate_v<TargetTuple> &&
                   !fusion::traits::is_sequence<TargetTuple>::value;
        }
    }

    template <typename TargetTuple>
    concept PositionTaggedStructIsFusionAdapted =
        !detail::is_position_tagged_without_fusion_adapt<TargetTuple>();

    template <typename TargetTuple>
    concept NonAggregateStructIsFusionAdapted =
        !detail::is_non_aggregate_without_fusion_adapt<TargetTuple>();

    template <typename TargetTuple>
    concept AdaptedAsFusionSequence =
        PositionTaggedStructIsFusionAdapted<TargetTuple> &&
        NonAggregateStructIsFusionAdapted<TargetTuple> &&
        fusion::traits::is_sequence<TargetTuple>::value;

    template <std::size_t ExpectedTupleSize, std::size_t ActualTupleSize>
    concept MatchingTupleSize =
        (ExpectedTupleSize == ActualTupleSize);

    template <int FirstMismatchedElementIndex>
    concept MatchingTupleElements =
        (FirstMismatchedElementIndex == -1);

    template <typename ExpectedAttribute, typename ActualAttribute, typename Parser, typename Context = unused_type>
    concept CompatibleParserAttribute =
        detail::check_compatible_parser_attribute<
            parser_type_t<Parser>,
            std::remove_cvref_t<ActualAttribute>,
            Context>();

    template <typename Parser, typename Attribute, typename Context = unused_type>
    concept CompatibleAttribute =
        X3Parser<Parser> &&
        AdaptedAsFusionSequence<typename detail::target_tuple<Parser, Attribute, Context>::type> &&
        MatchingTupleSize<
            detail::expected_tuple_size<Parser, Attribute, Context>(),
            detail::actual_tuple_size<Parser, Attribute, Context>()> &&
        MatchingTupleElements<
            detail::first_mismatched_tuple_element<Parser, Attribute, Context>()> &&
        CompatibleParserAttribute<
            parser_attribute_t<Parser, Context>,
            std::remove_cvref_t<Attribute>,
            Parser,
            Context>;
}}}
#endif

#endif

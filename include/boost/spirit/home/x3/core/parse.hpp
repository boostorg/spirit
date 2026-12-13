/*=============================================================================
    Copyright (c) 2001-2014 Joel de Guzman

    Distributed under the Boost Software License, Version 1.0. (See accompanying
    file LICENSE_1_0.txt or copy at http://www.boost.org/LICENSE_1_0.txt)
=============================================================================*/
#if !defined(BOOST_SPIRIT_X3_PARSE_APRIL_16_2006_0442PM)
#define BOOST_SPIRIT_X3_PARSE_APRIL_16_2006_0442PM

#include <boost/spirit/home/x3/support/context.hpp>
#include <boost/spirit/home/x3/core/parser.hpp>
#include <boost/spirit/home/x3/core/skip_over.hpp>
#include <boost/spirit/home/x3/support/traits/move_to.hpp>
#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
#include <boost/spirit/home/x3/support/traits/attribute_of.hpp>
#include <boost/spirit/home/x3/support/traits/handles_container.hpp>
#include <boost/spirit/home/x3/support/traits/has_attribute.hpp>
#include <boost/spirit/home/x3/support/traits/is_parser.hpp>
#include <boost/spirit/home/x3/support/traits/is_substitute.hpp>
#include <concepts>
#include <iterator>
#include <type_traits>
#else
#include <boost/iterator/iterator_concepts.hpp>
#endif

namespace boost { namespace spirit { namespace x3
{
#if defined(BOOST_SPIRIT_X3_HAS_CONCEPTS)
    template <typename Skipper>
    struct phrase_parse_context
    {
        typedef decltype(
            make_context<skipper_tag>(as_parser(std::declval<Skipper>())))
        type;
    };

    ///////////////////////////////////////////////////////////////////////////
    template <X3Iterator Iterator, X3Parser Parser, typename Attribute>
        requires CompatibleAttribute<Parser, Attribute>
    inline bool
    parse_main(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Attribute& attr)
    {
        return as_parser(p).parse(first, last, unused, unused, attr);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <
        typename Iter,
        X3Iterator Iterator,
        X3Parser Parser,
        typename Attribute = unused_type const&>
        requires std::same_as<std::remove_cvref_t<Iter>, Iterator> &&
                 (std::is_lvalue_reference_v<Attribute> || traits::UnusedAttribute<Attribute>) &&
                 CompatibleAttribute<Parser, std::remove_cvref_t<Attribute>>
    inline bool
    parse(
        Iter&& first_
      , Iterator last
      , Parser const& p
      , Attribute&& attr = unused)
    {
        if constexpr (std::is_lvalue_reference_v<Iter> && !std::is_const_v<std::remove_reference_t<Iter>>)
        {
            return parse_main(first_, last, p, attr);
        }
        else
        {
            Iterator first = first_;
            return parse_main(first, last, p, attr);
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    enum class skip_flag
    {
        post_skip,      // force post-skipping in phrase_parse()
        dont_post_skip  // inhibit post-skipping in phrase_parse()
    };

    ///////////////////////////////////////////////////////////////////////////
    template <X3Iterator Iterator, X3Parser Parser, X3Skipper Skipper, typename Attribute>
        requires CompatibleAttribute<Parser, Attribute, typename phrase_parse_context<Skipper>::type>
    inline bool
    phrase_parse_main(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , Attribute& attr
      , skip_flag post_skip = skip_flag::post_skip)
    {
        auto skipper_ctx = make_context<skipper_tag>(as_parser(s));
        bool r = as_parser(p).parse(first, last, skipper_ctx, unused, attr);
        if (post_skip == skip_flag::post_skip)
            x3::skip_over(first, last, skipper_ctx);
        return r;
    }

    ///////////////////////////////////////////////////////////////////////////
    template <
        typename Iter,
        X3Iterator Iterator,
        X3Parser Parser,
        X3Skipper Skipper,
        typename AttributeOrSkipFlag = unused_type const&>
        requires std::same_as<std::remove_cvref_t<Iter>, Iterator> &&
                 (std::is_lvalue_reference_v<AttributeOrSkipFlag> ||
                  traits::UnusedAttribute<AttributeOrSkipFlag> ||
                  std::same_as<std::remove_cvref_t<AttributeOrSkipFlag>, skip_flag>) &&
                 CompatibleAttribute<
                     Parser,
                     std::conditional_t<
                         std::same_as<std::remove_cvref_t<AttributeOrSkipFlag>, skip_flag>,
                         unused_type,
                         std::remove_cvref_t<AttributeOrSkipFlag>>,
                     typename phrase_parse_context<Skipper>::type>
    inline bool
    phrase_parse(
        Iter&& first_
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , AttributeOrSkipFlag&& attr_or_skip = unused
      , skip_flag post_skip = skip_flag::post_skip)
    {
        if constexpr (std::same_as<std::remove_cvref_t<AttributeOrSkipFlag>, skip_flag>)
        {
            if constexpr (std::is_lvalue_reference_v<Iter> && !std::is_const_v<std::remove_reference_t<Iter>>)
            {
                return phrase_parse_main(first_, last, p, s, unused, attr_or_skip);
            }
            else
            {
                Iterator first = first_;
                return phrase_parse_main(first, last, p, s, unused, attr_or_skip);
            }
        }
        else
        {
            if constexpr (std::is_lvalue_reference_v<Iter> && !std::is_const_v<std::remove_reference_t<Iter>>)
            {
                return phrase_parse_main(first_, last, p, s, attr_or_skip, post_skip);
            }
            else
            {
                Iterator first = first_;
                return phrase_parse_main(first, last, p, s, attr_or_skip, post_skip);
            }
        }
    }
#else
    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Attribute>
    inline bool
    parse_main(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Attribute& attr)
    {
        // Make sure the iterator is at least a readable forward traversal iterator.
        // If you got a compilation error here, then you are using a weaker iterator
        // while calling this function, you need to supply a readable forward traversal
        // iterator instead.
        BOOST_CONCEPT_ASSERT((boost_concepts::ReadableIteratorConcept<Iterator>));
        BOOST_CONCEPT_ASSERT((boost_concepts::ForwardTraversalConcept<Iterator>));

        // If you get an error no matching function for call to 'as_parser'
        // here, then p is not a parser or there is no suitable conversion
        // from p to a parser.
        return as_parser(p).parse(first, last, unused, unused, attr);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Attribute>
    inline bool
    parse(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Attribute& attr)
    {
        return parse_main(first, last, p, attr);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Attribute>
    inline bool
    parse(
        Iterator const& first_
      , Iterator last
      , Parser const& p
      , Attribute& attr)
    {
        Iterator first = first_;
        return parse_main(first, last, p, attr);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser>
    inline bool
    parse(
        Iterator& first
      , Iterator last
      , Parser const& p)
    {
        return parse_main(first, last, p, unused);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser>
    inline bool
    parse(
        Iterator const& first_
      , Iterator last
      , Parser const& p)
    {
        Iterator first = first_;
        return parse_main(first, last, p, unused);
    }

    ///////////////////////////////////////////////////////////////////////////
    enum class skip_flag
    {
        post_skip,      // force post-skipping in phrase_parse()
        dont_post_skip  // inhibit post-skipping in phrase_parse()
    };

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Skipper, typename Attribute>
    inline bool
    phrase_parse_main(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , Attribute& attr
      , skip_flag post_skip = skip_flag::post_skip)
    {
        // Make sure the iterator is at least a readable forward traversal iterator.
        // If you got a compilation error here, then you are using a weaker iterator
        // while calling this function, you need to supply a readable forward traversal
        // iterator instead.
        BOOST_CONCEPT_ASSERT((boost_concepts::ReadableIteratorConcept<Iterator>));
        BOOST_CONCEPT_ASSERT((boost_concepts::ForwardTraversalConcept<Iterator>));
        
        static_assert(!std::is_same<Skipper, unused_type>::value,
            "Error! Skipper cannot be unused_type.");

        // If you get an error no matching function for call to 'as_parser'
        // here, for either p or s, then p or s is not a parser or there is
        // no suitable conversion from p to a parser.
        auto skipper_ctx = make_context<skipper_tag>(as_parser(s));
        bool r = as_parser(p).parse(first, last, skipper_ctx, unused, attr);
        if (post_skip == skip_flag::post_skip)
            x3::skip_over(first, last, skipper_ctx);
        return r;
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Skipper, typename Attribute>
    inline bool
    phrase_parse(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , Attribute& attr
      , skip_flag post_skip = skip_flag::post_skip)
    {
        return phrase_parse_main(first, last, p, s, attr, post_skip);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Skipper, typename Attribute>
    inline bool
    phrase_parse(
        Iterator const& first_
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , Attribute& attr
      , skip_flag post_skip = skip_flag::post_skip)
    {
        Iterator first = first_;
        return phrase_parse_main(first, last, p, s, attr, post_skip);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Skipper>
    inline bool
    phrase_parse(
        Iterator& first
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , skip_flag post_skip = skip_flag::post_skip)
    {
        return phrase_parse_main(first, last, p, s, unused, post_skip);
    }

    ///////////////////////////////////////////////////////////////////////////
    template <typename Iterator, typename Parser, typename Skipper>
    inline bool
    phrase_parse(
        Iterator const& first_
      , Iterator last
      , Parser const& p
      , Skipper const& s
      , skip_flag post_skip = skip_flag::post_skip)
    {
        Iterator first = first_;
        return phrase_parse_main(first, last, p, s, unused, post_skip);
    }
    
    ///////////////////////////////////////////////////////////////////////////
    template <typename Skipper>
    struct phrase_parse_context
    {
        typedef decltype(
            make_context<skipper_tag>(as_parser(std::declval<Skipper>())))
        type;
    };
#endif
}}}

#endif

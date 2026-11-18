#include "type_list.hpp"
#include <iostream>

namespace {

    using empty_list = hp::type_list<>;
    using ints = hp::type_list<int, char, short, long>;
    using mixed = hp::type_list<int, char, float, int, double>;
    using one = hp::type_list<int>;
    using two = hp::type_list<int, char>;

    template <typename A, typename B>
    constexpr bool same = std::is_same_v<A, B>;

    template <typename A, typename B>
    constexpr bool same_list = std::is_same_v<A, B>;

    struct IsIntegral {
        template <typename T>
        using apply = std::is_integral<T>;
    };

    struct IsFloatingPoint {
        template <typename T>
        using apply = std::is_floating_point<T>;
    };

} // namespace

static_assert(hp::type_list<int, char>::size == 2);
static_assert(empty_list::size == 0);
static_assert(empty_list::empty);
static_assert(!ints::empty);

static_assert(same<ints::front, int>);
static_assert(same<ints::back, long>);
static_assert(same<one::front, int>);
static_assert(same<one::back, int>);

static_assert(same<ints::at<0>, int>);
static_assert(same<ints::at<1>, char>);
static_assert(same<ints::at<2>, short>);
static_assert(same<ints::at<3>, long>);

static_assert(same_list<ints::push_back<float>, hp::type_list<int, char, short, long, float>>);
static_assert(same_list<ints::push_front<float>, hp::type_list<float, int, char, short, long>>);
static_assert(same_list<empty_list::push_back<int>, hp::type_list<int>>);
static_assert(same_list<empty_list::push_front<int>, hp::type_list<int>>);

static_assert(same_list<ints::pop_front, hp::type_list<char, short, long>>);
static_assert(same_list<ints::pop_back, hp::type_list<int, char, short>>);
static_assert(same_list<one::pop_front, hp::type_list<>>);
static_assert(same_list<one::pop_back, hp::type_list<>>);
static_assert(same_list<two::pop_front, hp::type_list<char>>);
static_assert(same_list<two::pop_back, hp::type_list<int>>);

static_assert(same_list<ints::clear, hp::type_list<>>);

static_assert(same_list<
              hp::concat<hp::type_list<int, char>, hp::type_list<float, double>>::type,
              hp::type_list<int, char, float, double>>);

static_assert(same_list<
              hp::concat<hp::type_list<int>, hp::type_list<>>::type,
              hp::type_list<int>>);

static_assert(same_list<
              hp::concat<hp::type_list<>, hp::type_list<int>>::type,
              hp::type_list<int>>);

static_assert(same_list<
              hp::concat<hp::type_list<>, hp::type_list<>>::type,
              hp::type_list<>>);

static_assert(same_list<
              hp::type_list<int, char, float, double>::filter<std::is_integral>,
              hp::type_list<int, char>>);

static_assert(same_list<
              hp::type_list<int, char, float, double>::filter<std::is_floating_point>,
              hp::type_list<float, double>>);

static_assert(same_list<
              hp::type_list<int, char>::filter<std::is_floating_point>,
              hp::type_list<>>);

static_assert(same_list<
              hp::type_list<>::filter<std::is_integral>,
              hp::type_list<>>);

static_assert(same_list<
              hp::type_list<int, char, float, double>::filter<IsIntegral::apply>,
              hp::type_list<int, char>>);

static_assert(same_list<
              hp::type_list<int, char, float, double>::filter<IsFloatingPoint::apply>,
              hp::type_list<float, double>>);

static_assert(same_list<mixed::erase<int>, hp::type_list<char, float, double>>);
static_assert(same_list<mixed::erase<char>, hp::type_list<int, float, int, double>>);
static_assert(same_list<hp::type_list<int, int, int>::erase<int>, hp::type_list<>>);
static_assert(same_list<hp::type_list<>::erase<int>, hp::type_list<>>);
static_assert(same_list<hp::type_list<int, char>::erase<float>, hp::type_list<int, char>>);

static_assert(ints::contains<int>);
static_assert(ints::contains<long>);
static_assert(!ints::contains<float>);
static_assert(!empty_list::contains<int>);

static_assert(hp::type_list<int, char, int, long>::count<int> == 2);
static_assert(hp::type_list<int, char, long>::count<int> == 1);
static_assert(hp::type_list<int, int, int>::count<int> == 3);

static_assert(hp::type_list<int, char, float>::count_if<std::is_integral> == 2);
static_assert(hp::type_list<int, char, float>::count_if<std::is_floating_point> == 1);
static_assert(hp::type_list<char, long>::count_if<std::is_floating_point> == 0);
static_assert(hp::type_list<>::count_if<std::is_integral> == 0);
static_assert(hp::type_list<int, int, int>::count_if<std::is_integral> == 3);
static_assert(hp::type_list<int, char, float>::count_if<IsIntegral::apply> == 2);

static_assert(hp::type_list<int, char, long>::all_of<std::is_integral>);
static_assert(!hp::type_list<int, char, float>::all_of<std::is_integral>);
static_assert(hp::type_list<>::all_of<std::is_integral>);
static_assert(hp::type_list<int, char>::all_of<IsIntegral::apply>);

static_assert(hp::type_list<int, char, float>::any_of<std::is_floating_point>);
static_assert(!hp::type_list<int, char, long>::any_of<std::is_floating_point>);
static_assert(!hp::type_list<>::any_of<std::is_integral>);
static_assert(hp::type_list<int, char, float>::any_of<IsFloatingPoint::apply>);

static_assert(hp::type_list<int, char, int>::indexOf<int> == 0);
static_assert(hp::type_list<char, int, char>::indexOf<int> == 1);
static_assert(hp::type_list<char, float, int>::indexOf<int> == 2);

static_assert(same_list<hp::slice<0, 2, hp::type_list<int, char, float, double>>::type, hp::type_list<int, char>>);
static_assert(same_list<hp::slice<1, 3, hp::type_list<int, char, float, double>>::type, hp::type_list<char, float>>);
static_assert(same_list<hp::slice<2, 4, hp::type_list<int, char, float, double>>::type, hp::type_list<float, double>>);
static_assert(same_list<hp::slice<0, 4, hp::type_list<int, char, float, double>>::type, hp::type_list<int, char, float, double>>);
static_assert(same_list<hp::slice<2, 2, hp::type_list<int, char, float, double>>::type, hp::type_list<>>);

static_assert(same<hp::type_list<int, char, float>::to_tuple, std::tuple<int, char, float>>);
static_assert(same<empty_list::to_tuple, std::tuple<>>);

static_assert(same_list<hp::type_list<long long, int, char>::sort, hp::type_list<char, int, long long>>);
static_assert(same_list<empty_list::sort, empty_list>);
static_assert(same_list<one::sort, one>);
static_assert(same_list<hp::type_list<int, char, int, double, double>::sort, hp::type_list<char, int, int, double, double>>);

using same_size_input = hp::type_list<char, signed char, unsigned char, char, unsigned char, signed char>;
using same_size_sorted = same_size_input::sort;

static_assert(sizeof(char) == sizeof(signed char));
static_assert(sizeof(char) == sizeof(unsigned char));

static_assert(same_size_sorted::size == same_size_input::size);
static_assert(same_size_sorted::count<char> == 2);
static_assert(same_size_sorted::count<signed char> == 2);
static_assert(same_size_sorted::count<unsigned char> == 2);

using mixed_size_ties = hp::type_list<int, unsigned char, char, int, char, signed char>;
static_assert(std::is_same_v<mixed_size_ties::sort, hp::type_list<unsigned char, char, char, signed char, int, int>>);

static_assert(same_list<hp::repeat<int, 0>, hp::type_list<>>);
static_assert(same_list<hp::repeat<int, 1>, hp::type_list<int>>);
static_assert(same_list<hp::repeat<int, 3>, hp::type_list<int, int, int>>);
static_assert(same_list<hp::repeat<char, 2>, hp::type_list<char, char>>);
static_assert(same_list<hp::repeat<std::pair<int, char>, 2>, hp::type_list<std::pair<int, char>, std::pair<int, char>>>);

static_assert(same_list<hp::replace<0, float, hp::type_list<int, char, long>>, hp::type_list<float, char, long>>);
static_assert(same_list<hp::replace<1, float, hp::type_list<int, char, long>>, hp::type_list<int, float, long>>);
static_assert(same_list<hp::replace<2, float, hp::type_list<int, char, long>>, hp::type_list<int, char, float>>);
static_assert(same_list<hp::replace<5, int, hp::type_list<char, char, char, char, char, float, char>>, hp::type_list<char, char, char, char, char, int, char>>);

int main() {
    std::cout << "type_list: all static_asserts passed\n\n";

    std::cout << "size of ints = " << ints::size << '\n'
              << "mixed::erase<int> size = " << mixed::erase<int>::size << '\n'
              << "ints filtered to integrals size = "
              << hp::type_list<int, float, char, double>::filter<std::is_integral>::size
              << '\n';

    hp::type_list<int, char, float>::for_each([](auto) {});
    hp::type_list<>::for_each([](auto) {});

    return 0;
}
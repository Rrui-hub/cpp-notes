#include <cstddef>
#include <iostream>
#include <tuple>
#include <type_traits>
#include <utility>

namespace geometry
{

class Point
{
public:
    Point(int x, int y) : m_x(x), m_y(y) {}

    int& x() noexcept { return m_x; }
    int& y() noexcept { return m_y; }
    const int& x() const noexcept { return m_x; }
    const int& y() const noexcept { return m_y; }

private:
    int m_x;
    int m_y;
};

template <std::size_t Index>
decltype(auto) get(Point& point) noexcept
{
    static_assert(Index < 2, "Point has only two elements");
    if constexpr (Index == 0) {
        return (point.x());
    } else {
        return (point.y());
    }
}

template <std::size_t Index>
decltype(auto) get(const Point& point) noexcept
{
    static_assert(Index < 2, "Point has only two elements");
    if constexpr (Index == 0) {
        return (point.x());
    } else {
        return (point.y());
    }
}

template <std::size_t Index>
decltype(auto) get(Point&& point) noexcept
{
    return std::move(get<Index>(point));
}

template <std::size_t Index>
decltype(auto) get(const Point&& point) noexcept
{
    return std::move(get<Index>(point));
}

} // namespace geometry

namespace std
{

template <>
struct tuple_size<geometry::Point> : integral_constant<size_t, 2> {};

template <>
struct tuple_element<0, geometry::Point>
{
    using type = int;
};

template <>
struct tuple_element<1, geometry::Point>
{
    using type = int;
};

} // namespace std

int main()
{
    geometry::Point point{3, 4};

    auto [x, y] = point;
    std::cout << "copy: " << x << ", " << y << '\n';

    auto& [ref_x, ref_y] = point;
    ref_x = 10;
    ref_y = 20;
    std::cout << "modified: " << point.x() << ", " << point.y() << '\n';

    const auto& [const_x, const_y] = point;
    std::cout << "const view: " << const_x << ", " << const_y << '\n';
}

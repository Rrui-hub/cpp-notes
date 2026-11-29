#include <iostream>

/*主要是使用C++ 17 attributes 特性*/

[[noreturn]] void attributes_test_1()
{  
    // 这表示没有返回值
}

[[deprecated("use other function instead of this")]] void attributes_test_2()
{
    // 这表示这个函数已经被弃用
}

[[nodiscard]] int attribute_test_3()
{
    // 告诉函数调用者必须关注该函数的返回值（即不能丢弃该函数返回值）。
    // 如果调用者未将该函数的返回值赋值给一个变量，编译器会给出一个警告。
}

void attributes_test_4()
{
    enum class color
    {
        red,
        yellow,
        green,
        black,
        blue,
        pink
    };

    color c = color::yellow;

    switch (c)
    {
    case color::red:
    case color::yellow:
        break;
    case color::green:
        // 当某个case分支执行完毕后如果没有break语句，编译器可能会给出一条警告，但有时候这可能是开发者故意为之的
        [[fallthrough]];
    case color::black:
    case color::blue:
        break;
    case color::pink:
    default:
        break;
    }
}

void attributes_test_5([[maybe_unused]] int a, int b)
{
    // 告诉编译器这个参数可以不用
}
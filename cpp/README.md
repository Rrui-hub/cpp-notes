# C++ 语法与标准特性

记录 C++ 语言语法、标准库用法和各标准版本引入的特性。

建议按标准版本建立子目录，例如 `cpp11/`、`cpp14/`、`cpp17/`、`cpp20/`；笔记中注明对应标准，并优先使用标准库中的现代、安全写法。

## 智能指针

C++11 起提供 `std::unique_ptr`、`std::shared_ptr` 和 `std::weak_ptr`，用于以 RAII 管理动态对象。它们分别表达独占所有权、共享所有权和不拥有对象的观察关系。

具体使用场景、所有权传递和注意事项见[智能指针笔记](../programming-concepts/smart-pointers.md)；可编译示例见 `smart_pointers.cpp`。

## std::for_each

`std::for_each` 位于 `<algorithm>` 中，用于依次访问由迭代器范围指定的元素，并对每个元素执行一个可调用对象。

语法：

```cpp
template <typename InputIterator, typename UnaryFunction>
UnaryFunction for_each(InputIterator first, InputIterator last, UnaryFunction f);
```

作用是遍历 `[first, last)`，将范围内的每个元素传给 `f`。它适合执行修改、统计、输出或调用其他副作用操作。返回值是传入的可调用对象，因此移动状态或带有累积结果的函数对象可以在遍历后读取。

在 C++20 中也可以使用范围形式：

```cpp
std::ranges::for_each(range, function);
```

范围的元素支持自定义迭代器时，只需让容器提供 `begin()` 和 `end()`，并让迭代器支持所需的遍历操作即可。以下例子实现了一个只读的连续整数范围：

```cpp
#include <algorithm>
#include <iostream>
#include <iterator>

class NumberRange
{
public:
    class Iterator
    {
    public:
        using iterator_category = std::input_iterator_tag;
        using value_type = int;
        using difference_type = std::ptrdiff_t;
        using pointer = const int*;
        using reference = const int&;

        explicit Iterator(int value) : m_value(value) {}

        reference operator*() const
        {
            return m_value;
        }

        Iterator& operator++()
        {
            ++m_value;
            return *this;
        }

        Iterator operator++(int)
        {
            Iterator previous = *this;
            ++(*this);
            return previous;
        }

        bool operator==(const Iterator& other) const
        {
            return m_value == other.m_value;
        }

        bool operator!=(const Iterator& other) const
        {
            return !(*this == other);
        }

    private:
        int m_value;
    };

    NumberRange(int first, int last) : m_first(first), m_last(last) {}

    Iterator begin() const
    {
        return Iterator(m_first);
    }

    Iterator end() const
    {
        return Iterator(m_last);
    }

private:
    int m_first;
    int m_last;
};

int main()
{
    NumberRange range(1, 6);

    std::for_each(range.begin(), range.end(), [](int value) {
        std::cout << value << ' ';
    });

    for (int value : range)
    {
        std::cout << value << ' ';
    }
}
```

上例中的 range-based `for`（基于范围的 `for`，C++11 起支持）是遍历范围的另一种写法。编译器会通过 `begin()` 和 `end()` 获取迭代器并逐个访问元素，适合直接遍历容器或自定义范围；需要索引、算法组合或复用可调用对象时，可选择 `std::for_each`。若不需要修改元素，可将循环变量声明为 `const` 引用，避免复制元素。

迭代器作为容器和算法之间的抽象接口；算法只依赖迭代器提供的解引用、前进和比较操作，不需要了解容器内部的数据结构。对于只读顺序遍历，需要至少提供解引用、`++`、相等比较以及类型标记等组成输入迭代器所需的接口。若需要随机访问、反向遍历或修改元素，还应额外实现相应迭代器分类要求的操作。

注意：

- `[first, last)` 左闭右开，`last` 指向的元素不参与遍历；
- 当可调用对象接收引用时，可以直接修改元素；
- 对基于范围的容器，确保 `begin()` 与 `end()` 描述的是一致且有效的范围；
- 修改容器结构时可能使现有迭代器失效，应以容器提供的失效规则为准。

## C++17 结构化绑定

结构化绑定（structured bindings）可以在一条声明中，将数组、`std::pair`、`std::tuple` 或满足要求的聚合类型中的元素分别绑定到命名变量，减少通过成员或 `get` 逐个取值的重复写法。

语法：

```cpp
auto [变量1, 变量2, ...] = 对象;
```

示例：遍历映射表时，元素是键和值组成的 `std::pair`，可以直接绑定到两个名称：

```cpp
#include <iostream>
#include <map>
#include <string>

int main()
{
    const std::map<std::string, int> scores{
        {"Alice", 92},
        {"Bob", 85}
    };

    for (const auto& [name, score] : scores)
    {
        std::cout << name << ": " << score << '\n';
    }
}
```

`const auto&` 让绑定通过常量引用访问元素，避免复制映射表中的键值对，并禁止通过绑定修改元素。使用 `auto [name, score]` 则会按值创建绑定对象；若需要修改原对象，可使用 `auto& [name, score]`，但绑定对象必须允许修改。

### 为自定义类提供结构化绑定接口

除了聚合类成员分解，自定义类也可以实现 tuple-like 接口，让调用者按指定顺序绑定其逻辑元素。这对于封装私有成员、但希望公开少量结构化数据的类型很有用。

C++17 的 tuple-like 结构化绑定需要：

1. 为自定义类型特化 `std::tuple_size`，提供编译期元素数量；
2. 为每个元素索引特化 `std::tuple_element<I, T>`，指定对应元素类型；
3. 提供 `get<I>(object)`。将 `get` 放在自定义类型所在的命名空间中，使其能通过 ADL（实参依赖查找）找到；也可以实现成员模板 `object.get<I>()`。

`std::tuple_size` 和 `std::tuple_element` 的特化是允许的标准库扩展点；不要在 `std` 中添加自定义 `get` 重载。`get` 应返回适当的引用，并根据对象的 const 性及值类别提供重载，否则绑定可能意外复制元素，或无法用于常量对象。

完整示例见 [structured_bindings_custom.cpp](./structured_bindings_custom.cpp)：其中 `Point` 隐藏内部坐标，通过 tuple-like 接口支持 `auto [x, y]`、`auto& [x, y]` 和 `const auto& [x, y]`。C++17 编译即可运行。

### 限制与注意事项

- 结构化绑定声明必须使用 `auto`，不能为列表中的每个名称分别指定类型；名称数量必须与对象可分解出的元素数量一致。
- 并非任意类都能解构。C++17 支持数组、类似 `std::pair` 和 `std::tuple` 的 tuple-like 类型，以及满足要求的类成员分解。成员分解按非静态数据成员的声明顺序进行；访问私有或受保护成员会受到常规访问控制限制，含匿名联合体的类不能使用这种分解形式。
- `auto [a, b]` 通常会创建一个隐藏的对象副本，再让绑定名称对应其元素；绑定临时对象时该临时对象的生命周期会延长到声明的作用域。大型对象或不需要复制时，应考虑使用 `auto&` 或 `const auto&`。
- 结构化绑定名称不能直接作为普通变量名用于某些声明场景，例如不能单独声明为函数参数；需要在函数接口中拆分时，应接收整体对象后在函数体内绑定，或显式定义参数。
- C++17 中不能在 lambda 捕获列表中直接捕获结构化绑定名称。若需要在 lambda 中使用，应先将所需值复制到普通局部变量，再捕获该变量。
- `static` 和 `constexpr` 的支持取决于标准版本：C++17 不支持在结构化绑定声明中使用它们；C++20 起可使用 `static`，C++26 起标准允许使用 `constexpr`。例如，`static auto [a, b] = getPair();` 和 `constexpr auto [a, b] = std::pair{1, 2};` 分别需要 C++20 和 C++26。较新的标准特性还需编译器支持。

## final、override、default 和 delete

这四个关键字用于表达类、虚函数和特殊成员函数的明确语义，常与面向对象编程及编译期约束相关。

### final

`final` 用于禁止派生类继续重写虚函数或继续继承某个类。

- 虚函数语法：`virtual 返回类型 函数名(参数) final;`
- 类语法：`class 派生类 final : public 基类 { };`

作用是锁定某个虚函数的动态派发行为或禁止作为基类继续派生，并允许编译器据此进行更强的静态检查和优化。`final` 也可用于限制通过虚函数调用表派发的实现覆盖关系；只有虚函数才能放在重写位置上使用。

### override

`override` 放在派生类的虚函数声明末尾，用于明确表示该函数覆盖基类中的虚函数。

语法：`返回类型 函数名(参数) override;`

作用是让编译器检查基类是否存在相同签名的虚函数，以及返回类型、参数、常量性等是否兼容。如果派生函数实际没有覆盖基类接口，编译器会报告错误。通常应在覆盖虚函数时都写上 `override`，避免因参数或常量限定变化导致意外增加重载而不是重写。

### default

`default` 用于要求编译器生成特殊成员函数的默认实现。

常见语法：

- `类名() = default;`：默认构造函数；
- `类名(const 类名&) = default;`：拷贝构造函数；
- `类名& operator=(const 类名&) = default;`：拷贝赋值运算符；
- `~类名() = default;`：析构函数。

作用是保留特殊成员函数的编译器自动生成语义，同时允许显式声明其存在、控制访问权限或把声明和实现分开。成员不应依赖手动实现才能保持自动生成语义时，优先使用 `= default`。

不同特殊成员之间存在相互影响：声明其中一种用户自定义版本可能使其他特殊成员不再自动生成。使用 `= default` 时，类的成员及基类也必须具备对应的构造、拷贝、移动或析构能力。

### delete

`delete` 用于禁用某个函数，使该函数的调用无法通过重载解析成功。

常见语法：

- `类型 函数名(参数) = delete;`：禁用普通函数或成员函数；
- `类名(const 类名&) = delete;`：禁用拷贝；
- `类名& operator=(const 类名&) = delete;`：禁用赋值；
- `类型 函数名(通用参数) = delete;`：禁用模板或重载中的特定形式。

作用是阻止不安全、无意义或不受支持的调用，并让编译器以确定错误取代运行时缺陷。删除拷贝操作可以防止资源所有权被意外复制；删除特定参数重载可以阻止隐式类型转换选择错误形式。

已删除的函数仍可参与重载解析，但一旦被选择为最佳匹配就会产生编译错误，因此要比只在函数体中运行时拒绝调用更早暴露错误。

## C++17 属性

C++ 属性以方括号标记，作为编译器可识别的附加说明。常见属性能够表达函数或名称的特殊语义，使编译器在静态检查时提供更明确的诊断：

- `noreturn` 表示函数不会正常返回给调用方，适合用于终止进程或持续抛出异常的路径。
- `deprecated` 标记已弃用的接口，并可附带迁移提示。调用方可以据此识别需要替换的旧接口。
- `nodiscard` 要求调用者关注函数的返回值。使用该属性可以避免忽略表示错误、资源或重要状态的返回结果。
- `fallthrough` 明确说明从一个 `case` 分支继续执行下一个分支是有意行为，减少编译器对故意贯穿写法的误警告。
- `maybe_unused` 告知编译器某个变量或参数允许不被使用，适合用于平台相关参数、调试参数或兼容性接口。

属性本身不改变程序的基本控制流；它们主要用于语义标记、向编译器传递意图以及改善诊断信息。枚举分支和函数参数也应配合业务语义使用，不能只依靠属性隐藏潜在问题。

相关示例：`cpp17_attributes.cpp`

## 初始化列表

`std::initializer_list` 是标准库提供的轻量容器视图，用于接收由花括号构成的一组同类型值。它常见于：

- 容器或类的花括号初始化；
- 接收多个元素的构造函数或成员函数；
- 表示数组、对象集合、配置项或参数列表；
- 避免为“元素数量固定的初始化数据”分别设计多个重载。

初始化列表通常保存元素范围，只提供只读遍历，不应被当作可修改数组。元素的生命周期由初始化表达式管理；若需要长期保存数据，应将元素复制到成员容器中。

初始化列表参数可以用于构造函数，也可以用于普通成员函数。当花括号参数可能与其他重载产生歧义时，可以使用更具体的重载或显式指定目标类型来消除歧义。

相关示例：`initializerlist.cpp`

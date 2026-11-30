# 智能指针

智能指针是封装动态对象所有权的类模板。它们利用 RAII 在对象生命周期结束时自动释放资源，避免手动 `new`/`delete` 遗漏，并通过类型表达对象由谁拥有。

标准智能指针定义在 `<memory>` 中：

| 类型 | 所有权语义 | 常见用途 |
| --- | --- | --- |
| `std::unique_ptr<T>` | 独占所有权，不能复制，可以移动 | 默认选择；对象只有一个所有者 |
| `std::shared_ptr<T>` | 共享所有权，最后一个所有者销毁时释放对象 | 确实需要多个对象共同延长生命周期 |
| `std::weak_ptr<T>` | 不拥有对象，不增加共享引用计数 | 观察 `shared_ptr` 管理的对象，打破共享所有权环 |

## `std::unique_ptr`

`unique_ptr` 是通常应优先采用的智能指针。它不可复制，所有权只能通过移动转移；离开作用域或被重置时，会自动销毁所拥有的对象。

```cpp
#include <memory>
#include <utility>

auto first = std::make_unique<int>(42); // make_unique 从 C++14 起提供
auto second = std::move(first);         // 所有权转移给 second
// 此时 first 为空，second 独占该 int
```

常见用途：

- 从工厂函数返回对象所有权：`std::unique_ptr<T> create();`
- 将独占所有权交给另一个函数：`void consume(std::unique_ptr<T> value);`，调用时传入 `std::move(ptr)`。
- 将对象作为类成员，明确该类独占成员对象的生命周期。

需要访问对象时可使用 `*ptr` 或 `ptr->member`。`get()` 只返回不拥有对象的原始指针，不会转移所有权；`release()` 则会放弃管理并返回原始指针，调用者必须负责释放它，因此通常不应使用。单个对象使用默认删除器；若管理动态数组，可用 `std::unique_ptr<T[]>`，不过一般优先考虑 `std::vector<T>`。

## `std::shared_ptr`

`shared_ptr` 通过共享控制块记录共同所有者。复制一个 `shared_ptr` 会增加共享引用计数；当最后一个共享所有者销毁或重置时，对象才会被释放。可通过 `std::make_shared<T>(args...)` 创建对象（C++11 起提供）。

```cpp
#include <memory>

auto owner1 = std::make_shared<int>(42);
auto owner2 = owner1; // 两者共享所有权
owner1.reset();       // 对象仍由 owner2 持有
```

只有当多个独立对象确实需要共同拥有并延长同一对象的生命周期时，才应选择 `shared_ptr`。不需要表达共享所有权时，使用 `unique_ptr` 通常更简单，也避免引用计数开销。

函数接口应体现所有权需求：

- 只在调用期间访问对象且不取得所有权：优先接收 `T&` / `const T&`；可选对象可使用 `T*`。
- 函数需要共享并延长对象生命周期：按值接收 `std::shared_ptr<T>`，表示它会保留一份所有权。
- 函数需要取得独占所有权：按值接收 `std::unique_ptr<T>`，调用者用 `std::move` 传入。

控制块的引用计数操作支持多个线程并发复制和销毁各自的 `shared_ptr` 实例，但这不代表被管理的 `T` 对象本身可被并发安全访问；对象数据仍需适当同步。

## `std::weak_ptr`

`weak_ptr` 从 `shared_ptr` 创建，但不增加共享引用计数，也不保证对象继续存活。使用前调用 `lock()`：若对象仍存活，得到一个拥有对象的 `shared_ptr`；否则得到空指针。

```cpp
#include <memory>

auto owner = std::make_shared<int>(42);
std::weak_ptr<int> observer = owner;

if (auto locked = observer.lock()) {
    // locked 在此作用域内保证对象存活
    (void)*locked;
}
```

常见用途是表示反向关系或缓存观察关系。例如树节点的父节点可以是 `weak_ptr`，子节点由父节点的 `shared_ptr` 持有。若父子双方都用 `shared_ptr` 相互持有，就会形成引用环：计数无法归零，对象也就无法释放。将非拥有的一侧改为 `weak_ptr` 可以打破该环。

## 创建和使用时的注意事项

- 优先用 `std::make_unique`（C++14 起）或 `std::make_shared`（C++11 起）创建对象，不要为同一个裸指针分别构造多个智能指针。
- 不要对智能指针的 `get()` 结果调用 `delete`；对象仍由智能指针管理。
- 不要用裸指针重复构造 `shared_ptr`，否则不同控制块可能分别释放同一对象。需要从已有 `shared_ptr` 派生共享所有权时，复制该 `shared_ptr`。
- `shared_ptr` 的循环引用需要重新审视所有权关系，并在不拥有对象的一侧使用 `weak_ptr`。
- 智能指针管理动态对象；局部变量、容器和其他自动存储期对象通常不需要再用智能指针包装。

可运行示例见 [`cpp/smart_pointers.cpp`](../cpp/smart_pointers.cpp)。RAII 的基本概念见 [RAII 笔记](./raii.md)。

# RAII（资源获取即初始化）

RAII 的全称是 **Resource Acquisition Is Initialization**，中文常译为“资源获取即初始化”。

它的核心思想是：**将资源的生命周期绑定到对象的生命周期**。

- 在对象构造时获取资源，例如分配内存、打开文件、申请锁。
- 在对象析构时释放资源，例如释放内存、关闭文件、解除锁。
- 当对象离开作用域时，C++ 会自动调用析构函数，无论是正常退出作用域还是因异常退出作用域。

这样可以避免手动 `open/close`、`lock/unlock` 或 `new/delete` 的遗漏，也能更好地保证异常安全。

## C++ 示例

下面使用 `std::ofstream`，它在构造时打开文件，在对象离开作用域时自动关闭文件：

```cpp
#include <fstream>
#include <stdexcept>
#include <string>

void writeFile()
{
    std::ofstream file("result.txt");

    if (!file.is_open()) {
        throw std::runtime_error("无法打开 result.txt");
    }

    file << "Hello, RAII!";

    // 即使这里抛出异常，file 离开作用域后也会自动关闭。
    throw std::runtime_error("示例异常");
}

int main()
{
    try {
        writeFile();
    } catch (const std::exception& error) {
        // 由于 writeFile() 中的局部对象 file 已经析构，
        // result.txt 已经被关闭，可以继续安全地处理异常。
    }
}
```
```cpp
#include <thread>

class thread_guard
{
private:
    std::thread& m_thread;

public:
    explicit thread_guard(std::thread& other) noexcept : m_thread(other) {}
    thread_guard() = delete;
    thread_guard(const thread_guard&) = delete;
    thread_guard& operator=(const thread_guard&) = delete;
    
    ~thread_guard()
    {
        if(m_thread.joinable())
            m_thread.join();
    }
}
```
传统写法需要在每条可能的退出路径上手动关闭文件；RAII 则让编译器根据作用域自动释放资源。
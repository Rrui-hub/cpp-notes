#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

class Item
{
public:
    explicit Item(std::string name) : m_name(std::move(name))
    {
        std::cout << "create " << m_name << '\n';
    }

    ~Item()
    {
        std::cout << "destroy " << m_name << '\n';
    }

    void use() const
    {
        std::cout << "use " << m_name << '\n';
    }

private:
    std::string m_name;
};

std::unique_ptr<Item> makeItem(std::string name)
{
    return std::make_unique<Item>(std::move(name));
}

void inspect(const Item& item)
{
    item.use();
}

struct TreeNode
{
    std::string name;
    std::weak_ptr<TreeNode> parent;
    std::vector<std::shared_ptr<TreeNode>> children;
};

int main()
{
    auto first = makeItem("unique");
    inspect(*first); // 借用对象，不转移所有权

    auto second = std::move(first);
    if (!first) {
        std::cout << "unique ownership transferred\n";
    }
    inspect(*second);

    auto shared1 = std::make_shared<Item>("shared");
    std::weak_ptr<Item> observer = shared1;
    {
        auto shared2 = shared1;
        std::cout << "shared owners: " << shared1.use_count() << '\n';
        shared2->use();
    }

    if (auto locked = observer.lock()) {
        locked->use();
    }
    shared1.reset();
    std::cout << "observer expired: " << std::boolalpha << observer.expired() << '\n';

    auto parent = std::make_shared<TreeNode>();
    parent->name = "parent";
    auto child = std::make_shared<TreeNode>();
    child->name = "child";
    child->parent = parent; // weak_ptr 避免父子节点形成共享所有权环
    parent->children.push_back(child);

    std::cout << "parent alive: " << !child->parent.expired() << '\n';
    parent.reset();
    std::cout << "parent alive after reset: " << !child->parent.expired() << '\n';
}

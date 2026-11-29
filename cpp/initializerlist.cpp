#include <vector>
#include <iostream>
#include <string>
#include <initializer_list>


class Initailizer_List
{
private:
    std::vector<int> m_integer;

public:
    constexpr Initailizer_List(std::initializer_list<int> data)
    {
        m_integer.insert(m_integer.end(), data.begin(), data.end());
    }

    constexpr void append(std::initializer_list<int> data)
    {
        m_integer.insert(m_integer.end(), data.begin(), data.end());
    }

    constexpr void print() noexcept
    {
        for(auto v:m_integer) std::cout << v << " ";

        std::cout << std::endl;
    }

    ~Initailizer_List()
    {

    }
};

enum class Json_Type
{
    jsonTypeNull,
    jsonTypeInt,
    jsonTypeLong,
    jsonTypeDouble,
    jsonTypeBool,
    jsonTypeString,
    jsonTypeArray,
    jsonTypeObject
};

struct Json_Node
{
    Json_Type m_type;
    std::string m_key;
    std::string m_value;

    Json_Node(const char *key, const char *value) : m_type(Json_Type::jsonTypeString),
        m_key(key), m_value(value)
    {

    }

    Json_Node(const char* key, const double value) : m_type(Json_Type::jsonTypeDouble),
        m_key(key), m_value(std::to_string(value))
    {

    }

    ~Json_Node()
    {

    }
};

class Json
{
private:
    std::vector<Json_Node> m_nodes;
    static Json m_json;

public:
    static Json& array(std::initializer_list<Json_Node> nodes)
    {
        m_json.m_nodes.clear();
        m_json.m_nodes.insert(m_json.m_nodes.end(), nodes.begin(), nodes.end());

        return m_json;
    }
};

Json Json::m_json;

int
main()
{
    Initailizer_List l1{123, 23, 4, 5, 1, 3213, 53};

    l1.print();

    // 等同于 Json array_not_object = Json::array({{"TYPE", "USD"}, {"VALUE", 42}});
    Json array_not_object = Json::array({Json_Node{"TYPE", "USD"}, Json_Node{"VALUE", 42}});

    return 0;
}
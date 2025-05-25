#include <iostream>
#include <string>
#include <cassert>
#include "../include/dataStructures/hashMap.h"

#define TEST(name) void test_##name()
#define RUN_TEST(name)                                \
    std::cout << "Running test: " << #name << "... "; \
    test_##name();                                    \
    std::cout << "Passed!" << std::endl

TEST(constructor)
{
    hashMap<int, std::string> map;
    assert(map.size() == 0);
    assert(map.empty() == true);
}

TEST(add_and_get)
{
    hashMap<int, std::string> map;

    map.add(1, "one");
    map.add(2, "two");
    map.add(3, "three");

    assert(map.size() == 3);
    assert(map.empty() == false);

    assert(map.get(1) == "one");
    assert(map.get(2) == "two");
    assert(map.get(3) == "three");

    try
    {
        map.get(4);
        assert(false);
    }
    catch (const std::out_of_range &e)
    {
    }
}

TEST(update_values)
{
    hashMap<int, std::string> map;

    map.add(1, "one");
    map.add(2, "two");

    map.add(1, "ONE");
    map.add(2, "TWO");

    assert(map.size() == 2);

    assert(map.get(1) == "ONE");
    assert(map.get(2) == "TWO");
}

TEST(remove)
{
    hashMap<int, std::string> map;

    map.add(1, "one");
    map.add(2, "two");
    map.add(3, "three");

    bool removed = map.remove(2);
    assert(removed == true);
    assert(map.size() == 2);

    assert(map.contains(1) == true);
    assert(map.contains(2) == false);
    assert(map.contains(3) == true);

    removed = map.remove(4);
    assert(removed == false);
    assert(map.size() == 2);
}

TEST(clear)
{
    hashMap<int, std::string> map;

    map.add(1, "one");
    map.add(2, "two");

    map.clear();

    assert(map.size() == 0);
    assert(map.empty() == true);
    assert(map.contains(1) == false);
    assert(map.contains(2) == false);
}

TEST(rehash)
{
    hashMap<int, std::string> map(5); 

    for (int i = 0; i < 10; i++)
    {
        map.add(i, std::to_string(i));
    }

    for (int i = 0; i < 10; i++)
    {
        assert(map.contains(i) == true);
        assert(map.get(i) == std::to_string(i));
    }

    assert(map.size() == 10);
}

TEST(string_keys)
{
    hashMap<std::string, int> map;

    map.add("one", 1);
    map.add("two", 2);
    map.add("three", 3);

    assert(map.get("one") == 1);
    assert(map.get("two") == 2);
    assert(map.get("three") == 3);

    bool removed = map.remove("two");
    assert(removed == true);
    assert(map.contains("two") == false);
}

TEST(collision_handling)
{
    hashMap<int, std::string> map(2);

    map.add(1, "one");
    map.add(3, "three");
    map.add(5, "five");

    assert(map.get(1) == "one");
    assert(map.get(3) == "three");
    assert(map.get(5) == "five");

    bool removed = map.remove(3);
    assert(removed == true);

    assert(map.get(1) == "one");
    assert(map.get(5) == "five");
    assert(map.contains(3) == false);
}

int main()
{
    std::cout << "Running hashMap tests..." << std::endl;

    RUN_TEST(constructor);
    RUN_TEST(add_and_get);
    RUN_TEST(update_values);
    RUN_TEST(remove);
    RUN_TEST(clear);
    RUN_TEST(rehash);
    RUN_TEST(string_keys);
    RUN_TEST(collision_handling);

    std::cout << "All tests passed!" << std::endl;
    return 0;
}
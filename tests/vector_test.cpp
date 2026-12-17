#include "myvector/vector.h"
#include <cassert>
#include <memory>
#include <string>

struct Item {
    static int alive;
    Item() { ++alive; }
    Item(const Item&) {
        if (alive == 3) throw std::runtime_error("Copy failed");
        ++alive;
    }
    ~Item() { --alive; }
};

int Item::alive = 0;

int main() {
    MyVector<int> v;
    assert(v.empty());
    for (int i = 0; i < 100; ++i) v.push_back(i);
    assert(v.capacity() == 128);
    v.resize(2);
    v.insert(0, 5);
    v.insert(2, 7);
    v.erase(1);
    v.insert(v.size(), 9);
    const auto& view = v;
    int sum = 0;
    for (int n : view) sum += n;
    assert(sum == 22 && view.at(1) == 7);
    v.resize(6);
    assert(v[5] == 0);
    try {
        v.at(v.size());
        assert(false);
    } catch (const std::out_of_range&) {}

    MyVector<std::string> words;
    words.push_back("hello");
    words.push_back(words[0]);
    auto copy = words;
    copy[0] = "bye";
    assert(words[0] == "hello" && words[1] == "hello");
    words = copy;
    auto moved = std::move(copy);
    assert(copy.empty() && moved[0] == "bye");
    words = std::move(moved);
    assert(moved.empty() && words.size() == 2);

    MyVector<std::unique_ptr<int>> pointers;
    pointers.push_back(std::make_unique<int>(42));
    pointers.reserve(5);
    assert(*pointers[0] == 42);

    MyVector<Item> items;
    items.resize(2);
    try {
        items.reserve(8);
        assert(false);
    } catch (const std::runtime_error&) {}
    assert(items.size() == 2 && Item::alive == 2);
    items.pop_back();
    assert(Item::alive == 1);
    items.clear();
    assert(Item::alive == 0);
}

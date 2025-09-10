#include <iostream>
#include <vector>
#include <future>
#include <algorithm>
#include <iterator>
#include <numeric>
#include <cstdlib>


template <typename Iterator, typename Func>
void parallel_for_each(Iterator first, Iterator last, Func f, std::size_t min_per_thread = 1000)
{
    auto length = std::distance(first, last);
    if (length <= 0) return;

    if (static_cast<std::size_t>(length) < min_per_thread) 
    {
        std::for_each(first, last, f);
    }
    else 
    {
        Iterator mid = first;
        std::advance(mid, length / 2);

        auto handle = std::async(std::launch::async,
            parallel_for_each<Iterator, Func>, first, mid, f, min_per_thread);

        parallel_for_each(mid, last, f, min_per_thread);

        handle.get();
    }
}


int main()
{
    std::vector<int> data(20);
    std::iota(data.begin(), data.end(), 1); 

    std::cout << "Before processing:\n";
    for (auto v : data) std::cout << v << " ";
    std::cout << "\n";

    parallel_for_each(data.begin(), data.end(),
        [](int& x) { x *= 2; }, 2); 

    std::cout << "After processing:\n";
    for (auto v : data) std::cout << v << " ";
    std::cout << "\n";

    return EXIT_SUCCESS;
}

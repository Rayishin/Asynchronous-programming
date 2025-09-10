#include <iostream>
#include <vector>
#include <thread>
#include <future>
#include <algorithm>
#include <cstdlib>


void find_min_index(const std::vector<int>& arr, int start, int end, std::promise<int> prom)
{
    int min_index = start;
    for (int i = start + 1; i < end; ++i) 
    {
        if (arr[i] < arr[min_index]) 
        {
            min_index = i;
        }
    }
    prom.set_value(min_index);
}


void selection_sort(std::vector<int>& arr)
{
    int n = arr.size();
    for (int i = 0; i < n - 1; ++i) 
    {
        std::promise<int> prom;
        std::future<int> fut = prom.get_future();
        
        std::thread t(find_min_index, std::cref(arr), i, n, std::move(prom));
        
        int min_index = fut.get();
        t.join();

        if (min_index != i) 
        {
            std::swap(arr[i], arr[min_index]);
        }
    }
}


int main()
{
    std::vector<int> arr = { 64, 25, 12, 22, 11 };

    std::cout << "The original array: ";
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";

    selection_sort(arr);

    std::cout << "Sorted array: ";
    for (int x : arr) std::cout << x << " ";
    std::cout << "\n";

    return EXIT_SUCCESS;
}


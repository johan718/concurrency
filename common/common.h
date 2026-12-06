#include <cstdint>
#include <iostream>
#include <syncstream>
#include <thread>

using std::cout;
using std::endl;
using std::osyncstream;
using std::thread;

struct func 
{
    const uint32_t COUNT = 10'000'000;
    int i;
    func(int i_) : i(i_) {}

    void operator() () const
    {
        for (uint32_t j = 0; j < COUNT; ++j)
        {
            // Use osyncstream to ensure that the output from different threads does not interleave
            if (j == COUNT - 1)
                std::osyncstream(std::cout) << "thread " << i  << ": count = " << j << '\n';
        }

        std::osyncstream(std::cout) << "thread " << i << ", ID " << std::this_thread::get_id() << ": completed\n";
    }
};
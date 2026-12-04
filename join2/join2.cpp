// Spawning and joining threads again
#include "../common/common.h"
#include <vector>

using std::vector;

int main()
{
    vector<thread> threads;
    for (uint8_t i = 0; i < 60; ++i)
    {
        threads.emplace_back(func(i));
    }
    
    for (auto& t : threads)
    {
        t.join();
    }
    osyncstream(std::cout) << "All threads joined in main()" << endl;
    return 0;
}

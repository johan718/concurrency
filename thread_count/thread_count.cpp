// Spawning and joining threads again, but smarter
#include "../common/common.h"
#include <vector>

using std::vector;

int main()
{
    vector<thread> threads;
    uint16_t hardware_threads = thread::hardware_concurrency();
    uint16_t max_threads = (hardware_threads != 0) ? (hardware_threads - 1) : 2;
    
    for (uint8_t i = 0; i < max_threads; ++i)
    {
        threads.emplace_back(func(i));
    }

    osyncstream(std::cout) << "Spawned " << max_threads << " threads in main()" << endl;
    
    uint16_t thread_count = 0;
    for (auto& t : threads)
    {
        osyncstream(std::cout) << "\nJoining thread " << thread_count++ << ", ID " << t.get_id() << endl;
        t.join();
    }

    osyncstream(std::cout) << "\n-> All " << max_threads << " threads joined in main() thread, ID "
        << std::this_thread::get_id() << endl;
        
    return 0;
}

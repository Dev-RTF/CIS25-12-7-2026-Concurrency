#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

// use threads to count to 4 million way faster than just a for loop
long long counter = 0;
std::mutex counterMutex;

void countUp() {
    for (int i = 0; i < 1000000; i++) {
        // prevent race conditions
        std::lock_guard<std::mutex> guard(counterMutex); // no one else can access this code until the lock is "destroyed" (code finishes, out of scope...) caveat is that all other threads are waiting for this one to finish in order for them to continue
        counter++;

        // 1st thread 1. Read counter (0)
        // 1st thread 2. Add one (0 + 1 = 1)
        // 2nd thread 1. Read counter (0)
        // 1st thread 3. Write back to memory (1)
        // 2nd thread 2. Add one (0 + 1 = 1)
        // 2nd thread 3. Write back to memory (1)
        
        // Race condition
        // the 2nd thread is reading before the 1st thread is done, so the 2nd thread can read counter as 0, the output's always different
    }
}

// void firstToSecond() {
//     std::lock_guard<std::mutex> one(firstMutex);
//     std::lock_guard<std::mutex> two(secondMutex);
//     first = first - 1;
//     second = second + 1;
// }

// void secondToFirst() {
//     std::lock_guard<std::mutex> one(secondMutex);
//     std::lock_guard<std::mutex> two(firstMutex);
//     second = second - 1;
//     first = first + 1;
// }

/*
Deadlock
1. Thead 1 gets 1st mutex
2. Thread 2 gets 2nd mutex
3a. Thread 1 is waiting on 2nd mutex
3b. Thead 2 is waitinf on 1st mutex to continue
*/

/*
Deadlock ("fix")
1. Thead 1 gets 1st mutex
2. Thread 2 tries to get 1st mutex but fails
3a. Thread 1 is waiting on 2nd mutex
3b. Thead 2 is waitinf on 1st mutex to continue
*/
int main() {
    std::vector<std::thread> threads;
    for (int i = 0; i < 4; i++) {
        threads.push_back(std::thread(countUp));
    }
    for (std::size_t i = 0; i < threads.size(); i++) {
        threads[i].join();
    }
    std::cout << "expected 4000000\n";
    std::cout << "counted  " << counter << "\n";
}

// void sayHello() {
//     std::cout << "Hello from a second thread\n";
// }

// int main() {
//     std::thread second(sayHello);
//     second.join(); // run sayHello on another thread, then rejoin to the main thread
//     std::cout << "The second thread has finished\n";
// }


// long long totals[4] = {0, 0, 0, 0};

// void addRange(int slot, long long first, long long last) {
//     long long sum = 0;
//     for (long long n = first; n <= last; n++) {
//         sum = sum + n;
//     }
//     totals[slot] = sum;
// }

// int main() {
//     std::vector<std::thread> threads;
//     for (int i = 0; i < 4; i++) {
//         long long first = i * 1000000LL + 1;
//         threads.push_back(std::thread(addRange, i, first, first + 999999));
//     }
//     for (std::size_t i = 0; i < threads.size(); i++) {
//         threads[i].join();
//     }

//     long long total = 0;
//     for (int i = 0; i < 4; i++) {
//         std::cout << "thread " << i << " added " << totals[i] << "\n";
//         total = total + totals[i];
//     }
//     std::cout << "total " << total << "\n";
// }
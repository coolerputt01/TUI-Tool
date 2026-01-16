/* Non-blocking Input for any TUI in C++ */

#include <iostream>
#include <thread>
#include <mutex>
#include <deque>
#include <queue>
#include <atomic>

std::atomic<bool> running = 1;
std::mutex mtx;
std::deque<char> inputQueue;

void inputThread(){
    while(running){
        char c;
        c = std::cin.get();
        std::lock_guard lock(mtx);
        inputQueue.push_back(c);
    }
}

void processInput(){
    std::thread t(inputThread);

    while(running){
        while(!inputQueue.empty()){
            mtx.lock();
            char inpt = inputQueue.front();
            std::cout<<"Key Pressed: "<<inpt<<"\n";
            inputQueue.pop_front();
            if(inpt == 'q' || inpt == 8) running = false;
            mtx.unlock();
        }
    }
    t.join();
    
}

int main(){
    std::cout<<"q - to quit.\n";
    processInput();
    return 0;
}
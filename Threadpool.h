#pragma once

#include <iostream>
#include "ThreadSafeQueue.h"
#include<thread>
#include<condition_variable>
#include<mutex>
#include<vector>
#include<stdlib.h>
#include <chrono>
#include<atomic>
#include <algorithm>

using namespace std;
using namespace std::chrono;

class Task
{
    int m_data;
    public:
        int getData(){return m_data;}
        void setData(int data = 10)
        {
            m_data = data;
        }
        Task(){}
        explicit Task(int data):m_data(data)
        {}
        int performTask()
        {
            cout<< m_data << endl;
            std::this_thread::sleep_for(std::chrono::seconds(1));
            return m_data;
        }
};

template<typename T>
class ThreadPool
{
    vector<std::thread> m_workerThread;
    std::chrono::time_point<std::chrono::high_resolution_clock> start;
    ThreadSafeQueue<T> m_jobQueue;
    condition_variable m_cond;
    std::mutex  m_mutex;
    int m_threadCount;
    std::atomic<bool> m_killAll;
    void doWork();
public:
    ThreadPool(int count = 5);
    
    void insertJob(const T & task);
    
    ~ThreadPool();

};
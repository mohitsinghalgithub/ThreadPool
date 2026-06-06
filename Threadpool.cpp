#include "Threadpool.h"
#include <functional>
template<typename T>
ThreadPool<T>::ThreadPool(int count):m_threadCount(count)
{
    start = high_resolution_clock::now();
    m_workerThread.reserve(count);
    for(int i = 0;i < count; i++)
    {
        m_workerThread.emplace_back(std::thread(&ThreadPool::doWork, this));
    }
}

template<typename T>
void ThreadPool<T>::doWork()
{
    while(true)
    {
        T task;
        bool isPopFlag = m_jobQueue.pop(task);

        if(!isPopFlag)
            break;
        int result = task.performTask();
        
    }
}

template<typename T>
void ThreadPool<T>::insertJob(const T & task)
{
    m_jobQueue.push(task);
}

template<typename T>
ThreadPool<T>::~ThreadPool()
{
    m_jobQueue.stop();
    
    for(auto &threadObj : m_workerThread)
    {
        if(threadObj.joinable())
            threadObj.join();
    }

    cout << "Time taken by function: "
         << duration_cast<microseconds>(high_resolution_clock::now() - start).count() * 0.001 << " seconds" << endl;
}

int main()
{
   
    ThreadPool<Task> pool(5);

    for(int i=0; i < 10; i++)
        pool.insertJob(Task(i));
    cout<<"mail thread contnue to execute: " << std::endl;
    return 0;
}





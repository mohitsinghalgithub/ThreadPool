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
        unique_lock<mutex> ul(m_mutex);
        m_cond.wait(ul, [&] () {
            return m_jobQueue.size() > 0 || (m_killAll && m_jobQueue.empty());
            });
        
        if(m_killAll && m_jobQueue.empty())
            return;
        
        T task;
        bool isPopFlag = m_jobQueue.pop(task);
        ul.unlock();
        if(isPopFlag)
            task.performTask();
    }
}

template<typename T>
void ThreadPool<T>::insertJob(const T & task)
{
    {
        lock_guard<mutex> queueLock(m_mutex);
        m_jobQueue.push(task);
    }
    m_cond.notify_one();
}

template<typename T>
ThreadPool<T>::~ThreadPool()
{
    m_killAll = true;
    m_cond.notify_all();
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
    
    return 0;
}





#pragma once

#include<iostream>
#include<queue>
#include<mutex>
#include<condition_variable>
#include<atomic>
using namespace std;

template<typename T>
class ThreadSafeQueue
{
    queue<T> m_queue;
    mutex m_xt;
    condition_variable m_cv;
    std::atomic<bool> m_stop;

public:
    ThreadSafeQueue(){m_stop = false;}
    void push(T && data)
    {
        {
            scoped_lock<mutex> lock(m_xt);
            m_queue.emplace(std::move(data));
        }
        m_cv.notify_one();
    }

    void push(const T & data)
    {
        {
            scoped_lock<mutex> lock(m_xt);
            m_queue.emplace(data);
        }
        m_cv.notify_one();
    }

    int size()
    {
        scoped_lock<mutex> lock(m_xt);
        return m_queue.size();
    }

    bool empty()
    {
        scoped_lock<mutex> lock(m_xt);
        return m_queue.empty();
    }

    bool pop( T & data)
    {
        unique_lock<std::mutex> ul(m_xt);
        m_cv.wait(ul, [&]() { return (m_stop || !m_queue.empty());});
        
        if(m_stop && m_queue.empty())
            return false;
        data = std::move(m_queue.front());
        m_queue.pop();
        return true;
    }

    void stop()
    {
        m_stop = true;
        m_cv.notify_all();
    }
};
// A buffer to store jobs that will work as a queue
// This buffer must be thread safe

#include "Buffer.hpp"

using namespace std;

Buffer::Buffer(size_t size)
{
    this->maxSize = size;
    if (pthread_mutex_init(&this->mutex, NULL))
        handle_error_exit("mutex init");

    if (pthread_cond_init(&this->cond_empty, NULL))
        handle_error_exit("cond init");

    if (pthread_cond_init(&this->cond_full, NULL))
        handle_error_exit("cond init");

    this->alive = true;
}

Buffer::~Buffer()
{
    // Destroy all the mutexes
    pthread_mutex_destroy(&this->mutex);
    pthread_cond_destroy(&this->cond_empty);
    pthread_cond_destroy(&this->cond_full);
}

bufferStatus Buffer::addData(void *data)
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, addData_exit);

    if (!this->alive)
        set_status_and_jump(status, BUFFER_DEAD, addData_exit);

    // Check if the buffer is full
    if (this->buf.size() == this->maxSize)
        set_status_and_jump(status, BUFFER_FULL, addData_exit);

    this->buf.push_back(data);

    // Signal that the buffer is not empty anymore
    pthread_cond_signal(&this->cond_empty);

addData_exit:

    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;
}

bufferStatus Buffer::waitNoFull()
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, waitNoFull_exit);

    while (this->buf.size() == this->maxSize && this->alive)
    {
        pthread_cond_wait(&this->cond_full, &this->mutex);
        status = BUFFER_WAITED;
    }

    if (!this->alive)
        status = BUFFER_DEAD;
    
waitNoFull_exit:
    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;

}

bufferStatus Buffer::getData(void **data)
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, getData_exit);

    if (!this->alive)
        set_status_and_jump(status, BUFFER_DEAD, getData_exit);

    // Check if the buffer is empty
    if (this->buf.size() == 0)
        set_status_and_jump(status, BUFFER_EMPTY, getData_exit);

    *data = this->buf.front();
    this->buf.erase(this->buf.begin());

    // Signal that the buffer is not full anymore
    pthread_cond_signal(&this->cond_full);

getData_exit:

    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;
}

bufferStatus Buffer::checkForData()
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, checkForData_exit);

    while (this->buf.size() == 0 && this->alive)
    {
        pthread_cond_wait(&this->cond_empty, &this->mutex);
        status = BUFFER_WAITED;
    }

    if (!this->alive)
        status = BUFFER_DEAD;

checkForData_exit:

    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;
}

size_t Buffer::getSize()
{
    return this->buf.size();
}

bufferStatus Buffer::applyToAll(void (*func)(void *, void *), void *arg)
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, applyToAll_exit);

    for (size_t i = 0; i < this->buf.size(); i++)
    {
        try
        {
            func(this->buf[i], arg);
        }
        catch (...)
        {
            Logger::error("Error applying function to buffer");
            set_status_and_jump(status, BUFFER_FAIL, applyToAll_exit);
        }
    }

applyToAll_exit:

    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;
}

bool Buffer::isAlive()
{
    bool alive;
    pthread_mutex_lock(&this->mutex);
    alive = this->alive;
    pthread_mutex_unlock(&this->mutex);
    return alive;
}

bufferStatus Buffer::find(void *value, void **data, bool (*cmp)(void *, void *))
{
    bufferStatus status = BUFFER_OK;

    // Lock the mutex
    if (pthread_mutex_lock(&this->mutex))
        set_status_and_jump(status, BUFFER_FAIL, find_exit);

    for (auto it = this->buf.begin(); it != this->buf.end(); it++)
    {
        if (cmp(*it, value))
        {
            *data = *it;
            this->buf.erase(it);
            set_status_and_jump(status, BUFFER_OK, find_exit);
        }
    }

    set_status_and_jump(status, BUFFER_EMPTY, find_exit);

find_exit:

    // Unlock the mutex
    if (pthread_mutex_unlock(&this->mutex))
        return BUFFER_FAIL;

    return status;
}

void Buffer::kill()
{
    pthread_mutex_lock(&this->mutex);

    this->alive = false;
    
    pthread_cond_broadcast(&this->cond_empty);
    
    pthread_cond_broadcast(&this->cond_full);
    
    pthread_mutex_unlock(&this->mutex);
}
#include <iostream>
#include <pthread.h>
#include <unistd.h>

bool ready = false;

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond1 = PTHREAD_COND_INITIALIZER;

// Функция потока-поставщика
void* provider(void* arg) {
    while (true) {
        pthread_mutex_lock(&lock);

        if (ready) {
            pthread_mutex_unlock(&lock);
            continue;
        }

        ready = true;
        std::cout << "Provider: Event sent!" << std::endl;

        pthread_cond_signal(&cond1);
        pthread_mutex_unlock(&lock);

        sleep(1);
    }
    return nullptr;
}

// Функция потока-потребителя
void* consumer(void* arg) {
    while (true) {
        pthread_mutex_lock(&lock);
        while (!ready) {
            std::cout << "Consumer: Waiting for event..." << std::endl;
            pthread_cond_wait(&cond1, &lock);
        }

        std::cout << "Consumer: Event received!" << std::endl;

        ready = false;
        pthread_mutex_unlock(&lock);
    }
    return nullptr;
}

int main() {
    pthread_t provider_thread, consumer_thread;

    pthread_create(&provider_thread, nullptr, provider, nullptr);
    pthread_create(&consumer_thread, nullptr, consumer, nullptr);

    pthread_join(provider_thread, nullptr);
    pthread_join(consumer_thread, nullptr);

    return 0;
}

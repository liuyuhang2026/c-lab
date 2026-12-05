#include <rtthread.h>
#include <stdio.h>

static struct rt_semaphore sem;
static struct rt_thread producer;
static struct rt_thread consumer;
static char p_stack[2048];
static char c_stack[2048];
static int data = 0;

void producer_entry(void *param) {
    int count = 0;
    while (1) {
        data = count++;
        printf("Producer: data = %d\n", data);
        rt_sem_release(&sem);  // 释放信号量（绿灯）
        rt_thread_mdelay(500);
    }
}

void consumer_entry(void *param) {
    while (1) {
        rt_sem_take(&sem, RT_WAITING_FOREVER);  // 等待信号量（红灯）
        printf("Consumer: got data = %d\n", data);
    }
}

int main(void) {
    rt_sem_init(&sem, "sem", 0, RT_IPC_FLAG_FIFO);
    
    rt_thread_init(&producer, "p", producer_entry, RT_NULL,
                   p_stack, sizeof(p_stack), 10, 10);
    rt_thread_init(&consumer, "c", consumer_entry, RT_NULL,
                   c_stack, sizeof(c_stack), 10, 10);
    rt_thread_startup(&producer);
    rt_thread_startup(&consumer);
    
    while (1) rt_thread_mdelay(1000);
    return 0;
}

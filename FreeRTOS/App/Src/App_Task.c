//App_Task.c

#include "App_Task.h"

// 启动任务相关
#define START_TASK_NAME "startTask"
#define START_TASK_STACK_DEPTH 128
#define START_TASK_PRIORITY 10
TaskHandle_t startTaskHandle;

// task1相关
#define TASK1_NAME "TASK1"
#define TASK1_STACK_DEPTH 128
#define TASK1_PRIORITY 10
TaskHandle_t task1Handle;

// task2相关
#define TASK2_NAME "TASK2"
#define TASK2_STACK_DEPTH 128
#define TASK2_PRIORITY 10
TaskHandle_t task2Handle;

// 启动任务执行函数
void App_Task_StartTaskFunc(void *args);
// 任务1执行函数
void App_Task_Task1Func(void *args);
// 任务2执行函数
void App_Task_Task2Func(void *args);


void App_Task_Start(void)
{

    // 1、创建一个启动任务[ 用于创建其他任务 ]
    xTaskCreate(App_Task_StartTaskFunc, // 任务执行函数
                START_TASK_NAME,        // 任务名称
                START_TASK_STACK_DEPTH, // 任务堆栈大小
                NULL,                   // 传递给任务执行函数的参数
                START_TASK_PRIORITY,    // 任务优先级
                &startTaskHandle);
    // 2、启动任务调度器
    vTaskStartScheduler();
}

/**
 * @brief 启动任务执行函数
 *
 * @param args
 */
void App_Task_StartTaskFunc(void *args)
{
    printf("启动任务开始调度...");

    // 创建Task1
    xTaskCreate(App_Task_Task1Func, // 任务执行函数
                TASK1_NAME,         // 任务名称
                TASK1_STACK_DEPTH,  // 任务堆栈大小
                NULL,               // 传递给任务执行函数的参数
                TASK1_PRIORITY,     // 任务优先级
                &task1Handle);

    // 创建Task2
    xTaskCreate(App_Task_Task2Func, // 任务执行函数
                TASK2_NAME,         // 任务名称
                TASK2_STACK_DEPTH,  // 任务堆栈大小
                NULL,               // 传递给任务执行函数的参数
                TASK2_PRIORITY,     // 任务优先级
                &task2Handle);

    // 删除
    vTaskDelete(NULL);
}

// 任务1执行函数
void App_Task_Task1Func(void *args)
{

    printf("task1开始调度...");

    while (1)
    {
        printf("task1正在执行..");
        vTaskDelay(500);
    }
}
// 任务2执行函数
void App_Task_Task2Func(void *args)
{

    printf("task2开始调度...");

    while (1)
    {
        printf("task2正在执行..");
        vTaskDelay(500);
    }
}



/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "application.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */

/* USER CODE END Variables */
/* Definitions for led1Task */
osThreadId_t led1TaskHandle;
const osThreadAttr_t led1Task_attributes = {
  .name = "led1Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for led2Task */
osThreadId_t led2TaskHandle;
const osThreadAttr_t led2Task_attributes = {
  .name = "led2Task",
  .stack_size = 128 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for commandTask */
osThreadId_t commandTaskHandle;
const osThreadAttr_t commandTask_attributes = {
  .name = "commandTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for processTask */
osThreadId_t processTaskHandle;
const osThreadAttr_t processTask_attributes = {
  .name = "processTask",
  .stack_size = 384 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for queryTask */
osThreadId_t queryTaskHandle;
const osThreadAttr_t queryTask_attributes = {
  .name = "queryTask",
  .stack_size = 192 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for processTaskv2 */
osThreadId_t processTaskv2Handle;
const osThreadAttr_t processTaskv2_attributes = {
  .name = "processTaskv2",
  .stack_size = 256 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */

/* USER CODE END FunctionPrototypes */

void vLed1_Task(void *argument);
void vLed2_Task(void *argument);
void vCommand_Task(void *argument);
void vProcess_Task(void *argument);
void vQuery_Task(void *argument);
void v2Process_Task(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  AppQueuesInit();
  /* USER CODE END Init */

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of led1Task */
  led1TaskHandle = osThreadNew(vLed1_Task, NULL, &led1Task_attributes);

  /* creation of led2Task */
  led2TaskHandle = osThreadNew(vLed2_Task, NULL, &led2Task_attributes);

  /* creation of commandTask */
  commandTaskHandle = osThreadNew(vCommand_Task, NULL, &commandTask_attributes);

  /* creation of processTask */
  processTaskHandle = osThreadNew(vProcess_Task, NULL, &processTask_attributes);

  /* creation of queryTask */
  queryTaskHandle = osThreadNew(vQuery_Task, NULL, &queryTask_attributes);

  /* creation of processTaskv2 */
  processTaskv2Handle = osThreadNew(v2Process_Task, NULL, &processTaskv2_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* add threads, ... */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_vLed1_Task */
/**
  * @brief  Function implementing the led1Task thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_vLed1_Task */
__weak void vLed1_Task(void *argument)
{
  /* USER CODE BEGIN vLed1_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vLed1_Task */
}

/* USER CODE BEGIN Header_vLed2_Task */
/**
* @brief Function implementing the led2Task thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_vLed2_Task */
__weak void vLed2_Task(void *argument)
{
  /* USER CODE BEGIN vLed2_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vLed2_Task */
}

/* USER CODE BEGIN Header_vCommand_Task */
/**
* @brief Function implementing the commandTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_vCommand_Task */
__weak void vCommand_Task(void *argument)
{
  /* USER CODE BEGIN vCommand_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vCommand_Task */
}

/* USER CODE BEGIN Header_vProcess_Task */
/**
* @brief Function implementing the processTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_vProcess_Task */
__weak void vProcess_Task(void *argument)
{
  /* USER CODE BEGIN vProcess_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vProcess_Task */
}

/* USER CODE BEGIN Header_vQuery_Task */
/**
* @brief Function implementing the queryTask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_vQuery_Task */
__weak void vQuery_Task(void *argument)
{
  /* USER CODE BEGIN vQuery_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END vQuery_Task */
}

/* USER CODE BEGIN Header_v2Process_Task */
/**
* @brief Function implementing the processTaskv2 thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_v2Process_Task */
__weak void v2Process_Task(void *argument)
{
  /* USER CODE BEGIN v2Process_Task */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END v2Process_Task */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

/* USER CODE END Application */


/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "main.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include "stm32f4xx_hal.h"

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
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;
TIM_HandleTypeDef htim4;

UART_HandleTypeDef huart2;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
static void MX_TIM2_Init(void);
static void MX_TIM3_Init(void);
static void MX_TIM4_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

#define UART_BUFFER_SIZE 120
char UART_Buffer[UART_BUFFER_SIZE+1];

void UART_Tx_String(char*string)
{
	uint8_t index = 0;
	while((index<UART_BUFFER_SIZE)&&(string[index]!=0))
	{
		index+=1;
	}
	HAL_UART_Transmit(&huart2,(uint8_t*)string,index,5000);
}

#define IR_BUFFER_SIZE 34
uint32_t IR_Buffer[IR_BUFFER_SIZE];
uint32_t IR_data_available=0;
uint32_t IR_Buffer_index=0;
uint32_t IR_address;
uint32_t IR_command;


void IR_Start(void)
{
	HAL_TIM_IC_Start_IT(&htim3,TIM_CHANNEL_1);
	IR_data_available=0;
	IR_Buffer_index=0;
}

void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef*htim)
{
	if(htim==&htim3)
	{
		IR_Buffer[IR_Buffer_index++]=HAL_TIM_ReadCapturedValue(htim,TIM_CHANNEL_1);
		if(IR_Buffer_index==IR_BUFFER_SIZE)
		{
			HAL_TIM_IC_Stop_IT(&htim3,TIM_CHANNEL_1);
			IR_data_available=1;
		}
	}
}

void IR_decode(void)
{
	uint8_t i=0,start=1;
	IR_address=0;
	IR_command=0;

	if((IR_Buffer[start]>((uint32_t)(0.9*9000)))&&(IR_Buffer[start]<((uint32_t)(1.1*9000))))
	{
		for(i=0;i<=7;i++)
		{
			IR_address=IR_address|(((uint8_t)(IR_Buffer[start+1+i]>((uint32_t)1650)))<<i);
			IR_command=IR_command|(((uint8_t)(IR_Buffer[start+17+i]>((uint32_t)1650)))<<i);
		}
	}

}


#define DO_note(octave) (262*(1<<(octave-4)))
#define DOd_note(octave) (277*(1<<(octave-4)))
#define RE_note(octave) (294*(1<<(octave-4)))
#define REd_note(octave) (311*(1<<(octave-4)))
#define MI_note(octave) (330*(1<<(octave-4)))
#define FA_note(octave) (349*(1<<(octave-4)))
#define FAd_note(octave) (370*(1<<(octave-4)))
#define SOL_note(octave) (392*(1<<(octave-4)))
#define SOLd_note(octave) (415*(1<<(octave-4)))
#define LA_note(octave) (440*(1<<(octave-4)))
#define LAd_note(octave) (466*(1<<(octave-4)))
#define SI_note(octave) (494*(1<<(octave-4)))
#define REST(octave) (0) // SILENCE = PAUSE

typedef struct note
{
    uint32_t tone;
    uint32_t length;
} Note_TypeDef;

#define SIZE_Buon_Compleanno 25
Note_TypeDef Buon_Compleanno[SIZE_Buon_Compleanno] =
{
		{DO_note(5),350}, {DO_note(5),100}, {RE_note(5),500}, {DO_note(5),500},
		    {FA_note(5),500}, {MI_note(5),900}, {RE_note(5),500}, {DO_note(5),500},
		    {SOL_note(5),500}, {FA_note(5),900}, {FA_note(5),500}, {MI_note(5),100},
		    {RE_note(5),500}, {DO_note(5),500}, {SOL_note(5),500}, {FA_note(5),900},
		    {FA_note(5),500}, {MI_note(5),100}, {RE_note(5),500}, {DO_note(5),500},
		    {LA_note(5),500}, {SOL_note(5),1200}
};


#define scr 110
#define crm scr<<1
#define smn crm<<1
#define mnm smn<<1

#define SIZE_Inno_mameli 100
Note_TypeDef Inno_mameli[SIZE_Inno_mameli] =
{
    {RE_note(5),smn}, {RE_note(5),crm}, {MI_note(5),scr}, {RE_note(5),mnm}, {SI_note(5),smn},
    {SI_note(5),crm}, {DO_note(6),scr}, {SI_note(5),mnm}, {SI_note(5),smn},
    {RE_note(6),crm}, {DO_note(6),scr}, {SI_note(5),mnm}, {LA_note(5),smn}, {SI_note(5),crm},
    {LA_note(5),scr}, {SOL_note(5),mnm},

    {RE_note(5),smn}, {RE_note(5),crm}, {MI_note(5),scr}, {RE_note(5),mnm}, {SI_note(5),smn},
    {SI_note(5),crm}, {DO_note(6),scr}, {SI_note(5),mnm}, {SI_note(5),smn},
    {RE_note(6),crm}, {DO_note(6),scr}, {SI_note(5),mnm}, {LA_note(5),smn}, {SI_note(5),crm},
    {LA_note(5),scr}, {SOL_note(5),mnm},

    {SI_note(5), smn}, {SI_note(5), smn}, {FAd_note(5),mnm}, {SOL_note(5),crm}, {LA_note(5),scr},
    {SOL_note(5),crm}, {FAd_note(5),scr}, {MI_note(5),mnm}, {SOL_note(5),smn},
    {FAd_note(5),crm}, {SOL_note(5),scr}, {LA_note(5),mnm}, {RE_note(5),smn}, {SI_note(5),mnm},
    {DO_note(6), smn},

    {RE_note(5),smn}, {RE_note(5),crm}, {MI_note(5),scr}, {RE_note(5),mnm}, {SI_note(5),smn},
    {SI_note(5),crm}, {DO_note(6),scr}, {SI_note(5),mnm}, {SI_note(5),smn},
    {RE_note(6),crm}, {DO_note(6),scr}, {SI_note(5),smn}, {RE_note(6),crm},
    {LA_note(5),crm}, {RE_note(6),crm}, {SOL_note(5),mnm},
    {SOL_note(5),scr}, {SOL_note(5),scr}, {SOL_note(5),mnm},
    {SOL_note(5),scr}, {SOL_note(5),scr}, {SOL_note(5),mnm},
    {SOL_note(5),scr}, {SOL_note(5),scr}, {SOL_note(5),scr},
    {SOLd_note(5),crm}, {LA_note(5),crm}, {SI_note(5),crm}, {DO_note(6), mnm},

    {MI_note(5),scr}, {MI_note(5),smn}, {MI_note(5),crm}, {RE_note(5),scr},
    {FA_note(5),smn}, {MI_note(5),crm}, {SOL_note(5),scr}, {SOL_note(5),smn}, {FAd_note(5),crm},
    {SOL_note(5),scr}, {SI_note(5),smn}, {LA_note(5),crm}, {LA_note(5),scr}, {LA_note(5),crm},
    {SI_note(5),scr}, {DO_note(6),crm}, {RE_note(6),scr}, {MI_note(6),smn},
    {MI_note(6),crm}, {MI_note(6),scr}, {RE_note(6),smn}, {RE_note(6),crm}, {RE_note(6),scr},
    {DO_note(6),mnm}
};

Note_TypeDef *Music_Melody;
    uint32_t Music_Size;
    uint32_t Music_NoteN;
    uint32_t Music_ON=0;
    uint32_t stop=0;

    void Play_Note(void)
    {
         uint32_t Note_Period;
         uint32_t Semi_Period;
         uint32_t Note_Freq;
         uint32_t Note_Dur;
         uint32_t Note_Del;

         if(Music_NoteN<Music_Size && stop==0)
         {
              Music_ON=1;
              Note_Freq=Music_Melody[Music_NoteN].tone;
              Note_Dur=Music_Melody[Music_NoteN].length;
              Note_Del=20;

              if(Note_Freq>0)
              {
                   if(Note_Freq>20000) {Note_Freq=20000;}
                   else if(Note_Freq<20) {Note_Freq=20;}

                   Note_Period=(uint32_t)(1000000)/((float)Note_Freq);
                   Semi_Period=Note_Period/2;
              }
              else
              {
                   Note_Period=1;
                   Semi_Period=0;
              }


              __HAL_TIM_SET_AUTORELOAD(&htim2,Note_Period);
              __HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1,Semi_Period);
              __HAL_TIM_SET_COUNTER(&htim2,Note_Period);
              __HAL_TIM_SET_AUTORELOAD(&htim4,10*(Note_Dur+Note_Del));
              __HAL_TIM_SET_COMPARE(&htim4,TIM_CHANNEL_1,10*Note_Del);

              HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
              __HAL_TIM_ENABLE_IT(&htim4,TIM_IT_UPDATE);
              HAL_TIM_PWM_Start(&htim4,TIM_CHANNEL_1);

              Music_NoteN++;
         }
         else
         {
             Music_ON=0;
             __HAL_TIM_SET_COUNTER(&htim2,__HAL_TIM_GET_AUTORELOAD(&htim2));

             HAL_TIM_PWM_Stop(&htim2,TIM_CHANNEL_1);
             HAL_TIM_PWM_Stop(&htim4,TIM_CHANNEL_1);
         }
    }


    void Play_Start(void)
    {
          htim4.Instance->CR1 &= ~ TIM_CR1_ARPE;
          htim4.Instance->CCMR1 &= ~ TIM_CCMR1_OC1PE;

          Music_NoteN=0;
          Play_Note();

    }

    void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
    {
       if(htim==&htim4)
       {
           Play_Note();
       }
    }

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  /* USER CODE BEGIN 2 */
  IR_Start();
  __HAL_TIM_ENABLE_IT(&htim4,TIM_IT_UPDATE);

  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */

	  if(IR_data_available==1)
	  {
	  	IR_Start();
	  	IR_decode();
	  	HAL_Delay(100);
	  	if(IR_command==2)
	  	{
	  		stop=1;
	  	}
	  }

	  if(Music_ON!=1){
		  stop=0;
		  sprintf(UART_Buffer,"Press the corresponding number to select a song: \r\n [0] Italian National Anthem \r\n [1] Happy Birthday \r\n");
		  UART_Tx_String(UART_Buffer);
		  IR_Start();
		  while(IR_data_available==0);
		  IR_decode();
		  		         if (IR_command==4) {
		  		        	Music_Melody = Buon_Compleanno;
		  		        	Music_Size = SIZE_Buon_Compleanno;
		  		        	Play_Start();

		  		  	     } else if (IR_command==5) {
		  		  	    	Music_Melody = Inno_mameli;
		  		  	    	Music_Size = SIZE_Inno_mameli;
		  		  	    	Play_Start();
		  		  	     }
		  		  	     else
		  		  	     {
		  		  	    	sprintf(UART_Buffer,"Tasto errato \r\n");
		  		  	    	UART_Tx_String(UART_Buffer);
		  		  	        HAL_Delay(100);
		  		  	     }
	}

  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  __HAL_RCC_PWR_CLK_ENABLE();
  __HAL_PWR_VOLTAGESCALING_CONFIG(PWR_REGULATOR_VOLTAGE_SCALE2);

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSI;
  RCC_OscInitStruct.PLL.PLLM = 16;
  RCC_OscInitStruct.PLL.PLLN = 336;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV4;
  RCC_OscInitStruct.PLL.PLLQ = 7;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief TIM2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM2_Init(void)
{

  /* USER CODE BEGIN TIM2_Init 0 */

  /* USER CODE END TIM2_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_SlaveConfigTypeDef sSlaveConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM2_Init 1 */

  /* USER CODE END TIM2_Init 1 */
  htim2.Instance = TIM2;
  htim2.Init.Prescaler = 83;
  htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim2.Init.Period = 10;
  htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim2, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
  {
    Error_Handler();
  }
  sSlaveConfig.SlaveMode = TIM_SLAVEMODE_GATED;
  sSlaveConfig.InputTrigger = TIM_TS_ITR3;
  if (HAL_TIM_SlaveConfigSynchro(&htim2, &sSlaveConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM1;
  sConfigOC.Pulse = 5;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM2_Init 2 */

  /* USER CODE END TIM2_Init 2 */
  HAL_TIM_MspPostInit(&htim2);

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_SlaveConfigTypeDef sSlaveConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_IC_InitTypeDef sConfigIC = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 83;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 65535;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim3, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_IC_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sSlaveConfig.SlaveMode = TIM_SLAVEMODE_RESET;
  sSlaveConfig.InputTrigger = TIM_TS_TI1FP1;
  sSlaveConfig.TriggerPolarity = TIM_INPUTCHANNELPOLARITY_FALLING;
  sSlaveConfig.TriggerFilter = 0;
  if (HAL_TIM_SlaveConfigSynchro(&htim3, &sSlaveConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigIC.ICPolarity = TIM_INPUTCHANNELPOLARITY_FALLING;
  sConfigIC.ICSelection = TIM_ICSELECTION_DIRECTTI;
  sConfigIC.ICPrescaler = TIM_ICPSC_DIV1;
  sConfigIC.ICFilter = 0;
  if (HAL_TIM_IC_ConfigChannel(&htim3, &sConfigIC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief TIM4 Initialization Function
  * @param None
  * @retval None
  */
static void MX_TIM4_Init(void)
{

  /* USER CODE BEGIN TIM4_Init 0 */

  /* USER CODE END TIM4_Init 0 */

  TIM_ClockConfigTypeDef sClockSourceConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};
  TIM_OC_InitTypeDef sConfigOC = {0};

  /* USER CODE BEGIN TIM4_Init 1 */

  /* USER CODE END TIM4_Init 1 */
  htim4.Instance = TIM4;
  htim4.Init.Prescaler = 8399;
  htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim4.Init.Period = 65535;
  htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sClockSourceConfig.ClockSource = TIM_CLOCKSOURCE_INTERNAL;
  if (HAL_TIM_ConfigClockSource(&htim4, &sClockSourceConfig) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_TIM_PWM_Init(&htim4) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_OC1REF;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sConfigOC.OCMode = TIM_OCMODE_PWM2;
  sConfigOC.Pulse = 0;
  sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
  sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
  if (HAL_TIM_PWM_ConfigChannel(&htim4, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM4_Init 2 */

  /* USER CODE END TIM4_Init 2 */

}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{

  /* USER CODE BEGIN USART2_Init 0 */

  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */

  /* USER CODE END USART2_Init 1 */
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART2_Init 2 */

  /* USER CODE END USART2_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOH_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LD2_GPIO_Port, LD2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin : B1_Pin */
  GPIO_InitStruct.Pin = B1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(B1_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LD2_Pin */
  GPIO_InitStruct.Pin = LD2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LD2_GPIO_Port, &GPIO_InitStruct);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */

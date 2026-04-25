/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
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
#include "main.h"
#include "adc.h"
#include "iwdg.h"
#include "spi.h"
#include "tim.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "DRV_NRF24L01.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef enum
{
	ADC_UNINIT,
	ADC_TRIGGER_CONVERSION,
	ADC_START_CONVERSION,
	ADC_COMPLETE_CONVERSION,
	ADC_START_READING,
	ADC_READING_DONE
} ADC_State_t;
typedef enum
{
	ADC_IDLE = 0,
	ADC_START_SCAN_TRIGGER,
	ADC_SCANNING_CHANNEL,
	ADC_SCAN_DONE
} ADC_Start_Scan_t;
typedef struct
{
    // 12 bytes đầu cho ADC (uint16_t)
    uint16_t Controller1_x;
    uint16_t Controller1_y;
    uint16_t Controller2_x;
    uint16_t Controller2_y;
    uint16_t Controller3_x;
    uint16_t Controller3_y;

    // 4 bytes tiếp theo cho Button
    uint8_t  Button1_state;
    uint8_t  Button2_state;
    uint8_t  Button3_state;
    uint8_t  Button4_state;

    // 16 bytes còn lại để dành (Reserved) -> Tổng = 32 bytes
    uint8_t  Reserved[16];
} DataNrf24Struct_t;

typedef union {
    uint8_t           DataRev[32];
    DataNrf24Struct_t DataNrf24;
} DataPackage_t;
typedef enum
{
	NRF_IDLE,
	NRF_READY,
	NRF_SENDING,
	NRF_RECEVING,
	NRF_DONE
} NRF_State_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SAMPLE_NUMBER 5
#define ADC_FREQ 100 // 1ms ( 100 * 10us )
#define NRF24_FREQ 500 // 10ms ( 1000 * 10us )
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */
static void ADC_Manager();
static void ADC_Switch_Channel(uint32_t channel);
static void NRF24L01_Manager();
static void PrepareData();

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
volatile ADC_State_t      ADC_State      = ADC_UNINIT ;
volatile uint8_t          NumOfChan      = 0 ;
volatile uint16_t         ADC_ResultChannel[6] = {0} ;
volatile uint16_t         ADC_TmpResultChannle[6] = {0};
volatile ADC_Start_Scan_t ADC_Start_Scan = ADC_IDLE;
DataPackage_t             DataPackage;
volatile NRF_State_t      NRF_State;
volatile uint8_t          Flag = 0 ;
volatile uint8_t          Sampling_Counter = 0 ;
/* Setting for NRF24*/
NRF24L01_HandleTypedef Instance0 =
{
    .SPI_Instance = &hspi1,
    .ChipSelectPin = CHIP_Select_Pin,
    .ChipSelectPort = CHIP_Select_GPIO_Port,
    .InterruptPin = CHIP_Irq_Pin,
    .InterruptPort = CHIP_Irq_GPIO_Port,
    .ChipEnablePin = CHIP_Enable_Pin,
    .ChipEnablePort  = CHIP_Enable_GPIO_Port,
    .InterruptMode = TRUE,
    .NRF24L01_OutputPower = NRF24_MAX_POWER,
    .NRF24L01_AirDataDate = NRF24L01_1MBPS,
    .FrequencyChannel     = 120,
    .AutoRetransmitCount = 10,
    .AutoRetransmitDelay = 10,
	.DynamicPayloadEnable = FALSE,
	.PayloadWithAckEnable = FALSE,
	.State = NRF24_UNINIT,
    // Gán địa chỉ mặc định
    .RxAddressP0 = {0x11, 0x22, 0x33, 0x44, 0x55},
    .RxAddressP1 = {0x12, 0x13, 0x14, 0x15, 0x16},
	.RxAddressP2_5 = {0x15,0x16,0x17,0x18},
    .TxAddress   = {0x11, 0x22, 0x33, 0x44, 0x55}
};
uint8_t masterAddress0[5] = {0x11, 0x22, 0x33, 0x44, 0x55};

typedef enum {
	ADC_TIMER = 0,
	NRF24_TIMER,
	TIMER_MAX
} Timer_t;
static volatile uint16_t Timer_Manager[TIMER_MAX] ={0};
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
  MX_ADC1_Init();
  MX_SPI1_Init();
  MX_TIM1_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */
//  NVIC_EnableIRQ(EXTI9_5_IRQn);
  HAL_TIM_Base_Start_IT(&htim1);
  if(DRV_Nrf24l01Init(&Instance0) != STD_E_OK)
  {
	  Error_Handler(); // Nếu Init lỗi sẽ kẹt ở đây
  }
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  HAL_IWDG_Refresh(&hiwdg);
	  ADC_Manager();
	  NRF24L01_Manager();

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
  RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_LSI|RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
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
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV4;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV4;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
  {
    Error_Handler();
  }
  PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
  PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV2;
  if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
	HAL_TIM_Base_Stop_IT(htim);
	/* Interrupt 10 us */
	if (htim->Instance == TIM1)
	{
		if ( Timer_Manager[ADC_TIMER] > 0)
		{
			Timer_Manager[ADC_TIMER] -- ;
		}
		if ( Timer_Manager[NRF24_TIMER] > 0)
		{
			Timer_Manager[NRF24_TIMER] -- ;
		}
	}
    HAL_TIM_Base_Start_IT(htim);
}
void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
	static uint8_t counter = 10 ;
	uint8_t status = 0 ;
    if(GPIO_Pin == GPIO_PIN_7) // Kiểm tra đúng chân PB7
    {
    	status = DRV_Nrf24l01GetStatus(&Instance0);

		// 1. Kiểm tra gửi thành công (TX_DS - Bit 5)
		if ( (status & (1 << 5)) )
		{
			NRF_State = NRF_DONE;
			DRV_Nrf24l01ClearIRQ(&Instance0, (1 << 5));
		}

		// 2. Kiểm tra có dữ liệu mới (RX_DR - Bit 6)
		if ( (status & (1 << 6)) )
		{
			DRV_Nrf24l01ClearIRQ(&Instance0, (1 << 6));
		}

		// 3. QUAN TRỌNG: Kiểm tra lỗi quá hạn gửi (MAX_RT - Bit 4)
		if ( (status & (1 << 4)) )
		{
			DRV_Nrf24l01ClearIRQ(&Instance0, (1 << 4));
			// Có thể thêm lệnh Flush TX nếu muốn xóa gói tin lỗi khỏi bộ đệm
			// DRV_Nrf24l01FlushTx(&Instance0);
		}
		counter -- ;
		if ( counter == 0 )
		{
			HAL_GPIO_TogglePin(LED_STATUS_GPIO_Port, LED_STATUS_Pin);
			counter = 10 ;
		}
    }
    (void)status;
}
static void ADC_Switch_Channel(uint32_t channel_id)
{
    ADC_ChannelConfTypeDef sConfig = {0};
    // Lưu ý: Các hằng số ADC_CHANNEL_0, 1, 2... thực chất là 0, 1, 2...
    // nên truyền trực tiếp channel_id là hợp lệ.
    sConfig.Channel = channel_id;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}
static void ADC_Manager()
{
	uint8_t counter = 0 ;
	if( Timer_Manager[ADC_TIMER] == 0)
	{
		ADC_Start_Scan = ADC_START_SCAN_TRIGGER;
		Timer_Manager[ADC_TIMER] = ADC_FREQ;
	}
    switch (ADC_Start_Scan)
    {
    	case ADC_IDLE :
    		break ;
        case ADC_START_SCAN_TRIGGER:
            ADC_Start_Scan = ADC_SCANNING_CHANNEL;
            break;
        case ADC_SCANNING_CHANNEL:
        	/* Read 6 ADC Pin */
        	for ( counter = 0 ; counter < 6 ; counter ++)
        	{
        		ADC_Switch_Channel(counter);
        		HAL_ADC_Start(&hadc1);
				HAL_ADC_PollForConversion(&hadc1, 5);
				ADC_TmpResultChannle[counter] += HAL_ADC_GetValue(&hadc1);
				HAL_ADC_Stop(&hadc1);
        	}
        	/* Add sampling counter */
        	Sampling_Counter ++ ;
        	if ( Sampling_Counter >= SAMPLE_NUMBER)
        	{
        		Sampling_Counter = 0 ;
        		for ( counter = 0 ; counter < 6 ; counter ++)
        		{
        			ADC_ResultChannel[counter] = ADC_TmpResultChannle[counter] / SAMPLE_NUMBER ;
        			ADC_TmpResultChannle[counter] = 0 ;
        		}
        		/* Add to other state */
        		ADC_Start_Scan = ADC_SCAN_DONE;
        	}

        	break ;
        case ADC_SCAN_DONE:
            ADC_Start_Scan = ADC_IDLE;
            break;

        default: break;
    }
}
static void PrepareData()
{
	DataPackage.DataNrf24.Controller1_x =ADC_ResultChannel[0];
	DataPackage.DataNrf24.Controller1_y =ADC_ResultChannel[1];
	DataPackage.DataNrf24.Controller2_x =ADC_ResultChannel[2];
	DataPackage.DataNrf24.Controller2_y =ADC_ResultChannel[3];
	DataPackage.DataNrf24.Controller3_x =ADC_ResultChannel[4];
	DataPackage.DataNrf24.Controller3_y =ADC_ResultChannel[5];
}
static void NRF24L01_Manager()
{

	if( Timer_Manager[NRF24_TIMER] == 0)
	{
		NRF_State = NRF_READY;
		Timer_Manager[NRF24_TIMER] = NRF24_FREQ;
	}
	switch (NRF_State)
	{
		case NRF_IDLE : break ;
		case NRF_READY :
            PrepareData();
			DRV_Nrf24l01Transmit(&Instance0, 0, masterAddress0 , (uint8_t*) DataPackage.DataRev);
			NRF_State = NRF_SENDING;
			break;
		case NRF_SENDING:
			break ;
		case NRF_RECEVING:
			break ;
		case NRF_DONE:
			NRF_State = NRF_IDLE;
			break ;
	}
}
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
#ifdef USE_FULL_ASSERT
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

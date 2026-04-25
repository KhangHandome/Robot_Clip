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

typedef enum{
	ROBOT_WAIST = 0, // Khớp xoay
	ROBOT_SHOULDER,  // Khớp vai
	ROBOT_ELBOW,
	ROBOT_CLIP,
	ROBOT_MAX
} Robot_ID_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */
static void DRV_ServolControl(Robot_ID_t ID, uint16_t angle );
/* APP Read main function */
static void Nrf24Manager();
/* API Control Servo */
static void ServoManager();
/* Control motion of robot */
static void MotionManager();
/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */
DataPackage_t DataPackage;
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
    .InterruptMode = FALSE,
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
int16_t robot_agle[ROBOT_MAX] = {90,90,90,90};
uint8_t NRF24_State = 0 ;
/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  robot_agle[ROBOT_WAIST] = 90;
  robot_agle[ROBOT_ELBOW] = 90;
  robot_agle[ROBOT_SHOULDER] = 90;
  robot_agle[ROBOT_CLIP] = 90;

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
  MX_SPI1_Init();
  MX_TIM1_Init();
  MX_TIM2_Init();
  MX_IWDG_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Base_Start(&htim1);
  HAL_TIM_Base_Start(&htim2);

  DRV_ServolControl(ROBOT_WAIST, robot_agle[ROBOT_WAIST] );
  DRV_ServolControl(ROBOT_ELBOW, robot_agle[ROBOT_ELBOW] );
  DRV_ServolControl(ROBOT_SHOULDER, robot_agle[ROBOT_SHOULDER] );
  DRV_ServolControl(ROBOT_CLIP, robot_agle[ROBOT_CLIP] );

  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4);

  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_2);

  if(DRV_Nrf24l01Init(&Instance0) != STD_E_OK)
  {
	  Error_Handler(); // Nếu Init lỗi sẽ kẹt ở đây
  }
  DRV_Nrf24l01SwitchMode(&Instance0, NRF24_RECEIVE_MODE);
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
	  HAL_IWDG_Refresh(&hiwdg);
	  Nrf24Manager();
	  /* Only handle when have signal from nrf24 */
	  if ( NRF24_State == 1 )
	  {
		  ServoManager();
		  MotionManager();
		  NRF24_State = 0 ;
	  }

      /* Handler data for DC Motor
       * */

      /* Handler data for servo
       * */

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

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSI|RCC_OSCILLATORTYPE_LSI;
  RCC_OscInitStruct.HSIState = RCC_HSI_ON;
  RCC_OscInitStruct.HSICalibrationValue = RCC_HSICALIBRATION_DEFAULT;
  RCC_OscInitStruct.LSIState = RCC_LSI_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_HSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/* USER CODE BEGIN 4 */
static void Nrf24Manager()
{
	static uint8_t counter = 10 ;
	static uint8_t pipeID  = 0 ;
	/* Read data from NRF24L01 */
	if ( DRV_Nrf24l01DataReceiveAvailable(&Instance0) == 1)
	{
		DRV_Nrf24l01Receive(&Instance0,&pipeID, DataPackage.DataRev, 10 );
		counter -- ;
		if ( counter == 0 )
		{
			counter = 5 ;
			HAL_GPIO_TogglePin(GPIOC, GPIO_PIN_13);
		}
		NRF24_State = 1 ;
	}
}
/* API Control Servo */
/* API Control Servo */
static void ServoManager()
{
	static uint8_t counter = 0 ;
	counter ++ ;
    // Cấu trúc: Nếu < 1000 thì giảm, Nếu > 3500 thì tăng, ở giữa thì đứng yên.
	if (counter == 10 )
	{
		counter = 0 ;
		// 1. ROBOT_WAIST (Controller1_x)
		if(DataPackage.DataNrf24.Controller1_x <= 500) {
			if(robot_agle[ROBOT_WAIST] > 3) robot_agle[ROBOT_WAIST] -= 4;
		}
		else if (DataPackage.DataNrf24.Controller1_x >= 3500) {
			if(robot_agle[ROBOT_WAIST] < 177) robot_agle[ROBOT_WAIST] += 4;
		}

		// 2. ROBOT_SHOULDER (Controller1_y)
		if(DataPackage.DataNrf24.Controller1_y <= 500) {
			if(robot_agle[ROBOT_SHOULDER] > 3) robot_agle[ROBOT_SHOULDER] -= 4;
		}
		else if (DataPackage.DataNrf24.Controller1_y >= 3500) {
			if(robot_agle[ROBOT_SHOULDER] < 177) robot_agle[ROBOT_SHOULDER] += 4;
		}

		// 3. ROBOT_ELBOW (Controller2_x)
		if(DataPackage.DataNrf24.Controller2_x <= 500) {
			if(robot_agle[ROBOT_ELBOW] > 3) robot_agle[ROBOT_ELBOW] -= 4;
		}
		else if (DataPackage.DataNrf24.Controller2_x >= 3500) {
			if(robot_agle[ROBOT_ELBOW] < 177) robot_agle[ROBOT_ELBOW] += 4;
		}

		// 4. ROBOT_CLIP (Controller2_y)
		if(DataPackage.DataNrf24.Controller2_y <= 500) {
			if(robot_agle[ROBOT_CLIP] > 3) robot_agle[ROBOT_CLIP] -= 4;
		}
		else if (DataPackage.DataNrf24.Controller2_y >= 3500) {
			if(robot_agle[ROBOT_CLIP] < 177) robot_agle[ROBOT_CLIP] += 4;
		}

		// Sau khi tính toán xong góc, gọi hàm thực thi để đẩy PWM ra Servo
		DRV_ServolControl(ROBOT_WAIST,    robot_agle[ROBOT_WAIST]);
		DRV_ServolControl(ROBOT_SHOULDER, robot_agle[ROBOT_SHOULDER]);
		DRV_ServolControl(ROBOT_ELBOW,    robot_agle[ROBOT_ELBOW]);
		DRV_ServolControl(ROBOT_CLIP,     robot_agle[ROBOT_CLIP]);
	}
}
/* Control motion of robot */
static void MotionManager()
{
	if ( DataPackage.DataNrf24.Controller3_x <= 1000)
	{
		// Xoay trái
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1  , 1500);
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2  , 1500);

		HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, RESET);
		HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, SET);

		HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, RESET);
		HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, RESET);
	}
	else if ( DataPackage.DataNrf24.Controller3_x >= 3500)
	{
		// Xoay phải
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1  , 1500);
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2  , 1500);
		HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, RESET);
		HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, RESET);

		HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, RESET);
		HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, SET);
	}
	else if ( DataPackage.DataNrf24.Controller3_y <= 1000)
	{
		// Lùi
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1  , 1800);
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2  , 1800);

		HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, RESET);
		HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, SET);

		HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, RESET);
		HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, SET);

	}
	else if ( DataPackage.DataNrf24.Controller3_y >= 3500)
	{
		// Tiến
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1  , 1800);
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2  , 1800);

		HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, SET);
		HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, RESET);

		HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, SET);
		HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, RESET);
	}
	else
	{
		// Đứng im
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_1  , 0);
		__HAL_TIM_SET_COMPARE(&htim2,TIM_CHANNEL_2  , 0);

		HAL_GPIO_WritePin(IN1_GPIO_Port, IN1_Pin, RESET);
		HAL_GPIO_WritePin(IN2_GPIO_Port, IN2_Pin, RESET);

		HAL_GPIO_WritePin(IN3_GPIO_Port, IN3_Pin, RESET);
		HAL_GPIO_WritePin(IN4_GPIO_Port, IN4_Pin, RESET);
	}
}

static void DRV_ServolControl(Robot_ID_t ID, uint16_t angle )
{
	uint16_t pulse_value = 0 ;
	/*maping 0->180, 1ms -> 2ms */
	pulse_value = ((angle * 100) / 18 ) + 1000;
	/* USE tim1 to control servos */
	switch (ID) {
		case ROBOT_WAIST:
			__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_1  , pulse_value);
			break;
		case ROBOT_SHOULDER:
			__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_2  , pulse_value);
			break;
		case ROBOT_ELBOW:
			__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_3  , pulse_value);
			break;
		case ROBOT_CLIP:
			__HAL_TIM_SET_COMPARE(&htim1,TIM_CHANNEL_4  , pulse_value);
			break;
		default:
			break;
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

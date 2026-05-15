/**
 ****************************************************************************************************
 * @file        adc.c
 * @author      HNUST
 * @version     V1.0
 * @date        2024-07-21
 * @brief       EBD-A23 HAL库版ADC温度与光照采集驱动程序
 * @license     Copyright (c) 2024, 湖南科技大学计算机学院
 ****************************************************************************************************
 */

#include "./BSP/ADC/adc.h"
#include "./SYSTEM/delay/delay.h"



uint16_t adc_buf[WINDOW_SIZE] = {0};
uint8_t buf_idx = 0;
ADC_HandleTypeDef g_adc_handle;   /* ADC句柄 */
bool decision_tree_able = true;

/**
 * @brief       ADC初始化函数
 *   @note      本函数支持ADC1/ADC2任意通道, 但是不支持ADC3
 *              我们使用12位精度, ADC采样时钟=12M, 转换时间为: 采样周期 + 12.5个ADC周期
 *              设置最大采样周期: 239.5, 则转换时间 = 252 个ADC周期 = 21us
 * @param       无
 * @retval      无
 */
void adc_init(void)
{
    g_adc_handle.Instance = ADC_VR;                          /* 选择哪个ADC */
    g_adc_handle.Init.DataAlign = ADC_DATAALIGN_RIGHT;       /* 数据对齐方式：右对齐 */
    g_adc_handle.Init.ScanConvMode = ADC_SCAN_DISABLE;       /* 非扫描模式，仅用到一个通道 */
    g_adc_handle.Init.ContinuousConvMode = DISABLE;          /* 关闭连续转换模式 */
    g_adc_handle.Init.NbrOfConversion = 1;                   /* 赋值范围是1~16，本实验用到1个规则通道序列 */
    g_adc_handle.Init.DiscontinuousConvMode = DISABLE;       /* 禁止规则通道组间断模式 */
    g_adc_handle.Init.NbrOfDiscConversion = 0;               /* 配置间断模式的规则通道个数，禁止规则通道组间断模式后，此参数忽略 */
    g_adc_handle.Init.ExternalTrigConv = ADC_SOFTWARE_START; /* 触发转换方式：软件触发 */
    HAL_ADC_Init(&g_adc_handle);                             /* 初始化 */
    HAL_ADCEx_Calibration_Start(&g_adc_handle);              /* 校准ADC */
}

/**
 * @brief       ADC底层驱动，引脚配置，时钟使能
                此函数会被HAL_ADC_Init()调用
 * @param       hadc:ADC句柄
 * @retval      无
 */
void HAL_ADC_MspInit(ADC_HandleTypeDef *hadc)
{
    if(hadc->Instance == ADC_VR)
    {
        GPIO_InitTypeDef gpio_init_struct;
        RCC_PeriphCLKInitTypeDef adc_clk_init = {0};
        
        ADC_VRO_GPIO_CLK_ENABLE();                                /* 使能ADCx时钟 */
        ADC_VR_CHY_CLK_ENABLE();                                  /* 开启GPIO时钟 */

        /* 设置ADC时钟 */
        adc_clk_init.PeriphClockSelection = RCC_PERIPHCLK_ADC;    /* ADC外设时钟 */
        adc_clk_init.AdcClockSelection = RCC_ADCPCLK2_DIV6;       /* 分频因子6时钟为72M/6=12MHz */
        HAL_RCCEx_PeriphCLKConfig(&adc_clk_init);                 /* 设置ADC时钟 */

        /* 设置AD采集通道对应IO引脚工作模式 */
        gpio_init_struct.Pin = ADC_VRO_GPIO_PIN|ADC_VRT_GPIO_PIN; /* ADC通道IO引脚 */
        gpio_init_struct.Mode = GPIO_MODE_ANALOG;                 /* 模拟 */
        HAL_GPIO_Init(ADC_VRO_GPIO_PORT, &gpio_init_struct);
    }
}

/**
 * @brief       设置ADC通道采样时间
 * @param       adcx : adc句柄指针,ADC_HandleTypeDef
 * @param       ch   : 通道号, ADC_CHANNEL_0~ADC_CHANNEL_17
 * @param       stime: 采样时间  0~7, 对应关系为:
 *   @arg       ADC_SAMPLETIME_1CYCLE_5, 1.5个ADC时钟周期        ADC_SAMPLETIME_7CYCLES_5, 7.5个ADC时钟周期
 *   @arg       ADC_SAMPLETIME_13CYCLES_5, 13.5个ADC时钟周期     ADC_SAMPLETIME_28CYCLES_5, 28.5个ADC时钟周期
 *   @arg       ADC_SAMPLETIME_41CYCLES_5, 41.5个ADC时钟周期     ADC_SAMPLETIME_55CYCLES_5, 55.5个ADC时钟周期
 *   @arg       ADC_SAMPLETIME_71CYCLES_5, 71.5个ADC时钟周期     ADC_SAMPLETIME_239CYCLES_5, 239.5个ADC时钟周期
 * @param       rank: 多通道采集时需要设置的采集编号,
                假设你定义channle1的rank=1，channle2 的rank=2，
                那么对应你在DMA缓存空间的变量数组AdcDMA[0] 就i是channle1的转换结果，AdcDMA[1]就是通道2的转换结果。 
                单通道DMA设置为 ADC_REGULAR_RANK_1
 *   @arg       编号1~16：ADC_REGULAR_RANK_1~ADC_REGULAR_RANK_16
 * @retval      无
 */
void adc_channel_set(ADC_HandleTypeDef *adc_handle, uint32_t ch, uint32_t rank, uint32_t stime)
{
    ADC_ChannelConfTypeDef adc_ch_conf;
    
    adc_ch_conf.Channel = ch;                            /* 通道 */
    adc_ch_conf.Rank = rank;                             /* 序列 */
    adc_ch_conf.SamplingTime = stime;                    /* 采样时间 */
    HAL_ADC_ConfigChannel(adc_handle, &adc_ch_conf);     /* 通道配置 */
}

/**
 * @brief       获得ADC转换后的结果
 * @param       ch: 通道值 0~17，取值范围为：ADC_CHANNEL_0~ADC_CHANNEL_17
 * @retval      无
 */
uint32_t adc_get_result(uint32_t ch)
{
    adc_channel_set(&g_adc_handle , ch, ADC_REGULAR_RANK_1, ADC_SAMPLETIME_239CYCLES_5);    /* 设置通道，序列和采样时间 */

    HAL_ADC_Start(&g_adc_handle);                            /* 开启ADC */
    HAL_ADC_PollForConversion(&g_adc_handle, 10);            /* 轮询转换 */
    return (uint16_t)HAL_ADC_GetValue(&g_adc_handle);        /* 返回最近一次ADC1规则组的转换结果 */
}

/**
 * @brief       获取通道ch的转换值，取times次,然后平均
 * @param       ch      : 通道号, 0~17
 * @param       times   : 获取次数
 * @retval      通道ch的times次转换结果平均值
 */
uint32_t adc_get_result_average(uint32_t ch, uint8_t times)
{
    uint32_t temp_val = 0;
    uint8_t t;

    for (t = 0; t < times; t++)     /* 获取times次数据 */
    {
        temp_val += adc_get_result(ch);
        delay_ms(5);
    }

    return temp_val / times;        /* 返回平均值 */
}

/***************ADC值转换成温度值函数********************
* 通过ADC值计算温度值
* 返回温度值
******************************************************/
float GetTemperature( void )
{
    uint16_t temperatureAdc = 0;
    float temperature = 0.0;
    temperatureAdc = adc_get_result(ADC_VRT_CHY);                   //通道15的AD值
    temperature = (float)temperatureAdc * (3.3 / 4096);             //当前温度电压值
    temperature = temperature * 10000 / (3.3 - temperature) / 1000; //温度电阻阻值
    temperature = (float)1.0 / ( (float)log(temperature * 1000 / 10000) / 3950  + 1.0 / (273.16 + 25) ) - 273.16;    //计算温度

    return temperature;
}

/***************ADC值转换成温度值函数********************
* 通过ADC值计算温度值
* 返回CPU温度值
******************************************************/
float GetCPUTemperature( void )
{
    uint16_t temperatureAdc = 0;
    float temperature = 0.0;
    temperatureAdc = adc_get_result(ADC_CHANNEL_TEMPSENSOR ); //通道16的AD值
    temperature = (float)temperatureAdc * (3.3 / 4096);       //当前温度电压值
    temperature = (1.43 - temperature) / 0.0043 + 25;         //温度值

    return temperature;
}



void adc_push(uint16_t val) {
    adc_buf[buf_idx] = val;
    buf_idx = (buf_idx + 1) % WINDOW_SIZE;
}

// 从缓冲区计算 6 个特征（顺序必须与 Python 一致）
void compute_features(const uint16_t buf[WINDOW_SIZE], float features[6]) {
    float sum = 0.0f, sum_sq = 0.0f;
    float max_val = 0.0f, min_val = 4095.0f;
    float diff_sum = 0.0f;

    for (int i = 0; i < WINDOW_SIZE; i++) {
        float v = (float)buf[i];
        sum += v;
        sum_sq += v * v;
        if (v > max_val) max_val = v;
        if (v < min_val) min_val = v;
        if (i > 0) diff_sum += (v - (float)buf[i-1]);
    }

    float mean = sum / WINDOW_SIZE;
    features[0] = mean;
    features[1] = sqrtf(sum_sq/WINDOW_SIZE - mean * mean);  // 标准差
    features[2] = max_val;
    features[3] = min_val;
    features[4] = max_val - min_val;                        // 峰峰值
    features[5] = diff_sum / (WINDOW_SIZE - 1);              // 平均一阶差分
}




int decision_tree_predict(const float features[]) {
    int node = 0;  // 从根节点开始
    while (1) {
        // 如果是叶子节点（feature == -1），返回类别
        if (decision_tree[node].feature == -1) {
            return decision_tree[node].class_label;
        }

        // 根据特征值与阈值比较，决定向左或向右
        int feat_idx = decision_tree[node].feature;
        float threshold = decision_tree[node].threshold;

        if (features[feat_idx] <= threshold) {
            node = decision_tree[node].left;
        } else {
            node = decision_tree[node].right;
        }
    }
}

void handle_decision_tree_cmd(uint8_t *data, uint8_t len)
{
    if (data[1] == 0x01) {
        decision_tree_able = true;
    }else if (data[1] == 0x02) {
        decision_tree_able = false;
    }else if(data[1] == 0x03) {
        HAL_GPIO_WritePin(GPIOE, GPIO_PIN_0, data[2] ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}
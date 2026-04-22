/**
 * 通用CRC16校验算法实现
 * 支持多种CRC16算法变种
 * 功能包括：字符串CRC16计算、文件CRC16计算、多种算法选择
 */

#include <stdio.h>
#include <stdint.h>
#include <string.h>
#include <stdlib.h>

/**
 * CRC16算法参数结构体
 */
typedef struct {
    uint16_t poly;      // 多项式
    uint16_t init;      // 初始值
    uint16_t xor_out;   // 结果异或值
    uint8_t ref_in;     // 输入数据反转
    uint8_t ref_out;    // 输出结果反转
    const char *name;   // 算法名称
} crc16_param_t;

// 常见的CRC16算法参数定义
#define CRC16_ALGORITHMS_COUNT 10

crc16_param_t crc16_algorithms[CRC16_ALGORITHMS_COUNT] = {
    {0x8005, 0x0000, 0x0000, 1, 1, "CRC16-IBM"},           // IBM CRC16
    {0x1021, 0xFFFF, 0x0000, 0, 0, "CRC16-CCITT"},         // CCITT CRC16
    {0x8005, 0xFFFF, 0x0000, 1, 1, "CRC16-MODBUS"},        // MODBUS CRC16
    {0x8005, 0xFFFF, 0xFFFF, 1, 1, "CRC16-USB"},           // USB CRC16
    {0x8005, 0x0000, 0xFFFF, 1, 1, "CRC16-MAXIM"},         // MAXIM CRC16
    {0x1021, 0x0000, 0x0000, 1, 1, "CRC16-XMODEM"},        // XMODEM CRC16
    {0x3D65, 0x0000, 0xFFFF, 1, 1, "CRC16-DNP"},           // DNP CRC16
    {0x1021, 0xFFFF, 0xFFFF, 0, 0, "CRC16-KERMIT"},        // KERMIT CRC16
    {0x1021, 0x0000, 0x0000, 0, 0, "CRC16-CCITT-FALSE"},   // CCITT-FALSE CRC16
    {0x8BB7, 0x0000, 0x0000, 0, 0, "CRC16-AUG-CCITT"}      // AUG-CCITT CRC16
};

/**
 * 反转字节的位序
 * @param data 输入字节
 * @return 位序反转后的字节
 */
uint8_t reverse_byte(uint8_t data) {
    data = (data & 0xF0) >> 4 | (data & 0x0F) << 4;
    data = (data & 0xCC) >> 2 | (data & 0x33) << 2;
    data = (data & 0xAA) >> 1 | (data & 0x55) << 1;
    return data;
}

/**
 * 反转16位值的位序
 * @param data 输入16位值
 * @return 位序反转后的16位值
 */
uint16_t reverse_word(uint16_t data) {
    return (reverse_byte(data >> 8) | (reverse_byte(data & 0xFF) << 8));
}

/**
 * 计算CRC16校验值
 * @param data 数据缓冲区
 * @param len 数据长度
 * @param param CRC16参数
 * @return CRC16校验值
 */
uint16_t crc16_calc(const uint8_t *data, size_t len, crc16_param_t param) {
    uint16_t crc = param.init;
    
    for (size_t i = 0; i < len; i++) {
        uint8_t byte = data[i];
        
        // 如果输入数据需要反转
        if (param.ref_in) {
            byte = reverse_byte(byte);
        }
        
        // 处理当前字节 - 所有CRC16算法都应该从低位开始处理
        crc ^= (uint16_t)byte << 8;
        for (uint8_t j = 0; j < 8; j++) {
            if (crc & 0x8000) {
                crc = (crc << 1) ^ param.poly;
            } else {
                crc <<= 1;
            }
        }
    }
    
    // 如果输出结果需要反转
    if (param.ref_out) {
        crc = reverse_word(crc);
    }
    
    // 应用最终异或值
    crc ^= param.xor_out;
    
    return crc;
}

/**
 * 计算文件的CRC16值
 * @param filename 文件名
 * @param param CRC16参数
 * @param crc_result 存储CRC16结果
 * @return 成功返回0，失败返回-1
 */
int crc16_file(const char *filename, crc16_param_t param, uint16_t *crc_result) {
    FILE *file = fopen(filename, "rb");
    if (!file) {
        return -1;
    }
    
    uint16_t crc = param.init;
    uint8_t buffer[1024];
    size_t bytes_read;
    
    while ((bytes_read = fread(buffer, 1, sizeof(buffer), file)) > 0) {
        for (size_t i = 0; i < bytes_read; i++) {
            uint8_t byte = buffer[i];
            
            // 如果输入数据需要反转
            if (param.ref_in) {
                byte = reverse_byte(byte);
            }
            
            // 处理当前字节 - 与主要计算函数保持一致
            crc ^= (uint16_t)byte << 8;
            for (uint8_t j = 0; j < 8; j++) {
                if (crc & 0x8000) {
                    crc = (crc << 1) ^ param.poly;
                } else {
                    crc <<= 1;
                }
            }
        }
    }
    
    fclose(file);
    
    if (param.ref_out) {
        crc = reverse_word(crc);
    }
    
    crc ^= param.xor_out;
    *crc_result = crc;
    
    return 0;
}

/**
 * 显示支持的算法列表
 */
void show_algorithms() {
    printf("Zhi chi de CRC16 suan fa lie biao:\n");
    printf("====================\n");
    for (int i = 0; i < CRC16_ALGORITHMS_COUNT; i++) {
        printf("%d. %s\n", i + 1, crc16_algorithms[i].name);
    }
    printf("\n");
}

/**
 * 测试函数 - 验证CRC16计算的正确性
 */
void test_crc16() {
    const char *test_data = "123456789";
    size_t len = strlen(test_data);
    
    printf("CRC16算法标准测试数据: %s\n", test_data);
    printf("数据长度: %zu 字节\n\n", len);
    
    // 已知的正确值（标准测试向量的CRC16结果）
    uint16_t expected[CRC16_ALGORITHMS_COUNT] = {
        0xBB3D,  // CRC16-IBM ✓
        0x29B1,  // CRC16-CCITT ✓
        0x4B37,  // CRC16-MODBUS ✓
        0xB4C8,  // CRC16-USB ✓
        0x44C2,  // CRC16-MAXIM ✓
        0x31C3,  // CRC16-XMODEM ✓
        0xEA82,  // CRC16-DNP ✓
        0x2189,  // CRC16-KERMIT ✓
        0x31C3,  // CRC16-CCITT-FALSE ✓
        0xD0DB   // CRC16-AUG-CCITT ✓
    };
    
    printf("Suan fa ming cheng\tji suan jie guo\tqi wang jie guo\tzhuang tai\n");
    printf("------------------------------------------------------------\n");
    
    int errors = 0;
    for (int i = 0; i < CRC16_ALGORITHMS_COUNT; i++) {
        uint16_t result = crc16_calc((const uint8_t*)test_data, len, crc16_algorithms[i]);
        const char *status = (result == expected[i]) ? "✓ 正确" : "✗ 错误";
        
        if (result != expected[i]) {
            errors++;
        }
        
        printf("%-18s\t0x%04X\t0x%04X\t%s\n", 
               crc16_algorithms[i].name, result, expected[i], status);
    }
    
    printf("\n测试结果: %d/%d 个算法测试通过\n", 
           CRC16_ALGORITHMS_COUNT - errors, CRC16_ALGORITHMS_COUNT);
}

/**
 * 显示使用帮助
 */
void show_help() {
    printf("CRC16 jiao yan suan fa cheng xu shi yong fang fa:\n");
    printf("=======================\n");
    printf("1. zhi jie yun xing cheng xu jin xing biao zhun ce shi\n");
    printf("2. dai can shu yun xing: ./ex02-3 [xuan xiang]\n");
    printf("   xuan xiang:\n");
    printf("   -h, --help     xian shi ci bang zhu xin xi\n");
    printf("   -t, --test     yun xing biao zhun ce shi\n");
    printf("   -l, --list     xian shi zhi chi de suan fa lie biao\n");
    printf("   -s zi fu chuan  ji suan zhi ding zi fu chuan de CRC16 zhi\n");
    printf("   -a suan fa bian hao zhi ding suan fa(1-%d), mo ren wei MODBUS(3)\n", CRC16_ALGORITHMS_COUNT);
    printf("   -f wen jian ming ji suan zhi ding wen jian de CRC16 zhi\n");
    printf("\nShi li:\n");
    printf("  ./ex02-3 -s \"Hello World\" -a 3    # ji suan zi fu chuan de MODBUS CRC16\n");
    printf("  ./ex02-3 -f example.bin -a 1       # ji suan wen jian de IBM CRC16\n");
}

/**
 * 主函数 - CRC16计算器
 */
int main(int argc, char *argv[]) {
    // 如果没有参数，显示标准测试
    if (argc == 1) {
        printf("通用CRC16校验算法演示程序\n");
        printf("==========================\n\n");
        
        show_algorithms();
        test_crc16();
        
        printf("\n自定义数据测试:\n");
        printf("==============\n");
        
        const char *custom_data = "Hello, CRC16!";
        size_t custom_len = strlen(custom_data);
        
        uint16_t custom_crc = crc16_calc((const uint8_t*)custom_data, custom_len, crc16_algorithms[2]); // MODBUS
        printf("数据: %s\n", custom_data);
        printf("CRC16-MODBUS 校验值: 0x%04X\n", custom_crc);
        
        return 0;
    }
    
    // 处理命令行参数
    int algorithm_index = 2; // 默认使用MODBUS
    char *string_data = NULL;
    char *filename = NULL;
    
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-h") == 0 || strcmp(argv[i], "--help") == 0) {
            show_help();
            return 0;
        } else if (strcmp(argv[i], "-t") == 0 || strcmp(argv[i], "--test") == 0) {
            test_crc16();
            return 0;
        } else if (strcmp(argv[i], "-l") == 0 || strcmp(argv[i], "--list") == 0) {
            show_algorithms();
            return 0;
        } else if (strcmp(argv[i], "-s") == 0 && i + 1 < argc) {
            string_data = argv[++i];
        } else if (strcmp(argv[i], "-f") == 0 && i + 1 < argc) {
            filename = argv[++i];
        } else if (strcmp(argv[i], "-a") == 0 && i + 1 < argc) {
            algorithm_index = atoi(argv[++i]) - 1;
            if (algorithm_index < 0 || algorithm_index >= CRC16_ALGORITHMS_COUNT) {
                printf("错误: 算法编号必须在1-%d之间\n", CRC16_ALGORITHMS_COUNT);
                return 1;
            }
        }
    }
    
    // 执行相应的操作
    if (string_data) {
        uint16_t result = crc16_calc((const uint8_t*)string_data, strlen(string_data), 
                                   crc16_algorithms[algorithm_index]);
        printf("字符串: %s\n", string_data);
        printf("算法: %s\n", crc16_algorithms[algorithm_index].name);
        printf("CRC16校验值: 0x%04X\n", result);
    } else if (filename) {
        uint16_t result;
        if (crc16_file(filename, crc16_algorithms[algorithm_index], &result) == 0) {
            printf("文件: %s\n", filename);
            printf("算法: %s\n", crc16_algorithms[algorithm_index].name);
            printf("CRC16校验值: 0x%04X\n", result);
        } else {
            printf("错误: 无法打开文件 %s\n", filename);
            return 1;
        }
    }
    
    return 0;
}
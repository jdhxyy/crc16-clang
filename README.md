# crc16

## 介绍
查表法计算crc 16和crc 32。
- crc16模型是CRC-16/MODBUS，多项式是8005。
- crc32模型是CRC-32/ISO-HDLC（zlib口径），多项式是04C11DB7，初始值0xFFFFFFFF，输入输出反射，结果异或0xFFFFFFFF。字符串"123456789"的校验值是0xCBF43926。

## 开源
- [github上的项目地址](https://github.com/jdhxyy/crc16-clang)
- [gitee上的项目地址](https://gitee.com/jdhxyy/crc16-clang)

## API
```c
// Crc16ReadByteFunc read byte for crc16 calculate
typedef uint8_t (*Crc16ReadByteFunc)(int offset);

// Crc16Checksum check sum.Module is CRC-16/MODBUS,polynomial is 8005
// return value is MSB
uint16_t Crc16Checksum(uint8_t* bytes, int size);

// Crc16ChecksumFromCallback check sum,read data from callback function then calculate
// This function can use calculate crc when data in flash or file
// Module is CRC-16/MODBUS,polynomial is 8005
// return value is MSB
uint16_t Crc16ChecksumFromCallback(Crc16ReadByteFunc readByte, int size);

// Crc32Checksum check sum.Module is CRC-32/ISO-HDLC,polynomial is 04C11DB7
// init value is 0xFFFFFFFF,input and output are reflected,xorout is 0xFFFFFFFF
// check value of "123456789" is 0xCBF43926
uint32_t Crc32Checksum(uint8_t* bytes, int size);
```

## 测试
测试框架使用的是[适合于嵌入式系统的C语言单元测试框架:Scunit](https://blog.csdn.net/jdh99/article/details/100183066)

```c
#include <stdio.h>
#include "crc16.h"
#include "scunit.h"

static void testCheckSum(void);
static void testCheckSumFromCallback(void);
static void testCrc32(void);
static uint8_t readData(int offset);

int main() {
    ScunitLoad((ScunitPrintFunc)printf);
    ScunitAddSuite("test crc16");
    ScunitAddTest("testCheckSum", testCheckSum);
    ScunitAddTest("testCheckSumFromCallback", testCheckSumFromCallback);
    ScunitAddTest("testCrc32", testCrc32);
    return 0;
}

static void testCheckSum(void) {
    uint8_t arr1[] = {1, 2, 3};
    uint16_t crc = Crc16Checksum(arr1, 3);
    ScunitAssert(crc == 0x6161, "1");

    uint8_t arr2[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    crc = Crc16Checksum(arr2, 9);
    ScunitAssert(crc == 0x0eb2, "2");
}

static void testCheckSumFromCallback(void) {
    uint16_t crc = Crc16ChecksumFromCallback(readData, 9);
    ScunitAssert(crc == 0x0eb2, "2");
}

static void testCrc32(void) {
    uint8_t arr[] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    uint32_t crc = Crc32Checksum(arr, 9);
    ScunitAssert(crc == 0xCBF43926, "1");
}

static uint8_t readData(int offset) {
    static uint8_t arr[] = {1, 2, 3, 4, 5, 6, 7, 8, 9};
    return arr[offset];
}
```

输出:
```text
Suite:test crc16
-------------------->case:testCheckSum begin
testCheckSum tag:1 SCUNIT_ASSERT pass
testCheckSum tag:2 SCUNIT_ASSERT pass
-------------------->case:testCheckSum end

-------------------->case:testCheckSumFromCallback begin
testCheckSumFromCallback tag:2 SCUNIT_ASSERT pass
-------------------->case:testCheckSumFromCallback end

-------------------->case:testCrc32 begin
testCrc32 tag:1 SCUNIT_ASSERT pass
-------------------->case:testCrc32 end
```

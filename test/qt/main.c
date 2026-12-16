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

#include <stdio.h>

static int g_failures = 0;
#define EXPECT_EQ(actual, expected, name) do { if ((actual) == (expected)) { printf("PASS: %s\n", name); } else { printf("FAIL: %s\n", name); g_failures++; } } while (0)

static int add(int a, int b) {return a + b;}
static int mul(int a, int b) {return a * b;}
static int sub(int a, int b) {return a - b;}
static int mymax(int a, int b, int c) {
    int m = a;
    if (b>m) m=b;
    if (c>m) m=c;
    return m;
}
static int div(int a, int b) {
    if (b == 0) {  return 0; }
    return a / b;}


static void test_add(void) {
    EXPECT_EQ(add(1,1), 2, "1+1=2");
    EXPECT_EQ(add(-1,1), 0, "-1+1=0");
    EXPECT_EQ(add(100,23), 123, "100+23=123");
}

static void test_div(void) {
    EXPECT_EQ(div(1,1), 1, "1/1=1");
    EXPECT_EQ(div(-1,1), -1, "-1/1=-1");
    EXPECT_EQ(div(1,0), 0, "1/0保护");
}
static void test_mul(void) {
    EXPECT_EQ(mul(3,3), 9, "3x3=9");
    EXPECT_EQ(mul(0,99), 0, "0x99=0");
}

static void test_max(void) {
    EXPECT_EQ(mymax(3,7, 5), 7, "max(3,7,5)=7");
    EXPECT_EQ(mymax(-1,-9,-3), -1, "max(-1,-9,-3)=-1");
}

static void test_sub(void) {
    EXPECT_EQ(sub(3,7), -4, "3-7=-4");
    EXPECT_EQ(sub(-1,-9), 8, "-1-(-9)=8");
}


int main(void) {
    printf("SLT-START\n");
    test_add();
    test_mul();
    test_max();
    test_sub();
    test_div();
    printf("RESULT: %s\n", g_failures == 0 ? "PASS" : "FAIL");
    return g_failures;
}
#define UART0_DR (*(volatile unsigned int *)0x4000c000)

static void print(const char *s) {
    while(*s){
        UART0_DR =  (unsigned int)*s++;
    }
}

static int g_failures = 0;

#define EXPECT_EQ(actual, expected, name)  do { if ((actual) == (expected)) { print("PASS: " name "\n");}else { print("FAIL: " name "\n");g_failures++; }}while (0)

static int add(int a, int b) {return a + b;}
static int mul(int a, int b) {return a * b;}
static int mymax(int a, int b, int c) {
    int m = a;
    if (b>m) m=b;
    if (c>m) m=c;
    return m;
}

static void test_add(void) {
    EXPECT_EQ(add(1,1), 2, "1+1=2");
    EXPECT_EQ(add(-1,1), 0, "-1+1=0");
    EXPECT_EQ(add(100,23), 123, "100+23=123");
}

static void test_mul(void) {
    EXPECT_EQ(mul(3,3), 9, "3x3=9");
    EXPECT_EQ(mul(0,99), 0, "0x99=0");
}

static void test_max(void) {
    EXPECT_EQ(mymax(3,7, 5), 7, "max(3,7,5)=7");
    EXPECT_EQ(mymax(-1,-9,-3), -1, "max(-1,-9,-3)=-1");
}

int main(void) {
    print("SLT-START\n");
    test_add();
    test_mul();
    test_max();
    print("COUNT=");
    
    if (g_failures == 0) {
        print("RESULT: FAIL\n");
    } else {
        print("RESULT: PASS\n");
    }
    print("COUNT_AFTER=");
    UART0_DR = (unsigned int)('0' + g_failures);
    print("\n");
}
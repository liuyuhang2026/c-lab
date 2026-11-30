#define UART0_DR (*(volatile unsigned int *)0x4000c000)
static void print(const char *s){
    while(*s){
        UART0_DR = (unsigned int)*s++;
    }
}
int main(void){
    print("Hello Cortex-M3 from QEMU!\n");
    return 0;
}
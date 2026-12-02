extern unsigned int _estack;
extern int main(void);

void Reset_Handler(void){
    main();
    while(1){}
}

__attribute__((section(".isr_vector"),used))
void *vector_table[] = {
    (void *)&_estack, 
    (void *)Reset_Handler,
};
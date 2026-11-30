#include <stdio.h>
#include <string.h>

int main(void){
    char*lines[]={
        "2026-11-09 10:00:01 info a",
        "2026-11-09 10:00:02 error b",
        "2026-11-09 10:00:03 warn c",
    };
    int error = 0;
    int warn = 0;
    int info = 0;
    int i;

    for (i=0; i<3; i++){
        if(strstr(lines[i], "error") != NULL){
            error++;
        }
        if(strstr(lines[i], "warn") != NULL){
            warn++;
        }
        if(strstr(lines[i], "info") != NULL){
            info++;
        }
    }
    printf("ERROR: %d\n", error);
    printf("WARN: %d\n", error);
    printf("info: %d\n", error);
    return 0;
}
#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

volatile uint counter = 0;

int main(int argc, char *argv[]){

    
    if(argc > 1)
        settickets(atoi(argv[1]));
    
    for(;;){
        counter ++;
    }
}
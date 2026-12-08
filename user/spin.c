#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

volatile uint counter = 0;

int main(){
    
    for(;;){
        counter ++;
    }
}
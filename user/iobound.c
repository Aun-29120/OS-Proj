#include "kernel/types.h"
#include "kernel/stat.h"
#include "user/user.h"

volatile uint counter = 0;

int main(){
    for(;;){
        for(int i = 0; i < 10000; i++){
            counter ++;
        }
        pause(1);
    }
}
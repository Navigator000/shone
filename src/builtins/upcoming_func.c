/* upcoming function */
/* this function will: 

print an ANSI guide to colors and use examples to show them
*/
#include "shone.h"

char* printANSI(char **args){
    if (args[1] != NULL){
        printf("shone: function plsansi does not accept arguments");
    }
    else{
        return *args;
    }
}

static const colors colorTypes[] = {
    BLACK_COLOR, 
    RED_COLOR, 
    GREEN_COLOR, 
    YELLOW_COLOR, 
    BLUE_COLOR, 
    GRAY_COLOR, 
    RESET_COLOR
};

const colors *color (void){
    return colorTypes;
}

        
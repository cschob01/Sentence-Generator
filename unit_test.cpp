#include "unit_test.h"

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

void storage_Constructor(std::string dir){

    Storage test_stor = Storage(dir);
    std::cout << "HERE" << std::endl;

}

int main(int argc, char * argv[]){

    if(not (argc == 2)){
        std::cerr << "Usage: ./unit_test [input directory]" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    storage_Constructor(argv[1]);

    return 0;

}

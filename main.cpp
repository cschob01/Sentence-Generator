#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>

#include "Storage.h"

int main(int argc, char * argv[]){

    if(not (argc == 2)){
        std::cerr << "Usage: ./AI [input directory]" << std::endl;
        exit(EXIT_FAILURE);
    }
    
    Storage table = Storage(argv[1]);

    std::string command = "";
    bool done = false;
    while(not done){
        std::cin >> command;
        if(command == "@q"){
            done = true;
        }
        else{
            std::cout << "Sentence generated:" << std::endl;
            while(not ((command == ".") 
            or (command == "!") 
            or (command == "?"))){
                std::cout << " " << command;
                command = table.nextWord(command);
            }
            std::cout << command << std::endl;
        }
    }

    return 0;

}
#include "directory_commands.h"
#include <filesystem>
#include <vector>
#include <string>
#include <iostream>
#include <unistd.h> 
#include <cstdlib>
namespace fs = std::filesystem;

int builtin_pwd(const std::vector<std::string>& args){
    if (args.size()>=1){
        std::cout<<"command not found. "<<std::endl;
    }
    try{
        // Imprime el current path entre: "", debemos agregar .string() para que se pase en texto plano.
        std::cout<< fs::current_path().string() <<std::endl;
        return 0;
    }
    catch (fs::filesystem_error& e){
        std::cout<< "error getting current working directory"<<std::endl;
        
    }
    return 0;
}

int builtin_cd(const std::vector<std::string>& args){
    std::string path_to_go;
    if (args.empty() || args[0]=="~"){
        const char* home=std::getenv("HOME");

        if(!home){
            std::cout<<"HOME directory not found! "<<std::endl;
            return 1;
        }
        path_to_go = home;
        
    }else{
        path_to_go=args[0];
    }
    try{
        fs::current_path(path_to_go);
        return 0;
    }
    catch (fs::filesystem_error& e){
        std::cout << "cd: " << path_to_go << ": No such file or directory" << std::endl;
        return 1;
        
    }
    return 0;

}
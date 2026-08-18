#include "internal_commands.h"
#include <iostream>
#include <unordered_set>
#include <unistd.h>
#include <sstream>
#include <string>
#include <sys/wait.h>
#include <fstream>
#include <fcntl.h>

int builtin_echo(const std::vector<std::string>& params){
    // Al ya estar el array sin el primer elemento ya podemos imprimir todo lo que esta dentro del array, y como la operacion ">>" solo pasa argumentos al encontrar un espacio ya simplemente tenemos que imprimir cada palabra del array seguida de un espacio
    std::string filename;
    for(int i=0; i< params.size(); i++){

        std::cout<<params[i];
        if(i< params.size()-1){
            std::cout<<" ";
        }
    }
    std::cout<<"\n";

    return 0;

        }

int builtin_exit(const std::vector<std::string>& params){
    // Aca solo con la llamada a la funcion sabemos lo que tenemos que hacer, sin embargo si se envio un argumento extra debemos marcar un error
    //Give me a signal
    if (params.size()>=1){
        std::cout<<"command not found";
        return 0;
    }
    exit(0);
    return 0;
}


void handlePipes(std::vector<std::string>& param){
   for(int i = 0; i < params.size(); i++) {
        // Todo el proceso debe ir DENTRO de este if
        if (errs[i] == "2>>" || errs[i] == ">>" || errs[i] == "1>" || errs[i] == ">" || errs[i] == "1>>" || errs[i] == "2>" ) {
            
            if(i + 1 >= errs.size()) {
                std::cerr << "No output file was specified" << std::endl;
                return -1; 
            }

            if(errs[i] == "1>>" || errs[i] == ">>"){
                
            }
            else if(errs[i] == "1>" || errs[i] == ">" ){
                
            }
            else if(errs[i] == "2>"){
                
            }
            else if(errs[i] == "2>>"){
                
            }
            return 0;
        }
    }
    return -1;

}


int handle_redirection(std::vector<std::string>& args){
    int fd_file=-1;
    int original_stdout=-1;


    std::string filename=args[i+1];
            // I want to join MOSSAD
            // 1. ABRIR EL ARCHIVO
            // O_WRONLY: Solo escribir
            // O_CREAT: Crear si no existe
            // O_TRUNC: Borrar contenido anterior (Como '>')
            // 0644: Permisos de lectura/escritura
    fd_file= open(filename.c_str(), O_WRONLY|O_CREAT | O_TRUNC, 0644);

            //Si no se abre bien retorna un numero negativo, al ser un fork
    if(fd_file<0){
        std::cerr<<"Error while opening file"<<std::endl;
}
            
            // Ponemos el archivo en la posicion 1 de la guia de entradas, lo que corresponde escritura, escribimos en el archivo en vez de la pantalla
    original_stdout = dup(STDOUT_FILENO);
    dup2(fd_file, STDOUT_FILENO);
            
    close(fd_file);
    args.erase(args.begin()+i, args.begin()+i+2);
    std::cout.flush(); 

    return original_stdout;
    }



int handle_append(std::vector<std::string>& args){
    int fd_file = -1;
    int original_stdout = -1;

    std::string filename = args[i+1];
        
    // O_APPEND: Añadir al archivo
    fd_file = open(filename.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);

    if(fd_file < 0){
        std::cerr << "Error while opening file" << std::endl;
        return -1; }
            
    original_stdout = dup(STDOUT_FILENO);
    dup2(fd_file, STDOUT_FILENO);
            
    close(fd_file);
    args.erase(args.begin() + i, args.begin() + i + 2);
    std::cout.flush(); 

    return original_stdout;
}


int handle_redirection_error(std::vector<std::string>& errs) {
    int fd_file = -1;
    int original_stderr = -1;
    
    std::string filename = errs[i+1];

    fd_file = open(filename.c_str(), O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if(fd_file < 0) {
        std::cerr << "Error while opening file" << std::endl;
        return -1; 
    }
            
    original_stderr = dup(STDERR_FILENO);
            

    dup2(fd_file, STDERR_FILENO);
            
    close(fd_file);
            
    errs.erase(errs.begin() + i, errs.begin() + i + 2); 
    std::cerr.flush(); 

    return original_stderr;
}


int handle_append_error(std::vector<std::string>& errs) {
    int fd_file = -1;
    int original_stderr = -1;

    std::string filename = errs[i+1];

    fd_file = open(filename.c_str(), O_WRONLY | O_CREAT | O_APPEND, 0644);

    if(fd_file < 0) {
        std::cerr << "Error while opening file" << std::endl;
        return -1; 
}
            
    original_stderr = dup(STDERR_FILENO);
            

    dup2(fd_file, STDERR_FILENO);        
    close(fd_file);
            
    errs.erase(errs.begin() + i, errs.begin() + i + 2); 
    std::cerr.flush(); 

    return original_stderr;
}


int builtin_type(const std::vector<std::string>& params){
    // Descartamos comandos seguidos
    if(params.size()>1){
        for(int i=0; i<params.size(); i++){
            std::cout<<params[i]<<" ";
        }
        std::cout<<": not found"<<std::endl;
        return 0;
    }
    // Definimos una lista de argumentos del sistema
    static const std::unordered_set<std::string> builtins = {
        "echo", "exit", "type", "pwd"
    };
    // Buscamos dentro de la lista y si encontramos algo lo imprimimos
    if (builtins.count(params[0])) {
        std::cout << params[0] << " is a shell builtin" << std::endl;
    }
    else 
    {
        std::string finding_path= find_path(params[0]);
        if(finding_path.empty()){
            std::cout<<params[0]+ ": not found"<<std::endl;
            return 0;
        }
        std::cout<<params[0]<<" is "<<finding_path<<std::endl;
    }
    return 0;
}
//
// Recibimos un unico argumento, el cual es el primero seguido del comando type
std::string find_path(const std::string& param){
    // Obtenemos el PATH del entorno, en este caso Unix
    const char* path_env= std::getenv("PATH");
    //  Si no tenemos path, descartamos
    if(!path_env){
        return "";
    }

    // Creamos un stream sobre el path del entorno
    std::stringstream ss(path_env);
    std::string dir;
    // getLine opera de la siguiente forma:
    // ss -> stream a operar
    // dir ->string a llenar 
    // ":" -> saltara al siguiente cuando encuentre lo que pongamos en las comiilas
    while(std::getline(ss, dir, ':')){
        // Formamos un path, seguido del comando, para que el sistema lo pueda buscar en dicha ruta
        std::string full_string= dir + "/" + param;
        // access se encarga de verificar si existe, pero debemos pasarle un arreglo de caracteres, o lo que originalmente es un string de c
        // Argumentos:
        // c_string -> Un string de C, puede ser casteado con .c_string
        // X_OK -> Intenta abrir el archivo, si lo logra, return 0
        if(access(full_string.c_str(), X_OK)==0){
            
            return full_string;
        }
    }

    return "";
}

int run_program(const std::vector<std::string>& params){
    std::string finding_path= find_path(params[0]);
    if(finding_path.empty()){
        std::cout<<params[0]<< ": command not found "<<std::endl;
        return 0;
}

    // Preparar los argumentos para la funcion execv 
    // execv es una funcion de unix que se encarga de reemplazar el proceso actual por otro especificado en la ruta

    // La funcion execv es nativa de C, por lo cual debemos pasarle la direccion de todos los caracteres ya que no sabe que es un string
    std::vector<char*> args;
    // auto intuye automaticamente el tipo de variable para el for each
    for (const auto& arg : params){
        // Se manda solo un puntero del caracter en cada iteracion, que es el del inicio de la palabra, y se fuerza al compilador a finjir que puede ser mutable, solo porque en C no existe "const".
        // Lo que realmente le mandamos al vector de punteros char es "arg.c_str" lo cual le indica a C que tiene que buscar por un string, y le concatena al final de la palabra el indicador \0 que es para especificar el final de la palabra
        args.push_back(const_cast<char*>(arg.c_str()));
    }
    // Indicamos el final de todo el string para que C sepa detenerse
    args.push_back(nullptr);


    // Proceso padre -> Proceso que crea el nuevo proceso
    // Proceso hijo -> Proceso que es creado  
    // Crea un proceso nuevo, cuya salida es positiva si tuvo exito y dicho numero positivo es el pid del proceso hijo
    pid_t pid= fork();
    // Si es menor a cero es que fallo en crearlo
    if (pid<0){
        perror("Process failed open");
        exit(0);
    }
    // Si es cero es que estamos en el proceso hijo que acabamos de crear
    else if (pid==0)
    {
        // Ejecutamos el proceso hijo con: (argumentos , parametros) 
        execv(finding_path.c_str(), args.data());    
        exit(1);
    }
    else{
        // El padre espera por la finalizacion del comando hijo
        int status;
        waitpid(pid, &status, 0);
    }
    return 0;
    
    
}
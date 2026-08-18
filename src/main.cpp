#include <iostream>
#include <string>
#include <unordered_map>
#include <functional>
#include <unistd.h>
#include "internal_commands.h"
#include "directory_commands.h"
#include <sstream>
#include <iostream> // Maneja entradas y salidas, imprimir mensajes en pantalla o ingresar datos mediante el teclado


// VERSION ANTIGUA, NO SOPORTA COMILLAS SIMPLES NI DOBLES

// Funcion tokenizer que convierte una cadena en tokens usables por la terminal


//std::vector<std::string> tokenizer(const std::string& input){
  // Declaramos un stream que guarda la entrada de la funcion
  //El stream en este caso es un canal que ofrece librerias para procesar cadenas almacenadas en memoria
  // Sin embargo stream en general es el canal que se usa en C y C++ para mandar y recibir datos con las entradas y salidas, sobretodo con el teclado
// std::istringstream pene(input);
//  std::vector<std::string> args;
//  std::string token;

  // Salta dentro del stream, cada vez que se ejecuta se mueve hasta encontrar un espacio en blanco, despues se le asigna a la variable seguida de la notacion >>
//  while(pene>>token ){
    // Al cambiar en cada espacio lo que hacemos es sacar cada palabra que tenga espacios
//      args.push_back(token);
//  }
//  return args;
//  }






// VERSION QUE SOPORTA COMILLAS DOBLES Y SIMPLES
//Misma entrada
//std::vector<std::string> tokenizer(const std::string& input){
  // Ya no manejamos la logica con streams, directamente revisamos el string letra por letra
  // Creamos variables para cada string, y para el vector de strins
//  std::string token;
//  std::vector<std::string> tokens;

  // Mecanismos de control, si encontramos una comilla doble o simple la marcamos
//  bool is_simple_quote = false;
//  bool is_double_quote= false;
//  bool in_escape=false;

  // Recorremos el string caracter por caracter
//  for(size_t i=0; i<input.size(); i++){
//    char c = input[i];

//    if(in_escape){
//      in_escape=!in_escape;
  //    token+=c;
    //  continue;
    //}
    //if(c=='\\'){
      //if (is_simple_quote){
        //token+=c;
      //}
//    else if (is_double_quote && (i+1)< input.size()){
  //    char next_char = input[i+1];
    //  if (next_char == '\\' || next_char == '"' || next_char == '$') {
      //  in_escape = true; // Borramos el \ y escapamos el siguiente
       // continue;
//}
  //    else {
                        // Si es cualquier otra cosa (ej: ' ), el \ se queda LITERAL
    //    token += c; 
      //  continue;
//}

  //    }
  //    else{
    //    in_escape=!in_escape;
      //}
      

      //continue;
//    }    

    // Verificamos si encontramos una comilla simple, y ademas verificamos si no estamos dentro de una comilla doble
  //  if(c=='\'' && !is_double_quote ){
    //  is_simple_quote=!is_simple_quote;
    //}

    // Verificamos si encontramos una comilla doble, y ademas verificamos si no estamos dentro de una comilla simple
    //else if (c== '"' && !is_simple_quote){
    //  is_double_quote= !is_double_quote;
    //}
    // Aca, a la hora de encontrar un espacio en blanco vemos si no estamos dentro de una comilla simple o doble
    //else if (c== ' ' && !is_simple_quote && !is_double_quote){
      // Si no estamos dentro de una comilla simple simplemente agregamos el token al vector
      // Y vaciamos el token sobre el cual estabamos iterando
    //  if(!token.empty()){
      //  tokens.push_back(token);
      //  token.clear();
    //  }
    //}
    // Por cada iteracion guardamos el caracter dentro de un token
    //else{
      //token+=c;
    //}
  //}
  // Si terminamos de iterar y nos quedamos sin tokens por guardar, lo pusheamos
  //if(!token.empty()){
  //  tokens.push_back(token);
  //}
  // To serve, i'm able to
  // Retornamos el vector de argumentos, lo cual se encargara de verificar posteriormente la funcion que los reciba
//for (int i=0; i<tokens.size(); i++){   //DEBUGGING
// std::cout<<tokens[i]<<std::endl;
// }
  
//  return tokens;
//}


enum class State {
    NORMAL,
    SINGLE_QUOTE,
    DOUBLE_QUOTE,
    ESCAPE,
    ESCAPE_INSIDE_DOUBLE_QUOTES
};

enum class Event {
    SINGLE_QUOTE,
    DOUBLE_QUOTE,
    ESCAPE,
    SPACE, 
    TEXT
};

// Función clasificadora (Traductor de char a Evento)
Event classify_character(char c) {
    switch (c) {
        case '\'': return Event::SINGLE_QUOTE;
        case '"':  return Event::DOUBLE_QUOTE;
        case '\\': return Event::ESCAPE;
        case ' ':  // Espacio normal
        case '\t': // Tabulador también cuenta como separador
            return Event::SPACE;
        default:   
            return Event::TEXT;
    } 
}

class Tokenizer {
private:
    State current_state;

public:
    Tokenizer() : current_state(State::NORMAL) {}

    std::vector<std::string> tokenize(const std::string& input) {
        std::string token;
        std::vector<std::string> tokens;
        
        // Reiniciamos el estado por si llamamos a la función varias veces
        current_state = State::NORMAL; 
        
        for (size_t i = 0; i < input.size(); i++) {
            char c = input[i];
            Event event = classify_character(c);

            switch (current_state) {
                
                case State::NORMAL:
                    if (event == Event::SINGLE_QUOTE) {
                        current_state = State::SINGLE_QUOTE;
                    } 
                    else if (event == Event::DOUBLE_QUOTE) {
                        current_state = State::DOUBLE_QUOTE;
                    } 
                    else if (event == Event::TEXT) {
                        token += c;
                    } 
                    else if (event == Event::ESCAPE) {
                        current_state = State::ESCAPE;
                    } 
                    else if (event == Event::SPACE) {
                        // Guardamos solo si hay algo acumulado
                        if (!token.empty()) {
                            tokens.push_back(token);
                            token.clear();
                        }
                    }
                    break;
                
                case State::SINGLE_QUOTE:
                    if (event == Event::SINGLE_QUOTE) {
                        current_state = State::NORMAL; // Cerramos comillas
                    } else {
                        token += c; // Guardamos todo literalmente
                    }
                    break;
                
                case State::DOUBLE_QUOTE:
                    if (event == Event::DOUBLE_QUOTE) {
                        current_state = State::NORMAL; // Cerramos comillas
                    } 
                    else if (event == Event::ESCAPE) {
                        current_state = State::ESCAPE_INSIDE_DOUBLE_QUOTES;
                    } 
                    else {
                        token += c; 
                    }
                    break;
                
                case State::ESCAPE_INSIDE_DOUBLE_QUOTES:
                    // Evaluamos directamente el char, no el evento
                    if (c == '"' || c == '\\' || c == '$') {
                        token += c;
                    } else {
                        token += "\\"; // Agregamos el slash original
                        token += c;    // Y la letra
                    }
                    current_state = State::DOUBLE_QUOTE; // Regresamos a comillas dobles
                    break;

                case State::ESCAPE:
                    // Guardamos el carácter sea cual sea (incluso espacios) y regresamos a la normalidad
                    token += c;
                    current_state = State::NORMAL;
                    break;
            }
        }

        // Al terminar el bucle, si quedó algo en el buffer, lo guardamos
        if (!token.empty()) {
            tokens.push_back(token);
        }
        
        return tokens; 
    }
};


int main() {
  Tokenizer tokenizer;
  std::string command; // Usado para leer la línea completa
  
  std::cout << std::unitbuf;
  std::cerr << std::unitbuf;
  
  std::unordered_map<std::string, std::function<int (const std::vector<std::string>& )>> registry;
  registry["echo"] = builtin_echo;
  registry["type"] = builtin_type;
  registry["exit"] = builtin_exit;
  registry["pwd"]  = builtin_pwd;
  registry["cd"]   = builtin_cd;

  while (true) {
    std::cout << "$ ";
    getline(std::cin, command);
    
    std::vector<std::string> args_token = tokenizer.tokenize(command);
    
    // 1. Verificamos si el usuario solo dio Enter
    if(args_token.empty()) { continue; }
    
    // 2. Aplicamos redirección (modifica el vector)
    int saved_stdout = handle_redirection(args_token);
    int saved_append = handle_append(args_token);
    int saved_stderr = handle_redirection_error(args_token);
    int saved_append_err = handle_append_error(args_token);
    // 3. NUEVA PROTECCIÓN: Verificamos que aún queden comandos tras borrar el '>'
    if(!args_token.empty()) {
        
        // Renombramos para no chocar con el 'command' de arriba
        std::string cmd_name = args_token[0]; 
        
        if(registry.find(cmd_name) != registry.end()){
            args_token.erase(args_token.begin());
            registry[cmd_name](args_token);
        } else {
            // run_program asume que args_token[0] es el nombre del ejecutable.
            // Esto es correcto para pasarlo a execvp() o similar.
            run_program(args_token); 
        }
    }

    // 4. Restauración de tuberías
    if(saved_stdout != -1){
        std::cout.flush(); // Vaciamos antes de desconectar
        dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdout);
    }
    if(saved_append != -1){
        std::cout.flush(); // Vaciamos antes de desconectar
        dup2(saved_append, STDOUT_FILENO);
        close(saved_append);
    }
    if(saved_stderr != -1){
        std::cerr.flush(); // Vaciamos antes de desconectar
        dup2(saved_stderr, STDERR_FILENO);
        close(saved_stderr);
    }
    if(saved_append_err != -1){
        std::cerr.flush(); // Vaciamos antes de desconectar
        dup2(saved_stderr, STDERR_FILENO);
        close(saved_stderr);
    }
  }
  return 0; 
}




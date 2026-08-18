#pragma once
#include <vector>
#include <string>

// Declaracion de encabezados basicos para el funcionamiento de la Shell
int builtin_echo(const std::vector<std::string>& params);
int builtin_exit(const std::vector<std::string>& params);
int builtin_type(const std::vector<std::string>& params);
int run_program(const std::vector<std::string>& params);
int handle_redirection(std::vector<std::string>& args);
int handle_append(std::vector<std::string>& args);

int handle_redirection_error(std::vector<std::string>& errs);
int handle_append_error(std::vector<std::string>& errs);
std::string find_path(const std::string& param);


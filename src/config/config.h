#ifndef CONFIG 
#define CONFIG
#include<iostream>
#include<fstream>
#include<sstream>
#include<string>
std::string c_arquivo(const char* arPath){
    std::string arCode;
    std::ifstream arFile;
    arFile.exceptions(std::ifstream::failbit|std::ifstream::failbit);
    try{
        arFile.open(arPath);
        std::stringstream arSteam;
        arSteam<<arFile.rdbuf();
        arFile.close();
        arCode=arSteam.str();
    }catch(const std::ios_base::failure& e){
        std::cerr<<"erro de compilar arquivo\n"<<e.what()<<'\n';
    }return arCode;
}
#endif
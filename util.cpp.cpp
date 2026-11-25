#include "util.h"
#include <iostream>
#include <cstring>
#include <cctype>
//Helper utilities for clamping, string comparisons, and screen control
int clampInt(int val, int minVal, int maxVal) {
    if(val<minVal){
        return minVal;
    }
    if(val>maxVal){
        return maxVal;
    }
    return val;
  }
void trimWhitespace(char* str);{
    
}
bool stringEquals(const char* a, const char* b){
    bool stringEquals(const char* a, const char* b) {
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return std::strcmp(a,b) == 0;
}
void printHeader(const char* title){
    if(title==nullptr){  
        return;
    }
    std::cout<<"\n=====================\n";
    std::cout<<" "<<"title"<<"\n";
    std::cout<<"\n======================\n";
    
}
void clearScreen(){
    
}
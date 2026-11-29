#include "util.h"
#include <iostream>
#include <cstring>
#include <cctype>
using namespace std;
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
void trimWhitespace(char* str){
    if(str==nullptr){
        return;
    }
    int index=0;
    while(str[index]!='\0' && str[index]==' ' ){
      index++;
    }
    //to shift the characters to left side starting from index=0
    if(index>0){
        int i=0;
        while(str[index]!='\0'){   
        str[i]=str[index];
        i++;
        index++;
           }
        str[i]='\0';
         }
        //removing spaces from right
        int  length=0;
        while(str[length] != '\0'){
            length++;
        }
        if(length == 0){
           return;
        }
        int lastIndex=length-1;
        while(lastIndex >= 0 && str[lastIndex] ==' '){
            str[lastIndex]='\0';
            lastIndex--;
        }
    }
    bool stringEquals(const char* a, const char* b){
    if (a == nullptr || b == nullptr) {
        return false;
    }
    return std::strcmp(a,b) == 0;
}
void printHeader(const char* title){
    if(title==nullptr){  
        return;
    }
    cout<<"\n=====================\n";
    cout<<" "<< title <<"\n";
    cout<<"======================\n";
}
void clearScreen(){
cout << "\033[2J\033[H";
}
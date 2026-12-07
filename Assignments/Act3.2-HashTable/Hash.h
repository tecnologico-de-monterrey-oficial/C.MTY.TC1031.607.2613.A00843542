#ifndef HASH_H
#define HASH_H
#include <string>
using namespace std;

inline long long numeroMatricula(const string& s){
    long long n=0;
    for(size_t i=1;i<s.size();i++) n=n*10+(s[i]-'0');
    return n;
}

inline int hashModulo(const string& s,int m){
    return (int)(numeroMatricula(s)%m);
}

inline int hashPolinomial(const string& s,int m){
    long long h=0;
    for(char c:s) h=(h*31+(unsigned char)c)%m;
    return (int)h;
}

// Funcion propia: polinomial base 27.
// Usa todos los caracteres y evita usar la misma base que m=31.
inline int hashRegina(const string& s,int m){
    long long h=0;
    for(char c:s) h=(h*27+(unsigned char)c)%m;
    return (int)h;
}
#endif

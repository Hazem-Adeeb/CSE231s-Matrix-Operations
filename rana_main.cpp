/******************************************************************************

Welcome to GDB Online.
GDB online is an online compiler and debugger tool for C, C++, Python, Java, PHP, Ruby, Perl,
C#, OCaml, VB, Swift, Pascal, Fortran, Haskell, Objective-C, Assembly, HTML, CSS, JS, SQLite, Prolog.
Code, Compile, Run and Debug online from anywhere in world.

*******************************************************************************/
 #include <iostream>
#include "Complex.h"
 
using namespace std;
 
int main() {
 
    Complex a(3, 2);
    Complex b(4, 5);
 
    cout << "Addition: "
         << (a + b).toString() << endl;
 
    cout << "Subtraction: "
         << (a - b).toString() << endl;
 
    cout << "Multiplication: "
         << (a * b).toString() << endl;
 
    cout << "Division: "
         << (a / b).toString() << endl;
 
    cout << "Parse: "
         << Complex::parse("3+2i").toString()
         << endl;
 
    return 0;
}








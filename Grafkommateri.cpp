#include <iostream>
using namespace std;
 
class mahasiswa{
public:
    int nim;
    string nama;
    float nilai;
    void printData(){
        cout<<"NIM   \t= "<<nim<<endl;
        cout<<"Nama  \t= "<<nama<<endl;
        cout<<"Nilai \t= "<<nilai<<endl;
    }
};
 
int main() {
    mahasiswa anton = {123,"Antonia uvava osas",98.5};
    mahasiswa albert {234,"Albert Insting", 101.5};
 
    anton.printData();
    albert.printData();
    return 0;
}

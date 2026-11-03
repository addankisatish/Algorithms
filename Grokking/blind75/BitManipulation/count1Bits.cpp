#include <iostream>
using namespace std;

int main() {
    int num = 7;
    int result  = 0;
    while(num) {
        num &= num-1;
        result++; 
    }
    cout << "The number of set bits " << result << endl;
}
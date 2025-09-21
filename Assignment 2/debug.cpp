#include <iostream>
#include <ctime>

using namespace std;

class personal {
    public:
    int x;
    int p() {
        return 1;
    }
};
int main() {
    personal a;
    a.x = &personal::p;
    cout << ((a.*(a.x))) << endl;

    return 0;

}

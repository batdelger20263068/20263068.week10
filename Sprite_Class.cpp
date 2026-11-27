
#include <iostream>
#include <string>
using namespace std;

class Sprite {
    int level[16][16];

public:
    Sprite() {
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                level[i][j] = 0;
            }
        }
    }

    Sprite(string art) {
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                char c = art[i * 16 + j];

                if (c == '.') level[i][j] = 1;
                else if (c == '+') level[i][j] = 2;
                else if (c == '#') level[i][j] = 3;
                else if (c == '@') level[i][j] = 4;
                else level[i][j] = 0;
            }
        }
    }

    void show() {
        char symbols[] = {' ', '.', '+', '#', '@'};

        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                cout << symbols[level[i][j]];
            }
            cout << endl;
        }
    }

    Sprite operator~() {
        Sprite result;

        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                result.level[i][j] = 4 - level[i][j];
            }
        }

        return result;
    }

    Sprite operator!() {
        Sprite result;

        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                result.level[i][j] = level[i][15 - j];
            }
        }

        return result;
    }

    Sprite operator-() {
        Sprite result;

        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                result.level[i][j] = level[15 - i][j];
            }
        }

        return result;
    }

    Sprite operator+(Sprite b) {
        Sprite result;

        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                int sum = level[i][j] + b.level[i][j];

                if (sum > 4) sum = 4;

                result.level[i][j] = sum;
            }
        }

        return result;
    }

    Sprite& operator+=(int n) {
        for (int i = 0; i < 16; i++) {
            for (int j = 0; j < 16; j++) {
                level[i][j] += n;

                if (level[i][j] > 4)
                    level[i][j] = 4;

                if (level[i][j] < 0)
                    level[i][j] = 0;
            }
        }

        return *this;
    }

    Sprite& operator-=(int n) {
        return *this += -n;
    }
};

int main() {
    string art = "";

    for (int i = 0; i < 256; i++) {
        if (i / 16 >= 5 && i / 16 <= 10)
            art += '@';
        else
            art += '.';
    }

    Sprite a(art);

    cout << "Original:" << endl;
    a.show();

    cout << "\n~a:" << endl;
    (~a).show();

    cout << "\n!a:" << endl;
    (!a).show();

    cout << "\n-a:" << endl;
    (-a).show();

    cout << "\na+a:" << endl;
    (a + a).show();

    cout << "\na += 1:" << endl;
    a += 1;
    a.show();

    cout << "\na -= 1:" << endl;
    a -= 1;
    a.show();

    return 0;
}

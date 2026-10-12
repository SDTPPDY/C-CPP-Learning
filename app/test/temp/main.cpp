//StudybarCommentBegin
#include <iomanip>
#include <iostream>
using std::cin;
using std::cout;
using std::endl;
using std::setfill;
using std::setw;
//StudybarCommentEnd

class Time {
    int h, m, s;
    void fun() {
        if (s >= 60) {
            m += s / 60;
            s %= 60;
        }
        if (m >= 60) {
            h += m / 60;
            m %= 60;
        }
        if (h >= 24) {
            h %= 24;
        }
    }
  public:
    Time(int h = 0, int m = 0, int s = 0) : h(h), m(m), s(s) {
        fun();
    }
    
    void setTime(int h, int m, int s) {
        this->h = h;
        this->m = m;
        this->s = s;
        fun();
    }

    void printTime() {
        cout << setfill('0') << setw(2) << h << ":" << m << ":" << s << endl;
    }

    Time& operator++() {
        s++;
        fun();
        return *this;
    }

    friend Time operator+(int increase, Time t) {
        t.s += increase;
        t.fun();
        return t;
    }

};

//StudybarCommentBegin
int main() {
    int hour, minute, second;
    int increase;
    Time t1(23, 45, 0), t2, t3(t1);
    cin >> hour >> minute >> second >> increase;
    t1.setTime(hour, minute, second);
    t1.printTime();
    t2 = ++t1;
    t2.printTime();
    t3 = increase + t1;
    t3.printTime();
    return 0;
}
//StudybarCommentEnd

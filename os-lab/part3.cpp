#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

int counter = 0;
mutex m;

void unsafeIncrement() {
    for (int i = 0; i < 10000; i++) {
        counter++;
    }
}

void safeIncrement() {
    for (int i = 0; i < 10000; i++) {
        lock_guard<mutex> lock(m);
        counter++;
    }
}

void findSum(int a, int b, int id) {
    int total = 0;
    for (int i = a; i <= b; i++) {
        total += i;
    }
    cout << "Thread " << id << " ID: "
         << this_thread::get_id()
         << " Sum = " << total << endl;
}

int main() {

    int ch;

    cout << "1. Thread Example\n";
    cout << "2. Race Condition\n";
    cout << "3. Mutex Protection\n";
    cout << "Enter choice: ";
    cin >> ch;

    if (ch == 1) {

        thread t1(findSum, 1, 20, 1);
        thread t2(findSum, 21, 40, 2);
        thread t3(findSum, 41, 60, 3);
        thread t4(findSum, 61, 80, 4);
        thread t5(findSum, 81, 100, 5);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

    }
    else if (ch == 2) {

        counter = 0;

        thread t1(unsafeIncrement);
        thread t2(unsafeIncrement);
        thread t3(unsafeIncrement);
        thread t4(unsafeIncrement);
        thread t5(unsafeIncrement);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

        cout << "Expected = 50000\n";
        cout << "Result = " << counter << endl;

    }
    else {

        counter = 0;

        thread t1(safeIncrement);
        thread t2(safeIncrement);
        thread t3(safeIncrement);
        thread t4(safeIncrement);
        thread t5(safeIncrement);

        t1.join();
        t2.join();
        t3.join();
        t4.join();
        t5.join();

        cout << "Expected = 50000\n";
        cout << "Result = " << counter << endl;
    }

    return 0;
} 

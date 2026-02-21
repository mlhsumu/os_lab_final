#include <iostream>
#include <thread>
#include <mutex>
#include <chrono>
using namespace std;

mutex m1, m2;

void deadlockFunc1() {
    cout << "Thread 1 locking m1\n";
    m1.lock();
    this_thread::sleep_for(chrono::milliseconds(100));

    cout << "Thread 1 locking m2\n";
    m2.lock();

    cout << "Thread 1 done\n";

    m2.unlock();
    m1.unlock();
}

void deadlockFunc2() {
    cout << "Thread 2 locking m2\n";
    m2.lock();
    this_thread::sleep_for(chrono::milliseconds(100));

    cout << "Thread 2 locking m1\n";
    m1.lock();

    cout << "Thread 2 done\n";

    m1.unlock();
    m2.unlock();
}

void safeFunc1() {
    cout << "Thread 1 working\n";
    lock(m1, m2);
    cout << "Thread 1 acquired both\n";
    m1.unlock();
    m2.unlock();
}

void safeFunc2() {
    cout << "Thread 2 working\n";
    lock(m1, m2);
    cout << "Thread 2 acquired both\n";
    m1.unlock();
    m2.unlock();
}

int main() {

    int ch;

    cout << "1. Deadlock Version\n";
    cout << "2. Safe Version\n";
    cout << "Enter choice: ";
    cin >> ch;

    if (ch == 1) {

        cout << "\nDeadlock will occur\n\n";

        thread t1(deadlockFunc1);
        thread t2(deadlockFunc2);

        t1.join();
        t2.join();

    } else {

        cout << "\nSafe execution\n\n";

        thread t1(safeFunc1);
        thread t2(safeFunc2);

        t1.join();
        t2.join();

        cout << "\nCompleted successfully\n";
    }

    return 0;
}

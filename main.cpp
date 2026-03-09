#include <iostream>
#include <thread>
#include <mutex>
#include <fstream>
#include <string>
#include <ctime>
using namespace std;
typedef struct {
    float time;
    float ced;  //euro dollaro
    float ces;  //euro sterlina
    float csd;  //sterlina dollaro
}Data;
Data dati;
mutex m;
bool program=true;
time_t timestamp;
ofstream MyFile("file.csv");
void EuroSterlina() {
    srand(time(NULL));
    while (program){
        m.lock();
        dati.time=timestamp;
        dati.ces=(rand()%30 + 90) /100.0;
        dati.csd=(rand()%30 + 90) /100.0;
        dati.ced=(rand()%30 + 90) /100.0;
        m.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}
void EuroDollaro() {
    srand(time(NULL));
    while (program){
        m.lock();
        dati.time=timestamp;
        dati.ces=(rand()%30 + 90) /100.0;
        dati.csd=(rand()%30 + 90) /100.0;
        dati.ced=(rand()%30 + 90) /100.0;
        m.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}
void SterlinaDollaro() {
    srand(time(NULL));
    while (program){
        m.lock();
        dati.time=timestamp;
        dati.ces=(rand()%30 + 90) /100.0;
        dati.csd=(rand()%30 + 90) /100.0;
        dati.ced=(rand()%30 + 90) /100.0;
        m.unlock();
        this_thread::sleep_for(chrono::milliseconds(100));
    }
}
void ScriviSuFile() {
    while (program) {
        m.lock();
        MyFile <<to_string(dati.time)<<","<<to_string(dati.ced) << "," << to_string(dati.ces) << "," << to_string(dati.csd);
        m.unlock();
        this_thread::sleep_for(chrono::seconds(1));
    }

}
int main() {

    thread t1(EuroSterlina);
    thread t2(EuroDollaro);
    thread t3(SterlinaDollaro);
    thread t4(ScriviSuFile);
    this_thread::sleep_for(chrono::seconds(10));
    program=false;
    t1.join();
    t2.join();
    t3.join();
    t4.join();
    MyFile.close();
    return 0;
}
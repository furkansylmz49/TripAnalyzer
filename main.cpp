#include "analyzer.h"
#include <iostream>
#include <chrono>

static void printZones(const std::vector<ZoneCount>& v) {
    std::cout <<"\nTOP_ZONES\n"<<std::endl;
    for (auto& x : v)
        std::cout << x.zone << "," << x.count << "\n";
}

static void printSlots(const std::vector<SlotCount>& v) {
    std::cout << "\nTOP_SLOTS\n"<<std::endl;
    for (auto& x : v)
        std::cout << x.zone << "," << x.hour << "," << x.count << "\n";
}

int main() {
    auto t0 = std::chrono::high_resolution_clock::now();

    TripAnalyzer analyzer;
    analyzer.ingestFile("SmallTrips.csv");

    printZones(analyzer.topZones(10));
    std::cout<<"\n";
    printSlots(analyzer.topBusySlots(10));

    auto t1 = std::chrono::high_resolution_clock::now();
    auto ms = std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();

    std::cout << "\nEXEC_MS: " << ms << "\n";
    return 0;
}

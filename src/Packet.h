#pragma once

#include <omnetpp.h>
using namespace omnetpp;

namespace AircraftSimulation{

class Packet : public cMessage{

    int bitSize;
    int aircraftID;
    simtime_t genTime;

public:
    Packet(int bitSize, int aircraftID = -1, simtime_t genTime = simTime()) :
        bitSize(bitSize), aircraftID(aircraftID), genTime(genTime)
    {};

    ~Packet();

    int getSize(){ 
        return bitSize; 
    };

    int getAircraftID(){
        return aircraftID;
    }

};

}

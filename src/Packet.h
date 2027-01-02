#pragma once

#include <omnetpp.h>
using namespace omnetpp;

class Packet : public cMessage{
public:
#ifndef NDEBUG
    simtime_t knownDelay = 0;
#endif

private:
    int bitSize;
    int aircraftID;
    simtime_t genTime;

public:
    Packet(int bitSize, int aircraftID = -1, simtime_t genTime = simTime()) :
        bitSize(bitSize), aircraftID(aircraftID), genTime(genTime)
    {};

    int getSize(){ 
        return bitSize; 
    };

    int getAircraftID(){
        return aircraftID;
    }

    simtime_t getGenTime(){
        return genTime;
    }

};


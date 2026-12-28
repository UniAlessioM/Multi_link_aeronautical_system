#pragma once

#include <omnetpp.h>
using namespace omnetpp;

namespace AircraftSimulation{

class Packet : public cMessage{

    int bitSize;
    int idAircraft;
    simtime_t genTime;

public:
    Packet(int bitSize, simtime_t genTime = simTime(), int idAircraft = -1) {
        this->bitSize = bitSize;
        this->genTime = genTime;
        this->idAircraft = idAircraft;
    };

    ~Packet();

    int getSize(){ 
        return bitSize; 
    };
};

}

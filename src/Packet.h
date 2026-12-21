#pragma once

#include <omnetpp.h>
using namespace omnetpp;

namespace AircraftSimulation{

class Packet : public cMessage{
protected:
    int byteSize;
public:
    Packet();
    ~Packet();

    int getSize(){ return byteSize; };
};

}

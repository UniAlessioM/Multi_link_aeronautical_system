#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

namespace AircraftSimulation{


class Aircraft : public cSimpleModule{

    cMessage* timer_;
    simtime_t expLambda_;

    void generateNextPacket();

protected:

    virtual void initialize();
    virtual void handleMessage(cMessage* msg);

};

}

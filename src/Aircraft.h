#pragma once

#include <omnetpp.h>
#include "Packet.h"
using namespace omnetpp;


class Aircraft : public cSimpleModule{

    cMessage* timer_;
    simtime_t expLambda_;

    void generateNextPacket();

public:

    ~Aircraft();

protected:

    virtual void initialize();
    virtual void handleMessage(cMessage* msg);

};

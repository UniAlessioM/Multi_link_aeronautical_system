#pragma once

#include <omnetpp.h>
using namespace omnetpp;

#include "Packet.h"

namespace LogicSingleSimulation{

class LogicSingle : public cSimpleModule{

protected:
    virtual void handleMessage(cMessage* msg);
};

}
